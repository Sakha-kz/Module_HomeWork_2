#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

//DRY

class Logger {
public:
    enum class Level { ERROR, WARNING, INFO };

    void Log(Level level, const std::string& message) {
        switch (level) {
            case Level::ERROR:   std::cout << "ERROR: " << message << std::endl; break;
            case Level::WARNING: std::cout << "WARNING: " << message << std::endl; break;
            case Level::INFO:    std::cout << "INFO: " << message << std::endl; break;
        }
    }
};


class Config {
public:
    static inline const std::string connectionString =
        "Server=myServer;Database=myDb;User=myUser;Password=myPass;";
};

class DatabaseService {
public:
    void Connect() {
        std::cout << "Подключение к БД с настройками: "
                  << Config::connectionString << std::endl;
    }
};

class LoggingService {
public:
    void LogToDb(const std::string& message) {
        std::cout << "Запись лога в БД (" << Config::connectionString
                  << "): " << message << std::endl;
    }
};

//KISS

void ProcessNumbers(const std::vector<int>& numbers) {
    for (int n : numbers) {
        if (n > 0) {
            std::cout << n << " ";
        }
    }
    std::cout << std::endl;
}


void PrintPositiveNumbers(std::vector<int> numbers) {
    std::sort(numbers.begin(), numbers.end());
    for (int n : numbers) {
        if (n > 0) {
            std::cout << n << " ";
        }
    }
    std::cout << std::endl;
}


int Divide(int a, int b) {
    if (b == 0) {
        std::cout << "Ошибка: деление на ноль!" << std::endl;
        return 0;
    }
    return a / b;
}

//YAGNI

class User {
private:
    std::string name;
    std::string email;
public:
    User(const std::string& n, const std::string& e) : name(n), email(e) {}
    void Print() const {
        std::cout << "Пользователь: " << name << ", Email: " << email << std::endl;
    }
};


class FileReader {
public:
    std::string ReadFile(const std::string& filePath) {
        std::cout << "Чтение файла: " << filePath << std::endl;
        return "file content";
    }
};


class ReportGenerator {
public:
    void GenerateReport() {
        std::cout << "Генерация отчета (один формат)" << std::endl;
    }
};




int main() {
    std::cout << " DRY" << std::endl;
    Logger logger;
    logger.Log(Logger::Level::ERROR, "Что-то пошло не так!");
    logger.Log(Logger::Level::INFO, "Программа запущена.");

    DatabaseService db;
    db.Connect();
    LoggingService logDb;
    logDb.LogToDb("Ошибка при сохранении данных");

    std::cout << "\n KISS" << std::endl;
    std::vector<int> nums = {3, -1, 5, 0, -7, 2};
    ProcessNumbers(nums);
    PrintPositiveNumbers(nums);
    std::cout << "10 / 2 = " << Divide(10, 2) << std::endl;
    std::cout << "10 / 0 = " << Divide(10, 0) << std::endl;

    std::cout << "\n YAGNI " << std::endl;
    User user("Серик", "serik@mail.com");
    user.Print();

    FileReader reader;
    reader.ReadFile("data.txt");

    ReportGenerator report;
    report.GenerateReport();

    return 0;
}