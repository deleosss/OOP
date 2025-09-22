#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <fstream>

using namespace std;

class T9Exception : public runtime_error
{
public:
    explicit T9Exception(const string& message) : runtime_error(message) {}
};

template<class T>
class TrieNode
{
public:
    map<T, TrieNode*> children;
    int frequency;

    TrieNode() : frequency(0) {}
};

template<class T>
class Trie
{
private:
    TrieNode<T>* root;

public:
    Trie() { root = new TrieNode<T>(); }

    void insert(const string& word)
    {
        TrieNode<T>* current = root;
        for (T c : word) {
            if (current->children.find(c) == current->children.end())
            {
                current->children[c] = new TrieNode<T>();
            }
            current = current->children[c];
        }
        current->frequency++; // Increase word frequency
    }

    vector<string> searchWithPrefix(const string& prefix)
    {
        vector<string> results;
        TrieNode<T>* current = root;

        // Найти узел, соответствующий префиксу
        for (T c : prefix)
        {
            if (current->children.find(c) == current->children.end())
            {
                return results; // Префикс не найден
            }
            current = current->children[c];
        }

        // Собрать все слова с данного префикса
        collectWords(current, prefix, results);
        return results;
    }

    void collectWords(TrieNode<T>* node, const string& prefix, vector<string>& results)
    {
        if (node->frequency > 0)
        {
            results.push_back(prefix); // Добавляем слово с частотой > 0
        }
        for (const auto& pair : node->children)
        {
            collectWords(pair.second, prefix + pair.first, results);
        }
    }
};

template<class T>
class T9
{
protected:
    Trie<T> trie; // Используем Trie для хранения слов
    map<int, string> enumMap; // Отображение цифр на буквы
public:
    T9()
    {
        // Инициализация отображения цифр на буквы
        enumMap[2] = "abc";
        enumMap[3] = "def";
        enumMap[4] = "ghi";
        enumMap[5] = "jkl";
        enumMap[6] = "mno";
        enumMap[7] = "pqrs";
        enumMap[8] = "tuv";
        enumMap[9] = "wxyz";
    }

    void loadWords(const vector<string>& words)
    {
        for (const auto& word : words)
        {
            trie.insert(word); // Вставляем слово в Trie
        }
    }

    void loadWordsFromFile(const string& filename)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            throw T9Exception("Could not open file: " + filename);
        }

        string word;
        while (file >> word)
        {
            trie.insert(word); // Вставляем слово в Trie
        }

        file.close();
    }

    vector<string> fetch(const string& input)
    {
        vector<string> matches;

        // Генерируем все возможные комбинации букв для введенных цифр
        generateCombinations(input, "", matches);

        vector<string> results;

        // Ищем слова в Trie по сгенерированным комбинациям
        for (const auto& match : matches)
        {
            vector<string> foundWords = trie.searchWithPrefix(match);
            results.insert(results.end(), foundWords.begin(), foundWords.end());
        }

        // Удаляем дубликаты
        sort(results.begin(), results.end());
        results.erase(unique(results.begin(), results.end()), results.end());

        return results;
    }

    vector<string> predict(const string& input)
    {
        return fetch(input);
    }


    void generateCombinations(const string& input, const string& current, vector<string>& result)
    {
        if (input.empty())
        {
            result.push_back(current);
            return;
        }

        int digit = input[0] - '0'; // Получаем первую цифру
        string letters = enumMap[digit]; // Получаем соответствующие буквы

        for (char letter : letters)
        {
            generateCombinations(input.substr(1), current + letter, result); // Рекурсивно генерируем комбинации
        }
    }
};

class T9English : public T9<char>
{
public:
    T9English() : T9<char>() {}
};

void mainLoop(T9<char>* t9)
{
    while (true)
    {
        cout << "\nEnter digits (e.g., '43556' for 'hello') or type 'exit' to quit:\n";

        string userInput;
        getline(cin, userInput);

        if (userInput == "exit" || userInput == "Exit")
        {
            break;
        }

        if (!all_of(userInput.begin(), userInput.end(), ::isdigit))
        {
            cout << "Invalid input. Please enter digits only.\n";
            continue;
        }

        cout << "Predictions for '" << userInput << "':\n";

        vector<string> predictions = t9->predict(userInput);

        if (predictions.empty())
        {
            cout << "No predictions found.\n";
        }

        else
        {
            for (const auto& prediction : predictions)
            {
                cout << "- " << prediction << "\n";
            }
        }
    }
}

int main()
{
    try
    {
        T9English t9;

        vector<string> initialWords = { "hello", "world", "hi", "how", "are", "you", "happy", "help", "hero" };

        t9.loadWords(initialWords);

        string filename;

        cout << "Enter filename to load additional words or press Enter to skip:\n";
        getline(cin, filename);

        if (!filename.empty())
        {
            t9.loadWordsFromFile(filename);
            cout << "Additional words loaded from file: " << filename << "\n";
        }
        mainLoop(&t9);
    }
    catch (const T9Exception& e)
    {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
