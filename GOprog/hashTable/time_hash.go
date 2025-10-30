package main

import (
	"fmt"
	"math/rand"
	"time"
)

type OpenHashSimple struct {
	capacity int
	size     int
	table    []string
}

func NewOpenHashSimple(cap int) *OpenHashSimple {
	return &OpenHashSimple{
		capacity: cap,
		size:     0,
		table:    make([]string, cap),
	}
}

func (h *OpenHashSimple) hashFunction(key string) int {
	var hash uint64 = 0
	for _, c := range key {
		hash = (hash*31 + uint64(c)) % uint64(h.capacity)
	}
	return int(hash % uint64(h.capacity))
}

func (h *OpenHashSimple) Insert(key string) {
	index := h.hashFunction(key)
	start := index
	for {
		if h.table[index] == "" {
			h.table[index] = key
			h.size++
			return
		}
		if h.table[index] == key {
			return
		}
		index = (index + 1) % h.capacity
		if index == start {
			return
		}
	}
}

func (h *OpenHashSimple) Search(key string) bool {
	index := h.hashFunction(key)
	start := index
	for {
		if h.table[index] == "" {
			return false
		}
		if h.table[index] == key {
			return true
		}
		index = (index + 1) % h.capacity
		if index == start {
			break
		}
	}
	return false
}

type ChainHashSimple struct {
	capacity int
	size     int
	table    [][]string
}

func NewChainHashSimple(cap int) *ChainHashSimple {
	return &ChainHashSimple{
		capacity: cap,
		size:     0,
		table:    make([][]string, cap),
	}
}

func (h *ChainHashSimple) hashFunction(key string) int {
	var hash uint64 = 0
	for _, c := range key {
		hash = (hash*31 + uint64(c)) % uint64(h.capacity)
	}
	return int(hash % uint64(h.capacity))
}

func (h *ChainHashSimple) Insert(key string) {
	index := h.hashFunction(key)
	for _, k := range h.table[index] {
		if k == key {
			return
		}
	}
	h.table[index] = append(h.table[index], key)
	h.size++
}

func (h *ChainHashSimple) Search(key string) bool {
	index := h.hashFunction(key)
	for _, k := range h.table[index] {
		if k == key {
			return true
		}
	}
	return false
}

func randomKey(length int) string {
	b := make([]rune, length)
	for i := range b {
		b[i] = rune('a' + rand.Intn(26))
	}
	return string(b)
}

func main() {
	rand.Seed(time.Now().UnixNano())
	N := 10000
	M := 5000
	capacity := 15000

	openTable := NewOpenHashSimple(capacity)
	chainTable := NewChainHashSimple(capacity)
	dataset := make([]string, 0, N)

	for i := 0; i < N; i++ {
		key := randomKey(6)
		dataset = append(dataset, key)
		openTable.Insert(key)
		chainTable.Insert(key)
	}

	queries := make([]string, 0, M)
	for i := 0; i < M/2; i++ {
		queries = append(queries, dataset[rand.Intn(len(dataset))])
	}
	for i := M / 2; i < M; i++ {
		queries = append(queries, randomKey(6))
	}

	startOpen := time.Now()
	for _, q := range queries {
		openTable.Search(q)
	}
	openTime := time.Since(startOpen)

	startChain := time.Now()
	for _, q := range queries {
		chainTable.Search(q)
	}
	chainTime := time.Since(startChain)

	fmt.Printf("N = %d, M = %d\n", N, M)
	fmt.Println("-----------------------------------")
	fmt.Println("Метод открытой адресации:")
	fmt.Printf("  Load Factor: %f\n", float64(openTable.size)/float64(openTable.capacity))
	fmt.Printf("  Время поиска: %f мс\n\n", float64(openTime.Milliseconds()))

	fmt.Println("Метод цепочек:")
	fmt.Printf("  Load Factor: %f\n", float64(chainTable.size)/float64(chainTable.capacity))
	fmt.Printf("  Время поиска: %f мс\n", float64(chainTime.Milliseconds()))
	fmt.Println("-----------------------------------")
}
