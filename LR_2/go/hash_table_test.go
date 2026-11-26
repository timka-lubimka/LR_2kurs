package main

import (
	"strconv"
	"testing"
)

func TestHashPairs(t *testing.T) {
	for _, double := range []bool{false, true} {
		h := newHashTable(double)
		for i := 0; i < 200; i++ {
			h.put(strconv.Itoa(i), "value"+strconv.Itoa(i))
		}
		for i := 0; i < 200; i++ {
			v, ok := h.get(strconv.Itoa(i))
			if !ok || v != "value"+strconv.Itoa(i) {
				t.Fatal(i, v, ok)
			}
		}
		h.put("1", "changed")
		if v, ok := h.get("1"); !ok || v != "changed" {
			t.Fatal("update")
		}
		h.put("empty", "")
		if v, ok := h.get("empty"); !ok || v != "" {
			t.Fatal("empty")
		}
		h.remove("1")
		if _, ok := h.get("1"); ok {
			t.Fatal("delete")
		}
		if _, ok := h.get("missing"); ok {
			t.Fatal("missing")
		}
		h.put("1", "again")
		if v, ok := h.get("1"); !ok || v != "again" {
			t.Fatal("reinsert")
		}
	}
}
