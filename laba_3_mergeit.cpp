#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>

using namespace std;

char toLowerCase(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A' + 'a';
    }
    return c;
}
bool hasNumber(const string& word) {
    for (char c : word) {
        if (c >= '0' && c <= '9') {
            return true;
        }
    }
    return false;
}
bool hasLetter(const string& word) {
    for (char c : word) {
        if (toLowerCase(c) >= 'a' && toLowerCase(c) <= 'z'){
            return true;
            break;
        }
    }
    return false;
}
bool isPunctuation(char c) {
    return c == '.' || c == ',' || c == '!' || c == '?' ||
           c == ';' || c == ':' || c == '-' || c == '(' || c == ')' || c == '"';
}
bool comesAfter(const string& first, const string& second) {
    int minLength;

    if (first.length() < second.length()) {
        minLength = first.length();
    } else {
        minLength = second.length();
    }

    for (int i = 0; i < minLength; ++i) {
        char firstLetter = toLowerCase(first[i]);
        char secondLetter = toLowerCase(second[i]);

        if (firstLetter > secondLetter) {
            return true;
        }

        if (firstLetter < secondLetter) {
            return false;
        }
    }
    return first.length() > second.length();
}

vector<string> getWords(const string& text, vector<string>& words) {
    words.clear();
    string currentWord;
    for (char c : text) {
        if (c != ' ' && c != '\n' && c != '\t' && c != '\r' && !(isPunctuation(c))) {
            currentWord += c;
        } else if (!currentWord.empty()) {
            words.push_back(currentWord);
            currentWord.clear();
        }
    }

    if (!currentWord.empty()) {
        words.push_back(currentWord);
    }
    return words;
}
void inputText(string& text) {
    cout << "Введите текст: ";
    getline(cin, text);
}
void inputFromFile(string& text) {
    string fileName;
    cout << "Введите путь к файлу: ";
    getline(cin, fileName);

    ifstream file(fileName);
    while (!file.is_open()) {
        cout << "Не удалось открыть файл. Введите путь ещё раз: ";
        getline(cin, fileName);
        file.clear();
        file.open(fileName);
    }

    stringstream buffer;
    buffer << file.rdbuf();
    text = buffer.str();
    cout << "Текст загружен из файла.\n";
}

void splitText(vector<string> words) {
    cout << "Слова:\n";
    for (const string& word : words) {
        cout << word << '\n';
    }
}

void cleanSpaces(const string& text) {
    bool needSpace = false;
    bool hasText = false;
    cout << "Очищенные пробелы: ";
    for (char c : text) {
        if (c == ' ' || c == '\n' || c == '\t' || c == '\r') {
            if (hasText) {
                needSpace = true;
            }
        }
        else {
            if (needSpace && c != '.') {
                cout << ' ';
            }
            cout << c;
            needSpace = false;
            hasText = true;
        }
    }
    cout << '\n';
}
void cleanPunctuation(const string& text) {
    string cleanText = "";
    for (int i = 0; i < text.length(); ++i) {
        if (isPunctuation(text[i])) {
            char firstChar = text[i];
            int dots = 0;
            if (firstChar == '.') {
                int j = i;
                while (j < text.length() && text[j] == '.') {
                    ++dots;
                    ++j;
                }
            }
            if (dots >= 3) {
                cleanText += "...";
            }
            else {
                cleanText += firstChar;
            }
            while (i + 1 < text.length() && isPunctuation(text[i + 1])) {
                ++i;
            }
        }
        else {
            cleanText += text[i];
        }
    }
    cout << "Очищенная пунктуация: " << cleanText << '\n';
}
void fixCapitals(vector<string> words) {
    for (string& word : words) {
        for (char& c : word) {
            if (c >= 'A' && c <= 'Z') {
                c = c - 'A' + 'a';
            }
        }

        if (!word.empty() && word[0] >= 'a' && word[0] <= 'z') {
            word[0] = word[0] - 'a' + 'A';
        }
    }

    cout << "Исправленный регистр: ";
    for (int i = 0; i < static_cast<int>(words.size()); ++i) {
        if (i > 0) {
            cout << ' ';
        }
        cout << words[i];
    }
    cout << '\n';
}

void reverseWordOrder(vector<string> words) {
    cout << "Слова в обратном порядке: ";
    for (int i = static_cast<int>(words.size()) - 1; i >= 0; --i) {
        cout << words[i];
        if (i > 0) {
            cout << ' ';
        }
    }
    cout << '\n';
}
void alphabeticalSort(vector<string> words) {
    if (words.size() == 0) {
    cout << "Нет слов для сортировки.\n";
    return;
    }
    for (int i = 0; i < words.size() - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < words.size() - i - 1; ++j) {
            if (comesAfter(words[j], words[j + 1])) {
                string temporary = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temporary;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
    cout << "Слова в алфавитном порядке: ";
    for (const string& word : words) {
        cout << word << ' ';
    }
    cout << '\n';
}    
void withoutNumbers(vector<string> words) {
    cout << "Слова без чисел: ";
    bool firstWord = true;

    for (const string& word : words) {
        bool hasNumber = false;

        for (char c : word) {
            if (c >= '0' && c <= '9') {
                hasNumber = true;
                break;
            }
        }

        if (!hasNumber) {
            if (!firstWord) {
                cout << ' ';
            }
            cout << word;
            firstWord = false;
        }
    }
    cout << '\n';
}
void hasMatchingLetters(vector<string> words) {
    cout << "Слова с совпадающими буквами: ";
    for (const string& word : words) {
        bool hasMatching = false;
        for (int j = 0; j < word.length(); ++j) {
            char c = toLowerCase(word[j]);
            if (c < 'a' || c > 'z') {
                continue;
            }
            for (int k = j + 1; k < word.length(); ++k) {
                if (c == toLowerCase(word[k])) {
                    hasMatching = true;
                    break;
                }
            }
            if (hasMatching) {
                break;
            }
        }
        if (hasMatching) {
            cout << word << ' ';
        }
    }
    cout << '\n';
}
void hasFirstLetterMultipleTime(vector<string> words) {
    for (const string& word : words) {
        char firstLetter = toLowerCase(word[0]);
        if (firstLetter < 'a' || firstLetter > 'z') {
            continue;
        }
        bool hasMatching = false;
        for (int j = 1; j < word.length(); ++j) {
            if (toLowerCase(word[j]) == firstLetter) {
                hasMatching = true;
                break;
            }
        }
        if (hasMatching) {
            cout << word << ' ';
        }
    }
    cout << '\n';
}
void groupByContents(vector<string> words) {
    cout << "\nСлова, содержащие только буквы: ";
    for (const string& word : words) {
        if (!hasNumber(word) && hasLetter(word)) {
            cout << word << ' ';
        }
    }
    cout << "\nСлова, содержащие только цифры: ";
    for (const string& word : words) {
        if (hasNumber(word) && !hasLetter(word)) {
            cout << word << ' ';
        }
    }
    cout << "\nСлова, содержащие и буквы, и цифры: ";
    for (const string& word : words) {
        if (hasNumber(word) && hasLetter(word)) {
            cout << word << ' ';
        }
    }
    cout << '\n';
}
    
void firstCapitalLetter(vector<string> words){
    cout << "Слова с первой заглавной буквой: ";
    for (string& word : words) {
        if (!word.empty() && word[0] >= 'a' && word[0] <= 'z') {
            word[0] = word[0] - 'a' + 'A';
        }
        cout << word << ' ';
    }
}
void wordLength(vector<string> words) {
    cout << "Длина слов: ";
    for (const string& word : words) {
        cout << word << ": " << word.length() << ",  ";
    }
    cout << '\n';
}
void removeSelectChars(vector<string> words) {
    string charsToRemove;
    cout << "Введите символы, которые нужно удалить: ";
    getline(cin, charsToRemove);
    for (const string& word : words) {
        string tempWord = "";
        for (int i = 0; i < word.length(); ++i) {
            bool remove = false;
            for (char c : charsToRemove) {
                if (toLowerCase(word[i]) == toLowerCase(c)) {
                    remove = true;
                    break;
                }
            }
            if (!remove) {
                tempWord += word[i];
            }
        }
        cout << tempWord << ' ';
    }
    cout << '\n';
}
void replaceNumsToLetters(vector<string> words){
    cout << "Замена цифр 1-9 на a-i: ";
    for (const string& word : words){
        string tempWord = "";
        for (char c : word){
            if (c > '0' && c <= '9'){
                tempWord += 'a' + (c - '1');
            }
            else{
                tempWord += c;
            }
        }
    cout << tempWord << " ";
    }
}
void moveNumsToEnd(vector<string> words){
    for (const string& word : words){
        if (hasNumber(word)){
            string tempWord = "";
            string tempNums = "";
            for (char c : word){
                if (c >= '0' && c <= '9'){
                    tempNums += c;
                }
                else{
                    tempWord += c;
                }
            }
            tempWord += tempNums;
            cout << tempWord << " ";
        }
        else{
        cout << word << " ";
        }
    }
}
void verticalOutput(vector<string> words) {
    for (const string& word : words) {
        for (int i = 0; i < word.length(); ++i) {
            cout << word[i] << '\n';
        }
        cout << '\n';
    }
}
void twoColumnsOutput(vector<string> words) {
    int maxLength = 0;
    for (const string& word : words) {
        if (word.length() > maxLength) {
            maxLength = word.length();
        }
    }
    for (int i = 0; i < words.size(); ++i) {
        for (int j = words[i].length(); j < maxLength; ++j) {
            cout << ' ';
        }
        cout << words[i];
        if ((i + 1) % 2 == 0 || i + 1 == words.size()) {
            cout << '\n';
        }
        else {
            cout << "   ";
        }
    }
}

vector<int> linearSearch(const string& text, const string& searchWord) {
    vector<int> positions;
    if (searchWord.length() == 0) {
        return positions;
    }

    for (int i = 0; i + searchWord.length() <= text.length(); ++i) {
        bool found = true;
        for (int j = 0; j < searchWord.length(); ++j) {
            if (text[i + j] != searchWord[j]) {
                found = false;
                break;
            }
        }
        if (found) {
            positions.push_back(i);
        }
    }
    return positions;
}
vector<int> kmpSearch(const string& text, const string& searchWord) {
    vector<int> positions;
    int n = text.length();
    int m = searchWord.length();
    if (m == 0 || m > n) {
        return positions;
    }
    vector<int> prefix(m, 0);
    int j = 0;
    for (int i = 1; i < m; ++i) {
        while (j > 0 && searchWord[i] != searchWord[j]) {
            j = prefix[j - 1];
        }

        if (searchWord[i] == searchWord[j]) {
            ++j;
        }
        prefix[i] = j;
    }
    j = 0;

    for (int i = 0; i < n; ++i) {
        while (j > 0 && text[i] != searchWord[j]) {
            j = prefix[j - 1];
        }
        if (text[i] == searchWord[j]) {
            ++j;
        }
        if (j == m) {
            positions.push_back(i - m + 1);
            j = prefix[j - 1];
        }
    }
    return positions;
}
vector<int> boyerMooreSearch(const string& text, const string& pattern) {
    vector<int> positions;
    int n = text.length();
    int m = pattern.length();
    if (m == 0 || m > n) {
        return positions;
    }
    int last[256];
    for (int i = 0; i < 256; i++) {
        last[i] = -1;
    }
    for (int i = 0; i < m; i++) {
        unsigned char c = pattern[i];
        last[c] = i;
    }
    int start = 0;
    while (start <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[start + j]) {
            j--;
        }
        if (j < 0) {
            positions.push_back(start);
            start++;
        }
        else {
            unsigned char c = text[start + j];
            int shift = j - last[c];
            if (shift < 1) {
                shift = 1;
            }
            start += shift;
        }
    }
    return positions;
}
void compareSearches(const string& text) {
    string searchWord;
    cout << "Введите подстроку для сравнения: ";
    getline(cin, searchWord);
    if (searchWord.length() == 0) {
        cout << "Пустую строку искать нельзя!\n";
        return;
    }
    const int repeats = 1000;
    vector<int> linearPositions;
    vector<int> kmpPositions;
    vector<int> boyerPositions;
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; ++i) {
        linearPositions = linearSearch(text, searchWord);
    }
    auto finish = chrono::steady_clock::now();
    double linearTime = chrono::duration<double, micro>(finish - start).count() / repeats;
    start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; ++i) {
        kmpPositions = kmpSearch(text, searchWord);
    }
    finish = chrono::steady_clock::now();
    double kmpTime = chrono::duration<double, micro>(finish - start).count() / repeats;
    start = chrono::steady_clock::now();
    for (int i = 0; i < repeats; ++i) {
        boyerPositions = boyerMooreSearch(text, searchWord);
    }
    finish = chrono::steady_clock::now();
    double boyerTime = chrono::duration<double, micro>(finish - start).count() / repeats;
    cout << "Длина текста: " << text.length() << "\n";
    cout << "Длина подстроки: " << searchWord.length() << "\n";
    cout << "Количество запусков: " << repeats << "\n";
    cout << "Среднее время одного поиска:\n";
    cout << "Линейный: " << linearTime << " мкс\n";
    cout << "КМП: " << kmpTime << " мкс\n";
    cout << "Бойер-Мур: " << boyerTime << " мкс\n";
    if (linearPositions == kmpPositions && linearPositions == boyerPositions) {
        cout << "Результаты всех трёх алгоритмов совпадают.\n";
        if (linearPositions.size() == 0) {
            cout << "Вхождения не найдены.\n";
        }
        else {
            cout << "Позиции: ";
            for (int i = 0; i < linearPositions.size(); ++i) {
                cout << linearPositions[i] << " ";
            }
            cout << "\n";
        }
    }
    else {
        cout << "Результаты алгоритмов различаются!\n";
    }
}

void checkForPalindrome(){
    string textLine;
    cout << "Введите строку для проверки: ";
    getline(cin, textLine);
    string cleanLine = "";
    string reverseLine = "";
    for (int i = 0; i < textLine.length(); ++i){
        if (!(isPunctuation(textLine[i]) || textLine[i] == ' ')){
            cleanLine += toLowerCase(textLine[i]);
        }
    }
    for (int i = (textLine.length()-1); i >= 0; --i){
        if (!(isPunctuation(textLine[i]) || textLine[i] == ' ')){
            reverseLine += toLowerCase(textLine[i]);
        }
    }
    cout << "Строка без знаков препинания:              " << cleanLine << "\n";
    cout << "Строка без знаков препинания, развернутая: " << reverseLine << "\n";
    bool isSame = true;
    for (int i = 0; i < cleanLine.length(); ++i){
        if (cleanLine[i] != reverseLine[i]){
            isSame = false;
            break;
        }
    }
    if (isSame){
        cout << "Строка является палиндромом";
    }
    else{
        cout << "Строка не является палиндромом";
    }
}



int main() {
    int choice;
    string text;
    string searchWord = "";
    while (true) {
        cout << "1. Ввести текст с клавиатуры\n";
        cout << "2. Загрузить текст из файла\n";
        cout << "3. Использовать тестовый текст\n";
        cout << "0. Выход\n";
        cout << "Выберите источник текста: ";

        if (!(cin >> choice)) {
            cout << "Ошибка: введите число!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            inputText(text);
            break;
        }
        if (choice == 2) {
            inputFromFile(text);
            break;
        }
        if (choice == 3) {
            text = "aNnA,,,   banana   ababa   cat   405   b2b   2a1b0   cat   level   \
            19   dog...   Anna   . wwwWw!!!...";
            break;
        }
        if (choice == 0) {
            return 0;
        }
        cout << "Неверный выбор. Попробуйте снова.\n";
    }

    while (true) {
        cout << "\n \nРазбиение текста на слова:\n";
        cout << "   1. Разделить текст\n";
        cout << "Обработка текста:\n";
        cout << "   2. Очистить пробелы\n";
        cout << "   3. Очистить пунктуацию\n";
        cout << "   4. Исправить регистр\n";
        cout << "Выборка слов:\n";
        cout << "   5. Вывести слова в обратном порядке\n";
        cout << "   6. Сортировка по алфавиту\n";
        cout << "   7. Вывести слова без чисел\n";
        cout << "   8. Вывести слова с совпадающими буквами\n";
        cout << "   9. Вывести слова, у которых первая буква встречается несколько раз\n";
        cout << "  10. Группировка слов по наличию букв и цифр\n";
        cout << "Преобразование слов:\n";
        cout << "  11. Сделать первую букву заглавной\n";
        cout << "  12. Вывести длину слов\n";   
        cout << "  13. Удалить введенные символы\n";
        cout << "  14. Заменить цифры 1-9 на a-i\n";
        cout << "  15. Смещение цифр в конец слова\n";
        cout << "  16. Вертикальный вывод слов\n";
        cout << "  17. Вывод слов в две колонки\n";
        cout << "Поиск:\n";
        cout << "  18. Линейный поиск\n";
        cout << "  19. КМП поиск\n";                 // типа понять
        cout << "  20. Поиск Бойера-Мура\n";         // типа понять 
        cout << "  21. Сравнение времени трех поисков\n";
        cout << "Индивидуальное задание:\n";
        cout << "  22. Проверка на палиндром\n";
        cout << "\n67. Вывод текста\n";
        cout << "0. Выход\n";
        cout << "Выберите пункт: ";

        if (!(cin >> choice)) {
            cout << "Ошибка: введите число!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        vector<string> words;

        switch (choice) {
            case 1:
                splitText(getWords(text, words));
                break;
            case 2:
                cleanSpaces(text);
                break;
            case 3:
                cleanPunctuation(text);
                break;
            case 4:
                fixCapitals(getWords(text, words));
                break;
            case 5:
                reverseWordOrder(getWords(text, words));
                break;
            case 6:
                alphabeticalSort(getWords(text, words));
                break;
            case 7:
                withoutNumbers(getWords(text, words));
                break;
            case 8:
                hasMatchingLetters(getWords(text, words));
                break;
            case 9:
                hasFirstLetterMultipleTime(getWords(text, words));
                break;
            case 10:
                groupByContents(getWords(text, words));
                break;
            case 11:
                firstCapitalLetter(getWords(text, words));
                break;
            case 12:
                wordLength(getWords(text, words));
                break; 
            case 13:
                removeSelectChars(getWords(text, words));
                break;
            case 14:
                replaceNumsToLetters(getWords(text, words));
                break;
            case 15:
                moveNumsToEnd(getWords(text, words));
                break;
            case 16:
                verticalOutput(getWords(text, words));
                break;
            case 17:
                twoColumnsOutput(getWords(text, words));
                break;
            case 18: {
                cout << "Введите слово для поиска: ";
                getline(cin, searchWord);
                if (searchWord.length() == 0) {
                    cout << "Пустую строку искать нельзя!\n";
                    break;
                }
                vector<int> positions = linearSearch(text, searchWord);
                if (positions.size() == 0) {
                    cout << "Вхождения не найдены.\n";
                }
                else {
                    cout << "Найдены вхождения на позициях: ";

                    for (int i = 0; i < positions.size(); ++i) {
                        cout << positions[i] << " ";
                    }
                    cout << "\n";
                }
                break;
            }
            case 19: {
                cout << "Введите слово для поиска: ";
                getline(cin, searchWord);
                if (searchWord.length() == 0) {
                    cout << "Пустую строку искать нельзя!\n";
                    break;
                }
                vector<int> positions = kmpSearch(text, searchWord);
                if (positions.size() == 0) {
                    cout << "Вхождения не найдены.\n";
                }
                else {
                    cout << "Найдены вхождения на позициях: ";
                    for (int i = 0; i < positions.size(); ++i) {
                        cout << positions[i] << " ";
                    }
                    cout << "\n";
                }
                break;
            }
            case 20: {
                cout << "Введите слово для поиска: ";
                getline(cin, searchWord);
                if (searchWord.length() == 0) {
                    cout << "Пустую строку искать нельзя!\n";
                    break;
                }
                vector<int> positions = boyerMooreSearch(text, searchWord);
                if (positions.size() == 0) {
                    cout << "Вхождения не найдены.\n";
                }
                else {
                    cout << "Найдены вхождения на позициях: ";

                    for (int i = 0; i < positions.size(); ++i) {
                        cout << positions[i] << " ";
                    }
                    cout << "\n";
                }
                break;
            }
            case 21:
                compareSearches(text);
                break;
            case 22:
                checkForPalindrome();
                break;
            case 67:
                cout << text << "\n";
                break;
            case 0:
                return 0;
            default:
                cout << "Неверный выбор. Попробуйте снова.\n";
        }
    }
}

//    /Users/legenda52/Developer/c++/test_1000.txt
//    abcde - 50 500 970 
//    abcdefghijklmnopqrst - 500
//    /Users/legenda52/Developer/c++/test_100000.txt
//    abcde - 5000 50000 97000
//    abcdefghijklmnopqrst - 50000