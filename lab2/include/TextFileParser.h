#ifndef TEXT_FILE_PARSER_H
#define TEXT_FILE_PARSER_H

#include "AudioCollection.h"

#include <string>

class TextFileParser {
public:
    AudioCollection parse(const std::string& content) const;
};

#endif
