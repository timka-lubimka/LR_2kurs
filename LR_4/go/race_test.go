package main

import "testing"

func BenchmarkRace(b *testing.B) {
	for mode, name := range raceNames {
		b.Run(name, func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				race(mode, 1000, []byte{'A', 'B', 'C', 'D'}, false)
			}
		})
	}
}
