#pragma once

#include <nats.h>
#include <format>
#include <stdexcept>

namespace NatsCpp {
  
inline natsStatus nats_ensure(natsStatus status) {
  if (status != NATS_OK) 
    throw std::runtime_error(std::format("NATS operation failed: {}", natsStatus_GetText(status)));
  return status;
}

}
