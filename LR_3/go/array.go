package main

// Array is a dynamic string array. Insertion and removal are O(n).
type Array struct{ data []string }

func (a *Array) Size() int         { return len(a.data) }
func (a *Array) Empty() bool       { return a.Size() == 0 }
func (a *Array) PushBack(v string) { a.data = append(a.data, v) }
func (a *Array) Insert(i int, v string) bool {
	if i < 0 || i > len(a.data) {
		return false
	}
	a.data = append(a.data, "")
	copy(a.data[i+1:], a.data[i:])
	a.data[i] = v
	return true
}
func (a *Array) Erase(i int) bool {
	if i < 0 || i >= len(a.data) {
		return false
	}
	copy(a.data[i:], a.data[i+1:])
	a.data[len(a.data)-1] = ""
	a.data = a.data[:len(a.data)-1]
	return true
}
func (a *Array) Set(i int, v string) bool {
	if i < 0 || i >= len(a.data) {
		return false
	}
	a.data[i] = v
	return true
}
func (a *Array) At(i int) (string, bool) {
	if i < 0 || i >= len(a.data) {
		return "", false
	}
	return a.data[i], true
}
func (a *Array) Contains(v string) bool {
	for _, x := range a.data {
		if x == v {
			return true
		}
	}
	return false
}
func (a *Array) Values() []string { return append([]string{}, a.data...) }
func (a *Array) Clear()           { a.data = nil }
