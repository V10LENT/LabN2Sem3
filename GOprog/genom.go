package main

import (
	"bufio"
	"fmt"
	"os"
	"sort"
	"strings"
)

// saveLettersToFile — сохраняет буквы генома в файл, по одной на строку
func saveLettersToFile(genome, filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Printf("Ошибка при создании файла %s: %v\n", filename, err)
		return
	}
	defer file.Close()

	writer := bufio.NewWriter(file)
	for _, c := range genome {
		writer.WriteString(string(c) + "\n")
	}
	writer.Flush()
}

// loadPairsFromFile — загружает буквы и формирует словарь пар соседних букв с количеством
func loadPairsFromFile(filename string) map[string]int {
	file, err := os.Open(filename)
	if err != nil {
		fmt.Printf("Ошибка при открытии файла %s: %v\n", filename, err)
		return map[string]int{}
	}
	defer file.Close()

	var letters []rune
	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := strings.TrimSpace(scanner.Text())
		if len(line) > 0 {
			letters = append(letters, rune(line[0]))
		}
	}

	pairs := make(map[string]int)
	for i := 0; i+1 < len(letters); i++ {
		p := string(letters[i]) + string(letters[i+1])
		pairs[p]++
	}
	return pairs
}

// printPairs — выводит пары в алфавитном порядке
func printPairs(title string, pairs map[string]int) {
	fmt.Println("\n---", title, "---")
	if len(pairs) == 0 {
		fmt.Println("Нет данных.")
		return
	}
	keys := make([]string, 0, len(pairs))
	for k := range pairs {
		keys = append(keys, k)
	}
	sort.Strings(keys)
	for _, k := range keys {
		fmt.Printf("%s: %d раз(а)\n", k, pairs[k])
	}
}

func main() {
	var genome1, genome2 string

	fmt.Print("Введите первый геном: ")
	fmt.Scanln(&genome1)
	fmt.Print("Введите второй геном: ")
	fmt.Scanln(&genome2)

	saveLettersToFile(genome1, "genome1.txt")
	saveLettersToFile(genome2, "genome2.txt")

	pairs1 := loadPairsFromFile("genome1.txt")
	pairs2 := loadPairsFromFile("genome2.txt")

	similarity := 0
	commonPairs := make(map[string]int)

	for p, count1 := range pairs1 {
		if count2, ok := pairs2[p]; ok {
			minCount := count1
			if count2 < count1 {
				minCount = count2
			}
			if minCount > 0 {
				similarity += minCount
				commonPairs[p] = minCount
			}
		}
	}

	fmt.Println("\n=== РЕЗУЛЬТАТЫ АНАЛИЗА ===")
	fmt.Println("Первый геном:", genome1)
	fmt.Println("Второй геном:", genome2)

	printPairs("Пары первого генома", pairs1)
	printPairs("Пары второго генома", pairs2)

	fmt.Println("\n--- Общие пары ---")
	if len(commonPairs) > 0 {
		keys := make([]string, 0, len(commonPairs))
		for k := range commonPairs {
			keys = append(keys, k)
		}
		sort.Strings(keys)
		for _, k := range keys {
			fmt.Printf("%s: %d совпадение(я)\n", k, commonPairs[k])
		}
	} else {
		fmt.Println("Общих пар не найдено")
	}

	fmt.Println("\n=== КОНЕЧНЫЙ РЕЗУЛЬТАТ ===")
	fmt.Printf("Степень близости геномов: %d\n", similarity)

	totalPossiblePairs := len(genome1) - 1
	if len(genome2)-1 < totalPossiblePairs {
		totalPossiblePairs = len(genome2) - 1
	}

	if totalPossiblePairs > 0 {
		percentage := float64(similarity) / float64(totalPossiblePairs) * 100
		fmt.Printf("Процент совпадения: %.2f%%\n", percentage)
	}
}
