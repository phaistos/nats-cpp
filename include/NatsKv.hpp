#pragma once
#include <nats.h>
#include <concepts>
#include <optional>
#include <string>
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

    void get(std::string key, kvEntry** value) const;
    void put(std::string key, kvEntry* value) const;
    
    template <typename F>
    requires std::invocable<F, const void*, size_t>
    void with_value(std::string key, F f) {
        kvEntry* e;
        nats_ensure(kvStore_Get(&e, kvs, key.c_str()));
        const void *data = kvEntry_Value(e);
        size_t sz = kvEntry_ValueLen(e);
        f(data, sz);
        kvEntry_Destroy(e);
    }

    template <typename F>
    requires std::invocable<F, natsConnection*, jsCtx*, kvStore*>
    void with_context(F f) {
        f(conn, js, kvs);
    }
  
  private:
    std::string store_name;
    jsCtx* js;
    kvStore* kvs;
};

}
