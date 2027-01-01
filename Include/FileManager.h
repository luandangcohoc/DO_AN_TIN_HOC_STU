#pragma once

#include <string>
#include <vector>
#include "Models.h"

class FileManager {
public:
    explicit FileManager(const std::string& dataDir);

   
    void saveBooks(const std::vector<Book>& v) const;
    void saveReaders(const std::vector<Reader>& v) const;
    void saveLoans(const std::vector<Loan>& v) const;
    void saveHistory(const std::vector<Transaction>& v) const;
    std::vector<Book> loadBooks() const;
    std::vector<Reader> loadReaders() const;
    std::vector<Loan> loadLoans() const;
    std::vector<Transaction> loadHistory() const;

 
    void appendLog(const std::string& message) const;
    static void exportBooksText(const std::string& path, const std::vector<Book>& v);  
    static std::vector<Book> importBooksText(const std::string& path, int& badLines);
    static void exportBooksCsv(const std::string& path, const std::vector<Book>& v);

 
    std::string backup() const;

    const std::string& dir() const { return dir_; }

private:
    std::string dir_;
    std::string path(const std::string& file) const;
};
