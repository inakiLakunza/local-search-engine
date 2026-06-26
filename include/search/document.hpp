
#pragma once

#include <string>

class Document {
public:
    Document(int id, std::string path, std::string content);

    int id() const;
    const std::string& path() const;
    const std::string& content() const;

private:
    int id_;
    std::string path_;
    std::string content_;
};