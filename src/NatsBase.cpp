#include <nats.h>
#include <optional>
#include <string>
#include <utility>

#include "NatsBase.hpp"

namespace NatsCpp {
  NatsBase::NatsBase(std::string uri, std::optional<std::string> creds, std::optional<std::string> ca):
      uri(uri), creds(creds), ca(ca) {
    initialize();
  }

  NatsBase::NatsBase(const NatsBase& other) {
    copy(other);
  }

  NatsBase::NatsBase(NatsBase&& other) noexcept {
    move(std::move(other));
  }

  NatsBase::~NatsBase() {
    natsConnection_Close(conn);
    natsConnection_Destroy(conn);
  }

  NatsBase& NatsBase::operator=(const NatsBase& other) {
    if (this == &other) return *this;
    return copy(other);
  }
  
  NatsBase& NatsBase::operator=(NatsBase&& other) noexcept {
    if (this == &other) return *this;
    return move(std::forward<NatsBase>(other));
  }

  void NatsBase::initialize() {
    natsOptions* opts;
    nats_ensure(natsOptions_Create(&opts));
    nats_ensure(natsOptions_SetURL(opts, uri.c_str()));
    if (creds)
      nats_ensure(natsOptions_SetUserCredentialsFromFiles(opts, creds.value().c_str(), nullptr));
    if (ca)
      nats_ensure(natsOptions_LoadCATrustedCertificates(opts, ca.value().c_str()));
    
    nats_ensure(natsConnection_Connect(&conn, opts));
  }
  
  NatsBase& NatsBase::copy(const NatsBase& other) {
    uri = other.uri;
    creds = other.creds;
    ca = other.ca;
    
    initialize();
    return *this;
  }

  NatsBase& NatsBase::move(NatsBase&& other) {
    uri = std::move(other.uri);
    creds = std::move(other.creds);
    ca = std::move(other.ca);
    conn = other.conn;
    other.conn = nullptr;
    return *this;
  }
}
