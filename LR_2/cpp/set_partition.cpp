#include "set_partition.h"
#include "../LR-1/cpp/array.h"
#include "myset.h"
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <vector>
static bool findPartition(const std::vector<long long>& numbers, long long target,
                          size_t index, std::vector<long long>& groupSums,
                          std::vector<std::vector<long long>>& groups) {
    if (index == numbers.size()) {
        for (long long sum : groupSums) {
            if (sum != target) {
                return false;
            }
        }
        return true;
    }
    for (size_t j = 0; j < groups.size(); j++) {
        if (groupSums[j] + numbers[index] > target) {
            continue;
        }
        bool alreadyTried = false;
        for (size_t h = 0; h < j; h++) {
            if (groupSums[h] == groupSums[j]) {
                alreadyTried = true;
                break;
            }
        }
        if (alreadyTried) {
            continue;
        }
        groupSums[j] += numbers[index];
        groups[j].push_back(numbers[index]);
        if (findPartition(numbers, target, index + 1, groupSums, groups)) {
            return true;
        }
        groups[j].pop_back();
        groupSums[j] -= numbers[index];
        if (groupSums[j] == 0) {
            break;
        }
    }
    return false;
}

void set_partition(std::istream &input, std::ostream &output) {
    int count;
    long long target;
    if (!(input >> count >> target) || count < 0 || target <= 0) {
        throw std::runtime_error("Input: N target followed by N distinct natural numbers");
    }
    MySet set;
    Array values;
    std::vector<long long> numbers;
    for (int i = 0; i < count; i++) {
        long long value;
        if (!(input >> value) || value <= 0) {
            throw std::runtime_error("Invalid element");
        }
        if (!SETADD(set, std::to_string(value))) {
            throw std::runtime_error("Not a set: duplicate element");
        }
        addArrayEnd(values, std::to_string(value));
        numbers.push_back(value);
    }
    long long sum = std::accumulate(numbers.begin(), numbers.end(), 0LL);
    if (count == 0 || sum % target || *std::max_element(numbers.begin(), numbers.end()) > target) {
        output << "Impossible\n";
        delete[] values.data;
        return;
    }
    std::sort(numbers.rbegin(), numbers.rend());
    int groupCount = (int)(sum / target);
    if (groupCount > count) {
        output << "Impossible\n";
        delete[] values.data;
        return;
    }
    std::vector<long long> groupSums(groupCount, 0);
    std::vector<std::vector<long long>> groups(groupCount);
    if (!findPartition(numbers, target, 0, groupSums, groups)) {
        output << "Impossible\n";
    } else {
        for (auto &group : groups) {
            output << '{';
            for (size_t i = 0; i < group.size(); i++) {
                output << (i ? " " : "") << group[i];
            }
            output << "}\n";
        }
    }
    delete[] values.data;
}
