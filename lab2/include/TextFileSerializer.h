#ifndef TEXT_FILE_SERIALIZER_H
#define TEXT_FILE_SERIALIZER_H

#include "AudioCollection.h"

#include <string>

class TextFileSerializer {
public:
    std::string serialize(const AudioCollection& collection) const;
};

#endif
