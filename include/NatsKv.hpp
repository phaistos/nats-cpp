#pragma once
#include <nats.h>
#include <concepts>
#include <optional>
#include <string>
#include <stop_token>
#include <NatsBase.hpp>

namespace NatsCpp {

class NatsKv : public NatsBase {
  public:
    NatsKv(std::string uri, std::string store_name, std::optional<std::string> creds = {}, std::optional<std::string> ca = {});
    NatsKv(const NatsKv& other);
    NatsKv(NatsKv&& other) noexcept;
    NatsKv& operator=(const NatsKv& other);
    NatsKv& operator=(NatsKv&& other) noexcept;
    ~NatsKv() override;

    bool get(std::string key, kvEntry** value) const;
    bool put(std::string key, kvEntry* value) const;
    
    template <std::invocable<const void*, size_t> F>
    void with_value(std::string key, F f) {
        kvEntry* e;
        nats_ensure(kvStore_Get(&e, kvs, key.c_str()));
        const void *data = kvEntry_Value(e);
        size_t sz = kvEntry_ValueLen(e);
        f(data, sz);
        kvEntry_Destroy(e);
    }

    template <std::invocable<natsConnection*, jsCtx*, kvStore*> F>
    void with_context(F f) {
        f(conn, js, kvs);
    }

    template <std::invocable<const char*, const void*, size_t> F>
    void watch(std::string pattern, std::stop_token token, int timeout_ms, F f) {
        kvWatcher* watch = nullptr;

        kvWatchOptions opts = {0};
        opts.UpdatesOnly = true;
        opts.IgnoreDeletes = true;

        auto status = kvStore_Watch(&watch, kvs, pattern.c_str(), &opts);
        if (status != NATS_OK)
            throw std::runtime_error(std::format("NATs KV watch failure: {}", natsStatus_GetText(status)));

        while (not token.stop_requested()) {
            kvEntry* e = nullptr;
            status = kvWatcher_Next(&e, watch, timeout_ms);

            if (status == NATS_OK && e != nullptr) {
                switch (kvEntry_Operation(e)) {
                    case kvOp_Put: {
                        f(kvEntry_Key(e), kvEntry_Value(e), kvEntry_ValueLen(e));
                        break;
                    }
                    default:
                        break;
                }
                kvEntry_Destroy(e);
            }
        }
    }
  
  private:
    std::string store_name;
    jsCtx* js;
    kvStore* kvs;
};

}
