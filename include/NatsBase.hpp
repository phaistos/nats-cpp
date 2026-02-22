#pragma once
#include <nats.h>
#include <optional>
#include <string>
#include <NatsHelpers.hpp>

namespace NatsCpp {

class NatsBase {
  public:
    NatsBase(std::string uri, std::optional<std::string> creds = {}, std::optional<std::string> ca = {});
    NatsBase(const NatsBase& other); 
    NatsBase(NatsBase&& other) noexcept;
    virtual ~NatsBase();
    NatsBase& operator=(const NatsBase& other);
    NatsBase& operator=(NatsBase&& other) noexcept;

  protected:
    void initialize(); 
    NatsBase& copy(const NatsBase& other);
    NatsBase& move(NatsBase&& other);

    std::string uri;
    std::optional<std::string> creds;
    std::optional<std::string> ca;
    natsConnection* conn;
};

}
