package main

import "sort"

type Probing int

const (
	Linear Probing = iota
	DoubleHashing
)

type hashState uint8

const (
	hashEmpty hashState = iota
	hashUsed
	hashDeleted
)

type HashEntry struct {
	Key, Value string
}

type hashSlot struct {
	entry HashEntry
	state hashState
}
type HashStats struct{ Probes, Collisions, Capacity int }

// HashTable implements open addressing, the collision strategies from LR-2 variant 19.
type HashTable struct {
	slots                     []hashSlot
	mode                      Probing
	count, probes, collisions int
}

func NewHashTable(p Probing) *HashTable { return &HashTable{slots: make([]hashSlot, 17), mode: p} }
func hashKey(s string) uint64 {
	h := uint64(14695981039346656037)
	for i := 0; i < len(s); i++ {
		h ^= uint64(s[i])
		h *= 1099511628211
	}
	return h
}
func isPrime(n int) bool {
	if n < 2 {
		return false
	}
	for d := 2; d <= n/d; d++ {
		if n%d == 0 {
			return false
		}
	}
	return true
}
func (h *HashTable) ensure() {
	if len(h.slots) == 0 {
		h.slots = make([]hashSlot, 17)
	}
}
func (h *HashTable) step(s string) int {
	if h.mode == Linear {
		return 1
	}
	return 1 + int(hashKey("secondary:"+s)%uint64(len(h.slots)-1))
}
func (h *HashTable) locate(s string) (int, bool) {
	base := int(hashKey(s) % uint64(len(h.slots)))
	step := h.step(s)
	deleted := -1
	for i := 0; i < len(h.slots); i++ {
		k := (base + i*step) % len(h.slots)
		h.probes++
		slot := h.slots[k]
		switch slot.state {
		case hashUsed:
			if slot.entry.Key == s {
				return k, true
			}
			h.collisions++
		case hashDeleted:
			if deleted < 0 {
				deleted = k
			}
		default:
			if deleted >= 0 {
				return deleted, false
			}
			return k, false
		}
	}
	return deleted, false
}
func (h *HashTable) rehash() {
	old := h.slots
	n := len(old)*2 + 1
	for !isPrime(n) {
		n++
	}
	h.slots = make([]hashSlot, n)
	h.count = 0
	for _, s := range old {
		if s.state == hashUsed {
			h.Insert(s.entry.Key, s.entry.Value)
		}
	}
}
func (h *HashTable) Insert(key, value string) bool {
	h.ensure()
	index, found := h.locate(key)
	if found {
		return false
	}
	if (h.count+1)*10 >= len(h.slots)*7 {
		h.rehash()
		index, _ = h.locate(key)
	}
	h.slots[index] = hashSlot{entry: HashEntry{key, value}, state: hashUsed}
	h.count++
	return true
}
func (h *HashTable) Get(key string) (string, bool) {
	h.ensure()
	index, found := h.locate(key)
	if !found {
		return "", false
	}
	return h.slots[index].entry.Value, true
}
func (h *HashTable) Update(key, value string) bool {
	h.ensure()
	index, found := h.locate(key)
	if found {
		h.slots[index].entry.Value = value
	}
	return found
}
func (h *HashTable) Contains(s string) bool { h.ensure(); _, found := h.locate(s); return found }
func (h *HashTable) Erase(s string) bool {
	h.ensure()
	k, found := h.locate(s)
	if !found {
		return false
	}
	h.slots[k] = hashSlot{state: hashDeleted}
	h.count--
	return true
}
func (h *HashTable) Values() []string {
	keys := make([]string, 0, h.count)
	for _, entry := range h.Entries() {
		keys = append(keys, entry.Key)
	}
	return keys
}
func (h *HashTable) Entries() []HashEntry {
	entries := make([]HashEntry, 0, h.count)
	for _, slot := range h.slots {
		if slot.state == hashUsed {
			entries = append(entries, slot.entry)
		}
	}
	sort.Slice(entries, func(i, j int) bool { return entries[i].Key < entries[j].Key })
	return entries
}
func (h *HashTable) Size() int     { return h.count }
func (h *HashTable) Empty() bool   { return h.count == 0 }
func (h *HashTable) Mode() Probing { return h.mode }
func (h *HashTable) Clear() {
	h.slots = make([]hashSlot, 17)
	h.count, h.probes, h.collisions = 0, 0, 0
}
func (h *HashTable) Stats() HashStats { return HashStats{h.probes, h.collisions, len(h.slots)} }
