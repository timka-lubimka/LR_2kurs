#include "hash_task.h"
#include "hash_table.h"
#include <stdexcept>
#include <string>
#include <vector>

void hash_task(std::istream& input, std::ostream& output) {
    int n;
    if (!(input >> n) || n < 0) throw std::runtime_error("Expected pair count >= 0");
    std::vector<std::pair<std::string,std::string>> pairs;
    for (int i=0;i<n;++i) {
        std::string key,value;
        if (!(input >> key >> value)) throw std::runtime_error("Expected key value");
        pairs.push_back({key,value});
    }
    HashTable linear(false), doubled(true);
    for (const auto& pair:pairs) { linear.put(pair.first,pair.second); doubled.put(pair.first,pair.second); }
    int q;
    if (!(input >> q) || q<0) throw std::runtime_error("Expected query count >= 0");
    for (int i=0;i<q;++i) {
        std::string command,key,value;
        if (!(input >> command >> key)) throw std::runtime_error("Expected command key");
        if (command=="SET") {
            if (!(input >> value)) throw std::runtime_error("Expected value");
            linear.put(key,value); doubled.put(key,value);
        } else if (command=="GET") {
            bool a=linear.get(key,value); std::string other;
            bool b=doubled.get(key,other);
            if (a!=b || (a && value!=other)) throw std::runtime_error("Tables disagree");
            output << (a?value:"NOT_FOUND") << '\n';
        } else if (command=="DEL") { linear.remove(key); doubled.remove(key); }
        else throw std::runtime_error("Use SET, GET or DEL");
    }
    output << "Linear probing: count=" << linear.count << " probes=" << linear.probes << '\n';
    output << "Double hashing: count=" << doubled.count << " probes=" << doubled.probes << '\n';
}
