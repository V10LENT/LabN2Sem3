package main

import (
	"fmt"
	"os"
)

const deletedMarker = "<DELETED>"

type OpenHashTable struct {
	capacity int
	size     int
	table    []string
}

func NewOpenHashTable(cap int) *OpenHashTable {
	return &OpenHashTable{
		capacity: cap,
		size:     0,
		table:    make([]string, cap),
	}
}

func (h *OpenHashTable) hashFunction(key string) int {
	var hash uint64 = 0
	for _, c := range key {
		hash = (hash*31 + uint64(c)) % uint64(h.capacity)
	}
	return int(hash % uint64(h.capacity))
}

func (h *OpenHashTable) Insert(key string) {
	index := h.hashFunction(key)
	start := index
	for {
		if h.table[index] == "" || h.table[index] == deletedMarker {
			h.table[index] = key
			h.size++
			h.saveToFile()
			return
		}
		if h.table[index] == key {
			fmt.Println("Элемент уже существует.")
			return
		}
		index = (index + 1) % h.capacity
		if index == start {
			break
		}
	}
	fmt.Println("Таблица переполнена.")
}

func (h *OpenHashTable) Search(key string) bool {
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

func (h *OpenHashTable) Remove(key string) {
	index := h.hashFunction(key)
	start := index
	for {
		if h.table[index] == "" {
			fmt.Println("Элемент не найден.")
			return
		}
		if h.table[index] == key {
			h.table[index] = deletedMarker
			h.size--
			h.saveToFile()
			return
		}
		index = (index + 1) % h.capacity
		if index == start {
			break
		}
	}
	fmt.Println("Элемент не найден.")
}

func (h *OpenHashTable) LoadFactor() float64 {
	return float64(h.size) / float64(h.capacity)
}

func (h *OpenHashTable) saveToFile() {
	f, err := os.Create("openhash.txt")
	if err != nil {
		fmt.Fprintln(os.Stderr, "Ошибка при записи файла openhash.txt")
		return
	}
	defer f.Close()
	for i := 0; i < h.capacity; i++ {
		value := h.table[i]
		if value == "" {
			value = "EMPTY"
		}
		fmt.Fprintf(f, "%d: %s\n", i, value)
	}
}

func (h *OpenHashTable) Print() {
	fmt.Println("OPEN ADDRESSING TABLE:")
	for i := 0; i < h.capacity; i++ {
		value := h.table[i]
		if value == "" {
			value = "EMPTY"
		}
		fmt.Printf("%d: %s\n", i, value)
	}
}

func main() {
	table := NewOpenHashTable(10)
	table.Insert("apple")
	table.Insert("banana")
	table.Insert("cherry")
	table.Insert("melon")
	table.Insert("pear")
	table.Insert("orange")

	table.Print()
	fmt.Printf("\nLoad Factor: %f\n", table.LoadFactor())
	fmt.Printf("Поиск 'melon': %s\n", map[bool]string{true:"найден",false:"не найден"}[table.Search("melon")])

	table.Remove("banana")
	fmt.Println("\nПосле удаления 'banana':")
	table.Print()
}
