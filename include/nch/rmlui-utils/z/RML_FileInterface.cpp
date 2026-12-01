#include "RML_FileInterface.h"
#include <cstdio>
using namespace nch;

void RML_FileInterface::setPathResolver(const PathResolver& resolver) {
    RML_FileInterface::resolver = resolver;
}

Rml::FileHandle RML_FileInterface::Open(const Rml::String& path) {
    std::string resolved = resolver ? resolver(path) : path;
    return (Rml::FileHandle)fopen(resolved.c_str(), "rb");
}
void RML_FileInterface::Close(Rml::FileHandle file) {
    fclose((FILE*)file);
}
size_t RML_FileInterface::Read(void* buffer, size_t size, Rml::FileHandle file) {
    return fread(buffer, 1, size, (FILE*)file);
}
bool RML_FileInterface::Seek(Rml::FileHandle file, long offset, int origin) {
    return fseek((FILE*)file, offset, origin)==0;
}
size_t RML_FileInterface::Tell(Rml::FileHandle file) {
    return (size_t)ftell((FILE*)file);
}
