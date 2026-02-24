#include <nats.h>
#include <iostream>
#include <NatsKv.hpp>
#include <NatsSubs.hpp>

void handle_msg_a(natsConnection* conn, natsSubscription* sub, natsMsg* msg, void* user) {
  std::cout << "Callback\n";
  natsMsg_Destroy(msg);
}

int main() {
  using namespace NatsCpp;

  {
    try {
      NatsKv mykv("nats://localhost:4222", "test_bucket");
      
      // grab a single entry 
      kvEntry* e;
      mykv.get("value", &e);
      std::string single = kvEntry_ValueString(e);

      // handle a single entry
      mykv.with_value(std::string("value"), [](const void* ptr, size_t len) {
        std::string v(static_cast<const char*>(ptr), len);
        std::cout << v << "\n";
      });

      // grab two values manually
      std::string combo;
      mykv.with_context([&combo](natsConnection* c, jsCtx* j, kvStore* k) {
        kvEntry *e1, *e2;
        kvStore_Get(&e1, k, "value1");
        kvStore_Get(&e2, k, "value2");
        combo = std::format("{}+{}", kvEntry_ValueString(e1), kvEntry_ValueString(e2));
      });

      std::cout << single << ", " << combo << "\n";
    } catch (std::runtime_error err) {
      std::cout << "Expected failure occurred\n";
    }
  }

  {
    NatsSubscriber mysub("nats://localhost:4222");
    
    // setup automatic subs
    mysub.add_subscription("msg_a", handle_msg_a);

    // setup sync sub and manually read messages
    mysub.add_subscription_sync("msg_b");

    std::string result;
    mysub.with_context("msg_b", [&result](natsConnection* c, natsSubscription* s) {
      natsMsg* msg;
      natsSubscription_NextMsg(&msg, s, 1000);
      result = natsMsg_GetData(msg);
      natsMsg_Destroy(msg);
    });
    std::cout << result << "\n";
  }
}
