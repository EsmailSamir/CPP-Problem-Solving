#pragma once
#include <string>
#include <cctype>
class clsString
{
private:
    std::string _Value;

public:
    clsString(const std::string &text) : _Value(text) {}
    clsString() : _Value("") {}
    void SetText(const std::string &text)
    {
        _Value = text;
    }
    std::string GetText() const
    {
        return _Value;
    }
    static std::size_t CountWords(const std::string &text)
    {
        std::size_t countWords = 0;
        bool isWord = false;
        for (std::size_t i = 0; i < text.length(); i++)
        {
            if (!isspace(text[i]))
            {
                if (!isWord)
                {
                    countWords++;
                    isWord = true;
                }
            }
            else if (isspace(text[i]) && isWord)
                isWord = false;
        }
        return countWords;
    }
    std::size_t CountWords() const
    {
        return CountWords(_Value);
    }
    static std::string ConvertFirstLetterToLowerCase(std::string text)
    {
        bool firstLetter = true;
        for (std::size_t i = 0; i < text.length(); i++)
        {
            if (!isspace(text[i]) && firstLetter)
                text[i] = tolower(text[i]);
            firstLetter = isspace(text[i]);
        }
        return text;
    }
    std::string ConvertFirstLetterToLowerCase()
    {
        _Value = ConvertFirstLetterToLowerCase(_Value);
        return _Value;
    }
    static std::string ConvertFirstLetterToUppercase(std::string text)
    {
        bool firstLetter = true;
        for (std::size_t i = 0; i < text.length(); i++)
        {
            if (!isspace(text[i]) && firstLetter)
                text[i] = toupper(text[i]);
            firstLetter = isspace(text[i]);
        }
        return text;
    }
    std::string ConvertFirstLetterToUppercase()
    {
        _Value = ConvertFirstLetterToUppercase(_Value);
        return _Value;
    }
    static std::string ConvertTextToUpperCase(std::string text)
    {
        for (std::size_t i = 0; i < text.length(); i++)
        {
            text[i] = toupper(text[i]);
        }
        return text;
    }
    std::string ConvertTextToUpperCase()
    {
        _Value = ConvertTextToUpperCase(_Value);
        return _Value;
    }
    static std::string ConvertTextToLowerCase(std::string text)
    {
        for (std::size_t i = 0; i < text.length(); i++)
        {
            text[i] = tolower(text[i]);
        }
        return text;
    }
    std::string ConvertTextToLowerCase()
    {
        _Value = ConvertTextToLowerCase(_Value);
        return _Value;
    }
};