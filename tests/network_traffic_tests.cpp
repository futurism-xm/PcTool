#include "monitor/network_traffic.h"
#include <iostream>

int main() {
    using namespace network_traffic;
    const Snapshot first{{1, {3000000000ULL, 500000000}}, {2, {400, 900}}};
    const Snapshot offline{{2, {600, 920}}};
    const Snapshot online{{1, {3000000000ULL, 500000000}}, {2, {610, 950}}};
    const auto down = Delta(first, offline);
    const auto up = Delta(offline, online);
    const auto baseline = Delta({}, first);
    const auto reset = Delta(online, {{1, {0, 500000008}}, {2, {613, 5}}});
    const auto both = Delta(first, {{2, {410, 904}}, {1, {3000000020ULL, 500000002}}});
    if (down.received != 200 || down.sent != 20 || up.received != 10 || up.sent != 30 ||
        baseline.received || baseline.sent || reset.received != 3 || reset.sent != 8 ||
        both.received != 30 || both.sent != 6) {
        std::cerr << "Incorrect network delta on interface change or counter reset\n";
        return 1;
    }
    std::cout << "PASS first sample, adapter removal, reconnect, counter reset and multiple adapters\n";
}
