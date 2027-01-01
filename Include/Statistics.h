#pragma once
#include <iosfwd>
#include <string>
#include "Library.h"

namespace Stats {
void monthly(const Library& lib, std::ostream& os);              
void byGenre(const Library& lib, std::ostream& os);             
void byReader(const Library& lib, std::ostream& os);             
void topBooks(const Library& lib, std::ostream& os, size_t n = 10);
void topReaders(const Library& lib, std::ostream& os, size_t n = 10);
void fines(const Library& lib, std::ostream& os);              
void printAll(const Library& lib, std::ostream& os);
bool exportReport(const Library& lib, const std::string& path);   
} 
