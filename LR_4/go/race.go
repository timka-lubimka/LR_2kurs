package main

import (
	"fmt"
	"math/rand"
	"runtime"
	"sort"
	"strings"
	"sync"
	"sync/atomic"
	"time"
)

var raceNames = [...]string{"Mutex", "Semaphore", "Barrier", "SpinLock", "SpinWait", "Monitor"}

type runner struct {
	position int
	elapsed  time.Duration
}

type raceBarrier struct {
	changed    *sync.Cond
	count      int
	arrived    int
	generation int
}

func (b *raceBarrier) wait() {
	b.changed.L.Lock()
	defer b.changed.L.Unlock()
	generation := b.generation
	b.arrived++
	if b.arrived == b.count {
		b.arrived = 0
		b.generation++
		b.changed.Broadcast()
		return
	}
	for generation == b.generation {
		b.changed.Wait()
	}
}

type raceMonitor struct {
	changed *sync.Cond
	busy    bool
}

func (m *raceMonitor) enter() {
	m.changed.L.Lock()
	for m.busy {
		m.changed.Wait()
	}
	m.busy = true
	m.changed.L.Unlock()
}

func (m *raceMonitor) leave() {
	m.changed.L.Lock()
	m.busy = false
	m.changed.Signal()
	m.changed.L.Unlock()
}

func race(mode, distance int, symbols []byte, show bool) time.Duration {
	runners := make([]runner, len(symbols))
	var ready, done sync.WaitGroup
	var mutex sync.Mutex
	var spin, startSignal atomic.Bool
	semaphore := make(chan struct{}, 1)
	start := make(chan struct{})
	barrier := raceBarrier{changed: sync.NewCond(&sync.Mutex{}), count: len(symbols)}
	monitor := raceMonitor{changed: sync.NewCond(&sync.Mutex{})}
	var started time.Time
	ready.Add(len(runners))
	done.Add(len(runners))
	for i := range runners {
		go func(i int) {
			defer done.Done()
			ready.Done()
			if mode == 4 {
				for !startSignal.Load() {
					runtime.Gosched()
				}
			} else {
				<-start
			}
			current := &runners[i]
			for step := 0; step < distance; step++ {
				switch mode {
				case 0:
					mutex.Lock()
					current.position++
					mutex.Unlock()
				case 1:
					semaphore <- struct{}{}
					current.position++
					<-semaphore
				case 2:
					current.position++
					barrier.wait()
				case 3:
					for !spin.CompareAndSwap(false, true) {
						runtime.Gosched()
					}
					current.position++
					spin.Store(false)
				case 4:
					current.position++
				case 5:
					monitor.enter()
					current.position++
					monitor.leave()
				}
				if show {
					if current.position%max(1, distance/4) == 0 || current.position == distance {
						fmt.Printf("Goroutine %d %s\n", i+1, strings.Repeat(string(symbols[i]), current.position))
					}
					time.Sleep(time.Duration(1+i%3) * time.Millisecond)
				}
			}
			current.elapsed = time.Since(started)
		}(i)
	}
	ready.Wait()
	started = time.Now()
	startSignal.Store(true)
	close(start)
	done.Wait()
	elapsed := time.Since(started)
	if show {
		order := make([]int, len(runners))
		for i := range order {
			order[i] = i
		}
		sort.SliceStable(order, func(a, b int) bool {
			return runners[order[a]].elapsed < runners[order[b]].elapsed
		})
		for place, i := range order {
			fmt.Printf("%d. Goroutine %d %s %s\n", place+1, i+1,
				strings.Repeat(string(symbols[i]), runners[i].position), runners[i].elapsed)
		}
	}
	return elapsed
}

func runRace() {
	fmt.Print("Workers (1..64), distance (1..100000), mode (1..6; 0 = benchmark all)\n")
	fmt.Print("1 Mutex | 2 Semaphore | 3 Barrier | 4 SpinLock | 5 SpinWait | 6 Monitor\n> ")
	var count, distance, mode int
	if _, err := fmt.Fscan(input, &count, &distance, &mode); err != nil {
		return
	}
	if count < 1 || count > 64 || distance < 1 || distance > 100000 || mode < 0 || mode > 6 {
		fmt.Println("Invalid parameters")
		return
	}
	symbols := make([]byte, count)
	for i := range symbols {
		symbols[i] = byte(33 + rand.Intn(94))
	}
	if mode != 0 {
		if distance > 200 {
			fmt.Println("For the demonstration use a distance of at most 200")
			return
		}
		elapsed := race(mode-1, distance, symbols, true)
		fmt.Printf("%s: %s\n", raceNames[mode-1], elapsed)
		return
	}
	for i, name := range raceNames {
		race(i, distance, symbols, false)
		times := make([]time.Duration, 5)
		for j := range times {
			times[j] = race(i, distance, symbols, false)
		}
		sort.Slice(times, func(a, b int) bool { return times[a] < times[b] })
		fmt.Printf("%s: %s (median of 5)\n", name, times[2])
	}
	fmt.Println("Barrier synchronizes every step; SpinWait handles the start only.")
}
