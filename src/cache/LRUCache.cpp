#include "LRUCache.h"

LRUCache::LRUCache(int cap) : capacity(cap) {}

int LRUCache::get(int key) {
    if (map.find(key) == map.end()) return -1;
    auto it = map[key];
    cache.splice(cache.begin(), cache, it);
    return it->second;
}

void LRUCache::put(int key, int value) {
    if (map.find(key) != map.end()) {
        auto it = map[key];
        it->second = value;
        cache.splice(cache.begin(), cache, it);
        return;
    }
    if (cache.size() == capacity) {
        auto last = cache.back();
        map.erase(last.first);
        cache.pop_back();
    }
    cache.emplace_front(key, value);
    map[key] = cache.begin();
}