package main

import "strconv"

// Custom open addressing hash table: expected O(1) operations, amortized resize.
type HashTable struct {
	// Ключи и состояния хранятся в массивах из ЛР-1.
	keys, values, states      Array
	count, probes, collisions int
	double                    bool
}

func newHashTable(useDoubleHash bool) *HashTable {
	table := &HashTable{double: useDoubleHash}
	table.initialize(17)
	return table
}

func (table *HashTable) initialize(capacity int) {
	table.keys = Array{}
	table.values = Array{}
	table.states = Array{}
	for i := 0; i < capacity; i++ {
		table.keys.addToEnd("")
		table.values.addToEnd("")
		table.states.addToEnd("empty")
	}
}

func hashKey(key string) uint64 {
	numeric := key != ""
	for i := 0; i < len(key); i++ {
		if key[i] < '0' || key[i] > '9' {
			numeric = false
			break
		}
	}
	if numeric {
		var sum uint64
		for i := 0; i < len(key); i += 3 {
			end := i + 3
			if end > len(key) {
				end = len(key)
			}
			part, _ := strconv.ParseUint(key[i:end], 10, 64)
			sum += part
		}
		return sum
	}
	hashValue := uint64(14695981039346656037)
	for i := 0; i < len(key); i++ {
		hashValue ^= uint64(key[i])
		hashValue *= 1099511628211
	}
	return hashValue
}

func (table *HashTable) step(key string) int {
	if !table.double {
		return 1
	}
	return 1 + int(hashKey("secondary:"+key)%uint64(len(table.keys.data)-1))
}

func (table *HashTable) locate(key string) (int, bool) {
	base := int(hashKey(key) % uint64(len(table.keys.data)))
	step := table.step(key)
	deleted := -1
	for i := 0; i < len(table.keys.data); i++ {
		index := (base + i*step) % len(table.keys.data)
		table.probes++
		state, _ := table.states.getAt(index)
		storedKey, _ := table.keys.getAt(index)
		if state == "used" {
			if storedKey == key {
				return index, true
			}
			table.collisions++
		} else if state == "deleted" {
			if deleted < 0 {
				deleted = index
			}
		} else {
			if deleted >= 0 {
				return deleted, false
			}
			return index, false
		}
	}
	return deleted, false
}

func isPrime(n int) bool {
	if n < 2 {
		return false
	}
	for divisor := 2; divisor <= n/divisor; divisor++ {
		if n%divisor == 0 {
			return false
		}
	}
	return true
}

func (table *HashTable) rehash() {
	oldKeys, oldValues, oldStates := table.keys, table.values, table.states
	capacity := len(oldKeys.data)*2 + 1
	for !isPrime(capacity) {
		capacity++
	}
	table.initialize(capacity)
	table.count = 0
	for i := 0; i < len(oldKeys.data); i++ {
		state, _ := oldStates.getAt(i)
		if state == "used" {
			key, _ := oldKeys.getAt(i)
			value, _ := oldValues.getAt(i)
			table.put(key, value)
		}
	}
}

func (table *HashTable) add(key string) bool {
	if table.contains(key) {
		return false
	}
	return table.put(key, "true")
}

func (table *HashTable) get(key string) (string, bool) {
	index, found := table.locate(key)
	if !found {
		return "", false
	}
	value, _ := table.values.getAt(index)
	return value, true
}

func (table *HashTable) put(key, value string) bool {
	if (table.count+1)*10 >= len(table.keys.data)*7 {
		table.rehash()
	}
	index, found := table.locate(key)
	if found {
		table.values.setAt(index, value)
		return false
	}
	if index < 0 {
		table.rehash()
		return table.put(key, value)
	}
	table.keys.setAt(index, key)
	table.values.setAt(index, value)
	table.states.setAt(index, "used")
	table.count++
	return true
}

func (table *HashTable) contains(key string) bool {
	_, found := table.locate(key)
	return found
}

func (table *HashTable) remove(key string) bool {
	index, found := table.locate(key)
	if !found {
		return false
	}
	table.keys.setAt(index, "")
	table.values.setAt(index, "")
	table.states.setAt(index, "deleted")
	table.count--
	return true
}
