#pragma once
#include <cstdint>
#include <unordered_map>

namespace network_traffic {
struct Counters {
    std::uint64_t received{};
    std::uint64_t sent{};
};
using Snapshot = std::unordered_map<std::uint64_t, Counters>;

// A newly visible adapter's totals include traffic from before this interval.
// Reset each direction independently when its cumulative counter rolls back.
inline Counters Delta(const Snapshot& previous, const Snapshot& current) {
    Counters total;
    for (const auto& [luid, now] : current) {
        const auto it = previous.find(luid);
        if (it == previous.end()) continue;
        const auto& before = it->second;
        if (now.received >= before.received) total.received += now.received - before.received;
        if (now.sent >= before.sent) total.sent += now.sent - before.sent;
    }
    return total;
}
}
