#pragma once
#include <functional>
#include <string>
#include <RmlUi/Core/FileInterface.h>

/**
 * @brief RmlUi's file access (documents, the stylesheets and templates they link, images), with every
 * path passed through an optional resolver first. The resolver maps the path RmlUi asked for to the
 * file actually opened — which is how a host with layered asset roots lets a document's relative
 * <link href> find a file that lives in another root. With no resolver, or a resolver that returns its
 * input, it behaves exactly as RmlUi's default stdio interface.
 *
 * SDL_Webview installs the one instance before Rml::Initialise; set the resolver through
 * SDL_Webview::setPathResolver.
 */
namespace nch { class RML_FileInterface : public Rml::FileInterface {
public:
    using PathResolver = std::function<std::string(const std::string&)>;

    void setPathResolver(const PathResolver& resolver);

    Rml::FileHandle Open(const Rml::String& path) override;
    void Close(Rml::FileHandle file) override;
    size_t Read(void* buffer, size_t size, Rml::FileHandle file) override;
    bool Seek(Rml::FileHandle file, long offset, int origin) override;
    size_t Tell(Rml::FileHandle file) override;
private:
    PathResolver resolver;
}; }
