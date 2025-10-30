package main

import (
	"fmt"
	"os"
)

const deletedMarker2 = "<DELETED>"

type ResizableOpenHashTable struct {
	capacity int
	size     int
	table    []string
}

func NewResizableOpenHashTable(cap int) *ResizableOpenHashTable {
	return &ResizableOpenHashTable{
		capacity: cap,
		size:     0,
		table:    make([]string, cap),
	}
}

func (h *ResizableOpenHashTable) hashFunction(key string, mod int) int {
	var hash uint64 = 0
	for _, c := range key {
		hash = (hash*31 + uint64(c)) % uint64(mod)
	}
	return int(hash % uint64(mod))
}

func (h *ResizableOpenHashTable) Resize() {
	oldCap := h.capacity
	h.capacity *= 2
	newTable := make([]string, h.capacity)
	for i := range newTable {
		newTable[i] = ""
	}
	for i := 0; i < oldCap; i++ {
		key := h.table[i]
		if key != "" && key != deletedMarker2 {
			index := h.hashFunction(key, h.capacity)
			for newTable[index] != "" {
				index = (index + 1) % h.capacity
			}
			newTable[index] = key
		}
	}
	h.table = newTable
	fmt.Printf("\nТаблица увеличена до %d ячеек (resize выполнен)\n", h.capacity)
	h.saveToFile()
}

func (h *ResizableOpenHashTable) Insert(key string) {
	if h.LoadFactor() > 0.9 {
		h.Resize()
	}
	index := h.hashFunction(key, h.capacity)
	start := index
	for {
		if h.table[index] == "" || h.table[index] == deletedMarker2 {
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

func (h *ResizableOpenHashTable) Search(key string) bool {
	index := h.hashFunction(key, h.capacity)
	start := index
	for {
		v := h.table[index]
		if v == "" {
			return false
		}
		if v == key {
			return true
		}
		index = (index + 1) % h.capacity
		if index == start {
			break
		}
	}
	return false
}

func (h *ResizableOpenHashTable) Remove(key string) {
	index := h.hashFunction(key, h.capacity)
	start := index
	for {
		if h.table[index] == "" {
			fmt.Println("Элемент не найден.")
			return
		}
		if h.table[index] == key {
			h.table[index] = deletedMarker2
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

func (h *ResizableOpenHashTable) LoadFactor() float64 {
	return float64(h.size) / float64(h.capacity)
}

func (h *ResizableOpenHashTable) saveToFile() {
	f, err := os.Create("openRestructure.txt")
	if err != nil {
		fmt.Fprintln(os.Stderr, "Ошибка при записи файла openRestructure.txt")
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

func (h *ResizableOpenHashTable) Print() {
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
	table := NewResizableOpenHashTable(10)
	table.Insert("apple")
	table.Insert("banana")
	table.Insert("cherry")
	table.Insert("melon")
	table.Insert("pear")
	table.Insert("orange")
	table.Insert("grape")
	table.Insert("kiwi")
	table.Insert("mango")
	table.Insert("lime")
	// table.Insert("lemon") // вызовет resize

	table.Print()
	fmt.Printf("\nLoad Factor: %f\n", table.LoadFactor())
}
