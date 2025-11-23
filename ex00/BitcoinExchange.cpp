#include "BitcoinExchange.hpp"
#include <cstdlib>

BitcoinExchange::BitcoinExchange() : data()
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : data(other.data)
{
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this != &other)
    {
        this->data = other.data;
    }
    return *this;
}

BitcoinExchange::~BitcoinExchange()
{
}

bool BitcoinExchange::isValidDate(const std::string &date) const
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    int year = std::atoi(date.substr(0, 4).c_str());
    int month = std::atoi(date.substr(5, 2).c_str());
    int day = std::atoi(date.substr(8, 2).c_str());

    if (year < 1000 || year > 9999)
        return false;
    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > 31)
        return false;

    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30)
        return false;

    if (month == 2)
    {
        bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (day > (isLeapYear ? 29 : 28))
            return false;
    }

    return true;
}

bool BitcoinExchange::parseDouble(const std::string &str, double &value) const
{
    std::istringstream iss(str);
    iss >> value;
    if (!iss)
        return false;

    char c;
    if (iss >> c)
        return false;

    return true;
}

bool BitcoinExchange::isValidValue(const std::string &valueStr, double &value) const
{
    if (!parseDouble(valueStr, value))
        return false;
    if (value < 0 || value > 1000)
        return false;
    return true;
}

bool BitcoinExchange::isValidDataValue(const std::string &valueStr, double &value) const
{
    if (!parseDouble(valueStr, value))
        return false;
    if (value < 0)
        return false;
    return true;
}

bool BitcoinExchange::isValidDataLine(const std::string &line) const
{
    size_t commaPos = line.find(',');
    if (commaPos == std::string::npos || line.find(',', commaPos + 1) != std::string::npos)
        return false;

    std::string date = line.substr(0, commaPos);
    std::string valueStr = line.substr(commaPos + 1);

    double value;
    if (!isValidDate(date))
        return false;
    if (!isValidDataValue(valueStr, value))
        return false;

    return true;
}

bool BitcoinExchange::isValidInputLine(const std::string &line) const
{
    size_t pipePos = line.find('|');
    if (pipePos == std::string::npos || line.find('|', pipePos + 1) != std::string::npos)
        return false;

    std::string date = line.substr(0, pipePos);
    std::string valueStr = line.substr(pipePos + 1);

    size_t start = date.find_first_not_of(" \t");
    size_t end = date.find_last_not_of(" \t");
    if (start == std::string::npos || end == std::string::npos)
        return false;
    date = date.substr(start, end - start + 1);

    start = valueStr.find_first_not_of(" \t");
    end = valueStr.find_last_not_of(" \t");
    if (start == std::string::npos || end == std::string::npos)
        return false;
    valueStr = valueStr.substr(start, end - start + 1);

    if (!isValidDate(date))
        return false;

    return true;
}

double BitcoinExchange::getExchangeRate(const std::string &date) const
{
    std::map<std::string, double>::const_iterator it = data.lower_bound(date);

    if (it != data.end() && it->first == date)
        return it->second;

    if (it == data.begin())
        return -1.0;

    --it;
    return it->second;
}

void BitcoinExchange::loadData(const std::string &filename)
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw FileError();

    std::string line;
    if (!std::getline(file, line))
        throw DataError();

    if (line != "date,exchange_rate")
        throw DataError();

    while (std::getline(file, line))
    {
        if (!isValidDataLine(line))
            throw DataError();

        size_t commaPos = line.find(',');
        std::string date = line.substr(0, commaPos);
        std::string valueStr = line.substr(commaPos + 1);

        double value;
        if (!parseDouble(valueStr, value))
            throw DataError();

        data[date] = value;
    }

    file.close();

    if (data.empty())
        throw DataError();
}

void BitcoinExchange:: processInputFile(const std::string &filename)
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw FileError();

    std::string line;
    if (!std::getline(file, line))
        throw InputError();

    if (line != "date | value")
        throw InputError();

    while (std::getline(file, line))
    {
        if (!isValidInputLine(line))
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        size_t pipePos = line.find('|');
        std::string date = line.substr(0, pipePos);
        std::string valueStr = line.substr(pipePos + 1);

        size_t start = date.find_first_not_of(" \t");
        size_t end = date.find_last_not_of(" \t");
        date = date.substr(start, end - start + 1);

        start = valueStr.find_first_not_of(" \t");
        end = valueStr.find_last_not_of(" \t");
        valueStr = valueStr.substr(start, end - start + 1);

        double value;
        if (!parseDouble(valueStr, value))
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        if (value < 0)
        {
            std::cerr << "Error: not a positive number." << std::endl;
            continue;
        }
        if (value > 1000)
        {
            std::cerr << "Error: too large a number." << std::endl;
            continue;
        }

        double exchangeRate = getExchangeRate(date);
        if (exchangeRate == -1.0)
        {
            std::cerr << "Error: no exchange rate available for date => " << date << std::endl;
            continue;
        }

        std::cout << date << " => " << value << " = " << (value * exchangeRate) << std::endl;
    }

    file.close();
}
