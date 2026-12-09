#include <iostream>
#include <string>
#include <Windows.h>
#include <io.h>
#include <fcntl.h>

wchar_t Malenkaya(wchar_t bukva)
{
    if (bukva >= L'А' && bukva <= L'Я')
    {
        return bukva + 32;
    }

    if (bukva == L'Ё')
    {
        return L'ё';
    }

    if (bukva >= L'A' && bukva <= L'Z')
    {
        return bukva + 32;
    }

    return bukva;
}

wchar_t Bolshaya(wchar_t bukva)
{
    if (bukva >= L'а' && bukva <= L'я')
    {
        return bukva - 32;
    }

    if (bukva == L'ё')
    {
        return L'Ё';
    }

    if (bukva >= L'a' && bukva <= L'z')
    {
        return bukva - 32;
    }

    return bukva;
}

bool SimvolSlova(wchar_t bukva)
{
    if ((bukva >= L'А' && bukva <= L'Я') ||
        (bukva >= L'а' && bukva <= L'я') ||
        (bukva >= L'A' && bukva <= L'Z') ||
        (bukva >= L'a' && bukva <= L'z') ||
        (bukva >= L'0' && bukva <= L'9') ||
        bukva == L'Ё' || bukva == L'ё')
    {
        return true;
    }

    return false;
}

bool NaitiSlovo(std::wstring tekst, std::wstring slovo)
{
    if (slovo.empty())
    {
        return false;
    }

    size_t index = tekst.find(slovo);

    while (index != std::wstring::npos)
    {
        bool sleva = index == 0 ||
            !SimvolSlova(tekst[index - 1]);

        bool sprava = index + slovo.length() == tekst.length() ||
            !SimvolSlova(tekst[index + slovo.length()]);

        if (sleva && sprava)
        {
            return true;
        }

        index = tekst.find(slovo, index + 1);
    }

    return false;
}

bool NaitiBezRegistra(std::wstring tekst, std::wstring slovo)
{
    for (size_t i = 0; i < tekst.length(); i++)
    {
        tekst[i] = Malenkaya(tekst[i]);
    }

    for (size_t i = 0; i < slovo.length(); i++)
    {
        slovo[i] = Malenkaya(slovo[i]);
    }

    return NaitiSlovo(tekst, slovo);
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);

    std::wstring tekst;
    std::wstring original;
    std::wstring slovo;

    std::wcout << L"Введите предложение: ";
    std::getline(std::wcin, tekst);

    while (!tekst.empty() &&
        (tekst.back() == L' ' || tekst.back() == L'\t'))
    {
        tekst.pop_back();
    }

    // Проверка на пустую строку
    if (tekst.empty())
    {
        std::wcout << L"Строка пустая!\n";
        return 0;
    }

    original = tekst;

    bool novoeSlovo = true;

    // Первая буква каждого слова заглавная, остальные строчные
    for (size_t i = 0; i < tekst.length(); i++)
    {
        if (SimvolSlova(tekst[i]))
        {
            if (novoeSlovo)
            {
                tekst[i] = Bolshaya(tekst[i]);
            }
            else
            {
                tekst[i] = Malenkaya(tekst[i]);
            }

            novoeSlovo = false;
        }
        else
        {
            novoeSlovo = true;
        }
    }

    // Добавление точки в конец предложения
    if (tekst.back() != L'.')
    {
        tekst += L'.';
    }

    std::wcout << L"\nРезультат: " << tekst << L"\n";

    std::wcout << L"\nВведите слово для поиска: ";
    std::getline(std::wcin, slovo);

    // Поиск слова с учетом регистра
    if (NaitiSlovo(original, slovo))
    {
        std::wcout << L"Слово найдено с учетом регистра!\n";
    }
    else
    {
        std::wcout << L"Слово не найдено с учетом регистра.\n";
    }

    // Поиск слова без учета регистра
    if (NaitiBezRegistra(original, slovo))
    {
        std::wcout << L"Слово найдено без учета регистра!\n";
    }
    else
    {
        std::wcout << L"Слово не найдено без учета регистра.\n";
    }

    return 0;
}
