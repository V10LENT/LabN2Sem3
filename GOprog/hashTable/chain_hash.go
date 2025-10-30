package main

import (
	"fmt"
	"os"
)

type ChainHashTable struct {
	capacity int
	size     int
	table    [][]string
}

func NewChainHashTable(cap int) *ChainHashTable {
	return &ChainHashTable{
		capacity: cap,
		size:     0,
		table:    make([][]string, cap),
	}
}

func (h *ChainHashTable) hashFunction(key string) int {
	var hash uint64 = 0
	for _, c := range key {
		hash = (hash*31 + uint64(c)) % uint64(h.capacity)
	}
	return int(hash % uint64(h.capacity))
}

func (h *ChainHashTable) Insert(key string) {
	index := h.hashFunction(key)
	for _, k := range h.table[index] {
		if k == key {
			fmt.Println("Элемент уже существует.")
			return
		}
	}
	h.table[index] = append(h.table[index], key)
	h.size++
	h.saveToFile()
}

func (h *ChainHashTable) Search(key string) bool {
	index := h.hashFunction(key)
	for _, k := range h.table[index] {
		if k == key {
			return true
		}
	}
	return false
}

func (h *ChainHashTable) Remove(key string) {
	index := h.hashFunction(key)
	chain := &h.table[index]
	for i, k := range *chain {
		if k == key {
			// remove element at i
			*chain = append((*chain)[:i], (*chain)[i+1:]...)
			h.size--
			h.saveToFile()
			return
		}
	}
	fmt.Println("Элемент не найден.")
}

func (h *ChainHashTable) LoadFactor() float64 {
	return float64(h.size) / float64(h.capacity)
}

func (h *ChainHashTable) saveToFile() {
	f, err := os.Create("chainhash.txt")
	if err != nil {
		fmt.Fprintln(os.Stderr, "Ошибка при записи файла chainhash.txt")
		return
	}
	defer f.Close()
	for i := 0; i < h.capacity; i++ {
		fmt.Fprintf(f, "%d: ", i)
		for _, k := range h.table[i] {
			fmt.Fprintf(f, "%s -> ", k)
		}
		fmt.Fprintf(f, "NULL\n")
	}
}

func (h *ChainHashTable) Print() {
	fmt.Println("CHAINING TABLE:")
	for i := 0; i < h.capacity; i++ {
		fmt.Printf("%d: ", i)
		for _, k := range h.table[i] {
			fmt.Printf("%s -> ", k)
		}
		fmt.Printf("NULL\n")
	}
}

func main() {
	table := NewChainHashTable(10)
	table.Insert("apple")
	table.Insert("banana")
	table.Insert("cherry")
	table.Insert("melon")
	table.Insert("pear")
	table.Insert("orange")

	table.Print()
	fmt.Printf("\nLoad Factor: %f\n", table.LoadFactor())
	fmt.Printf("Поиск 'cherry': %s\n", map[bool]string{true:"найден",false:"не найден"}[table.Search("cherry")])

	table.Remove("banana")
	fmt.Println("\nПосле удаления 'banana':")
	table.Print()
}
