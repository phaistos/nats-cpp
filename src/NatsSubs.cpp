#include <nats.h>
#include <format>
#include <string>
#include <unordered_map>
#include <utility>
#include <NatsSubs.hpp>

namespace NatsCpp {
  NatsSubscriber::NatsSubscriber(NatsSubscriber&& other) noexcept: 
    NatsBase(std::move(other)), subs(std::move(other.subs)) {}

  NatsSubscriber& NatsSubscriber::operator=(NatsSubscriber&& other) {
    NatsBase::operator=(std::move(other));
    subs = std::move(other.subs);
    return *this;
  }
  
  NatsSubscriber::~NatsSubscriber() {
    for (auto [topic, sub] : subs) {
      natsSubscription_Destroy(sub);
    }
    subs.clear();
  }

  void NatsSubscriber::add_subscription_sync(std::string topic) {
    natsSubscription* sub = nullptr;
    nats_ensure(natsConnection_SubscribeSync(&sub, conn, topic.c_str()));
    auto [it, inserted] = subs.try_emplace(topic, sub);
    if (not inserted) {
      natsSubscription_Destroy(sub);
      throw new std::runtime_error(std::format("Failed to insert subscription '{}' into map.", topic));
    }
  }

  void NatsSubscriber::add_subscription(std::string topic, void(*handler)(natsConnection*, natsSubscription*, natsMsg*, void*), void* user) {
    natsSubscription* sub = nullptr;
    nats_ensure(natsConnection_Subscribe(&sub, conn, topic.c_str(), handler, user));
    auto [it, inserted] = subs.try_emplace(topic, sub);
    if (not inserted) {
      natsSubscription_Destroy(sub);
      throw new std::runtime_error(std::format("Failed to insert subscription '{}' into map.", topic));
    }
  }

  void NatsSubscriber::rem_subscription(std::string topic) {
    if (subs.contains(topic)) {
      natsSubscription_Unsubscribe(subs[topic]);
      natsSubscription_Destroy(subs[topic]);
      subs.erase(topic);
    }
  }
}
