#pragma once
#include <nats.h>
#include <concepts>
#include <string>
#include <unordered_map>
#include <NatsBase.hpp>

namespace NatsCpp {

class NatsSubscriber : public NatsBase {
  public:
    using NatsBase::NatsBase;
    NatsSubscriber(const NatsSubscriber&) = delete; // wont retain enough info to recreate subs
    NatsSubscriber& operator=(const NatsSubscriber&) = delete;
    NatsSubscriber(NatsSubscriber&& other) noexcept; 
    NatsSubscriber& operator=(NatsSubscriber&& other);
    ~NatsSubscriber() override;

    void add_subscription_sync(std::string topic);
    void add_subscription(std::string topic, void(*handler)(natsConnection*, natsSubscription*, natsMsg*, void*), void* user=nullptr); 
    void rem_subscription(std::string topic);

    template <typename F>
    requires std::invocable<F, natsConnection*, natsSubscription*>
    void with_context(std::string topic, F f) 
    {
        if (not subs.contains(topic)) 
            throw std::runtime_error(std::format("with_content cant find topic: {}", topic));
        f(conn, subs[topic]);
    };

  private:
    std::unordered_map<std::string, natsSubscription*> subs; 
};

}
