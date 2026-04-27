#include <iostream>
#include <string>

using namespace std;

int find_substring_light_rabin_karp(const string& source, const string& substring)
{
    int source_length = source.length();
    int substring_length = substring.length();

    if (substring_length > source_length)
    {
        return -1; // Подстрока длиннее строки, не может быть найдена
    }

    unsigned long long substring_hash = 0;
    unsigned long long current_hash = 0;
    unsigned long long p = 31; // Простое число для хеширования
    unsigned long long p_pow = 1;

    // Вычисляем хэш подстроки и хэш для первого окна в строке
    for (int i = 0; i < substring_length; ++i)
    {
        substring_hash += (substring[i] - 'a' + 1) * p_pow;
        current_hash += (source[i] - 'a' + 1) * p_pow;
        if (i < substring_length - 1)
        {
            p_pow *= p; // Увеличиваем степень p
        }
    }

    // Сравниваем хэши и ищем совпадение
    for (int i = 0; i <= source_length - substring_length; ++i)
    {
        if (current_hash == substring_hash)
        {
            // Проверяем совпадение символов
            if (source.substr(i, substring_length) == substring)
            {
                return i; // Найдено совпадение
            }
        }
        // Вычисляем хэш для следующего окна
        if (i < source_length - substring_length)
        {
            current_hash -= (source[i] - 'a' + 1);
            current_hash /= p;
            current_hash += (source[i + substring_length] - 'a' + 1) * p_pow;
        }
    }

    return -1; // Подстрока не найдена
}

int main()
{
    string source;
    cout << "Введите строку, в которой будет осуществляться поиск: ";
    cin >> source;

    while (true)
    {
        string substring;
        cout << "Введите подстроку, которую нужно найти: ";
        cin >> substring;

        if (substring == "exit")
        {
            int exit_index = find_substring_light_rabin_karp(source, substring);
            if (exit_index != -1)
            {
                cout << "Подстрока exit найдена по индексу " << exit_index << endl;
            }
            else
            {
                cout << "Подстрока exit не найдена" << endl;
            }
            break;
        }

        int index = find_substring_light_rabin_karp(source, substring);
        if (index != -1)
        {
            cout << "Подстрока " << substring << " найдена по индексу " << index << endl;
        }
        else
        {
            cout << "Подстрока " << substring << " не найдена" << endl;
        }
    }

    return 0;
}