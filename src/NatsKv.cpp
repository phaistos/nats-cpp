#include <nats.h>
#include <optional>
#include <string>
#include <utility>

#include <NatsKv.hpp>

namespace NatsCpp {
  NatsKv::NatsKv(std::string uri, std::string store_name, std::optional<std::string> creds, std::optional<std::string> ca):
    NatsBase(uri, creds, ca), store_name(store_name) {
    nats_ensure(natsConnection_JetStream(&js, conn, nullptr));
    nats_ensure(js_KeyValue(&kvs, js, store_name.c_str()));
  }

  NatsKv::NatsKv(const NatsKv& other): NatsBase(other) {
    nats_ensure(natsConnection_JetStream(&js, conn, nullptr));
    nats_ensure(js_KeyValue(&kvs, js, store_name.c_str()));
  }

  NatsKv::NatsKv(NatsKv&& other) noexcept: NatsBase(std::move(other)) {
    js = other.js;
    other.js = nullptr;
    kvs = other.kvs;
    other.kvs = nullptr;
  }

  NatsKv& NatsKv::operator=(const NatsKv& other) {
    NatsBase::operator=(std::move(other));
    nats_ensure(natsConnection_JetStream(&js, conn, nullptr));
    nats_ensure(js_KeyValue(&kvs, js, store_name.c_str()));
    return *this;
  }

  NatsKv& NatsKv::operator=(NatsKv&& other) noexcept {
    NatsBase::operator=(std::move(other));
    js = other.js;
    other.js = nullptr;
    kvs = other.kvs;
    other.kvs = nullptr;
    return *this;
  }

  NatsKv::~NatsKv() {
    kvStore_Destroy(kvs);
    jsCtx_Destroy(js);
  }

  bool NatsKv::get(std::string key, kvEntry** value) const {
    auto status = kvStore_Get(value, kvs, key.c_str());
    return status == NATS_OK;
  }

  bool NatsKv::put(std::string key, kvEntry* value) const {
    throw std::runtime_error("Not implemented.");
  }
}
