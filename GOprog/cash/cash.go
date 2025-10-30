package main

import (
	"bufio"
	"container/list"
	"fmt"
	"os"
	"strconv"
	"strings"
)

type Pair struct {
	key, value int
}

type LRUCache struct {
	capacity  int
	cacheList *list.List
	cacheMap  map[int]*list.Element
}

func NewLRUCache(cap int) *LRUCache {
	return &LRUCache{
		capacity:  cap,
		cacheList: list.New(),
		cacheMap:  make(map[int]*list.Element),
	}
}

func (c *LRUCache) moveToBack(key, value int) {
	elem := c.cacheMap[key]
	c.cacheList.Remove(elem)
	newElem := c.cacheList.PushBack(Pair{key, value})
	c.cacheMap[key] = newElem
}

func (c *LRUCache) Set(key, value int) {
	if _, ok := c.cacheMap[key]; ok {
		// элемент уже есть — перемещаем в конец (самый новый)
		c.moveToBack(key, value)
	} else {
		// если кэш заполнен — удаляем старейший
		if c.cacheList.Len() >= c.capacity {
			front := c.cacheList.Front()
			if front != nil {
				p := front.Value.(Pair)
				delete(c.cacheMap, p.key)
				c.cacheList.Remove(front)
			}
		}
		// добавляем новый
		newElem := c.cacheList.PushBack(Pair{key, value})
		c.cacheMap[key] = newElem
	}
}

func (c *LRUCache) Get(key int) int {
	if elem, ok := c.cacheMap[key]; ok {
		value := elem.Value.(Pair).value
		c.moveToBack(key, value)
		return value
	}
	return -1
}

func (c *LRUCache) PrintCache() {
	fmt.Printf("Cache Size = %d : ", c.cacheList.Len())
	for e := c.cacheList.Front(); e != nil; e = e.Next() {
		p := e.Value.(Pair)
		fmt.Printf("%d -> %d", p.key, p.value)
		if e.Next() != nil {
			fmt.Print(", ")
		}
	}
	fmt.Println()
}

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Print("Введите емкость кэша: ")
	capStr, _ := reader.ReadString('\n')
	cap, _ := strconv.Atoi(strings.TrimSpace(capStr))

	fmt.Print("Введите количество запросов: ")
	qStr, _ := reader.ReadString('\n')
	q, _ := strconv.Atoi(strings.TrimSpace(qStr))

	cache := NewLRUCache(cap)

	fmt.Printf("Введите %d запросов (SET x y или GET x):\n", q)
	for i := 0; i < q; i++ {
		line, _ := reader.ReadString('\n')
		line = strings.TrimSpace(line)
		parts := strings.Fields(line)
		if len(parts) == 0 {
			continue
		}

		cmd := parts[0]
		switch cmd {
		case "SET":
			if len(parts) != 3 {
				fmt.Println("Ошибка: команда SET требует 2 аргумента.")
				continue
			}
			key, _ := strconv.Atoi(parts[1])
			value, _ := strconv.Atoi(parts[2])
			cache.Set(key, value)
			fmt.Printf("SET %d %d : ", key, value)
			cache.PrintCache()
		case "GET":
			if len(parts) != 2 {
				fmt.Println("Ошибка: команда GET требует 1 аргумент.")
				continue
			}
			key, _ := strconv.Atoi(parts[1])
			res := cache.Get(key)
			fmt.Printf("GET %d : %d | ", key, res)
			cache.PrintCache()
		default:
			fmt.Printf("Некорректная команда: %s\n", line)
		}
	}
}
