
#include "document.hpp"

#include <algorithm>


Document::Document(int id, std::string path, std::string content) 
    : id_{id}, path_{std::move(path)}, content_{std::move(content)} {}

int Document::id() const {return id_;}
const std::string& Document::path() const {return path_;}
const std::string& Document::content() const {return content_;}

