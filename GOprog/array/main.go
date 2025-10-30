package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
	"unicode"
)

// Подсчет заглавных букв в слове
func countCapitalLetters(word string) int {
	count := 0
	for _, c := range word {
		if unicode.IsUpper(c) {
			count++
		}
	}
	return count
}

// Проверка, совпадают ли буквы слова без учета регистра
func lettersMatch(word, dictWord string) bool {
	if len(word) != len(dictWord) {
		return false
	}
	for i := 0; i < len(word); i++ {
		if unicode.ToLower(rune(word[i])) != unicode.ToLower(rune(dictWord[i])) {
			return false
		}
	}
	return true
}

// Проверка ударения
func stressMatches(word, dictWord string) bool {
	if len(word) != len(dictWord) {
		return false
	}
	for i := 0; i < len(word); i++ {
		if unicode.IsUpper(rune(word[i])) != unicode.IsUpper(rune(dictWord[i])) {
			return false
		}
	}
	return true
}

// Проверка корректности слова
func isWordCorrect(word string, dictionary *Array) bool {
	for i := 0; i < dictionary.Length(); i++ {
		dictWord := dictionary.Get(i)
		if lettersMatch(word, dictWord) {
			return stressMatches(word, dictWord)
		}
	}
	return countCapitalLetters(word) == 1
}

// Сохранение словаря в файл
func saveDictionaryToFile(dictionary *Array, filename string) {
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("Ошибка: не удалось открыть файл", filename)
		return
	}
	defer file.Close()

	for i := 0; i < dictionary.Length(); i++ {
		file.WriteString(dictionary.Get(i) + "\n")
	}

	fmt.Println("Словарь сохранен в файл:", filename)
}

func main() {
	dictionary := NewArray("Dictionary", 10)
	reader := bufio.NewReader(os.Stdin)

	fmt.Println("Введите слова для словаря (0 для завершения):")
	for {
		word, _ := reader.ReadString('\n')
		word = strings.TrimSpace(word)

		if word == "0" {
			break
		}
		if countCapitalLetters(word) != 1 {
			fmt.Println("Слово должно содержать ровно одно ударение. Попробуйте снова.")
			continue
		}
		dictionary.PushBack(word)
	}

	saveDictionaryToFile(dictionary, "dictionary.txt")

	fmt.Println("Введите текст Пети:")
	textLine, _ := reader.ReadString('\n')
	textLine = strings.TrimSpace(textLine)

	words := strings.Fields(textLine)
	errors := 0
	incorrectWords := NewArray("Ошибочные слова", 10)

	for _, word := range words {
		if !isWordCorrect(word, dictionary) {
			errors++
			incorrectWords.PushBack(word)
		}
	}

	fmt.Println("Количество ошибок:", errors)
	if errors > 0 {
		fmt.Print("Ошибочные слова: ")
		incorrectWords.Print()
	}
}
