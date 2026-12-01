#pragma once
#include <GLSDL/GLSDL.h>
#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/ElementDocument.h>
#include <nch/math-utils/vec2.h>
#include <nch/sdl-utils/rect.h>
#include <set>
#include "RML_FileInterface.h"
#include "RmlUi_Platform_SDL.h"
#include "RmlUi_Renderer_SDL.h"

namespace nch { class SDL_Webview {
public:
    SDL_Webview(std::string rmlCtxID, nch::Vec2i dimensions = {1, 1});
    SDL_Webview();
    ~SDL_Webview();
    static bool rmlGlobalInit(GLSDL_Renderer* p_sdlRenderer, std::string p_sdlBasePath, std::string p_webAssetsSubpath = "");
    static void rmlGloballyLoadFontAbsolute(std::string fontAbsolutePath, bool fallback = false);
    Rml::ElementDocument* rmlLoadDocumentAbsolute(std::string webdocAbsolutePath);
    static void rmlGloballyLoadFontAsset(std::string fontAssetPath, bool fallback = false);
    Rml::ElementDocument* rmlLoadDocumentAsset(std::string webdocAssetPath);
    static void rmlGlobalShutdown();
    /**
     * @brief Map every path RmlUi opens (a document, what it links, its images) to the file actually
     *        read; see RML_FileInterface. May be set before or after rmlGlobalInit. Parsed stylesheets
     *        and templates stay cached under the path they were asked for, so a resolver whose answers
     *        change wants clearStyleCaches() before the next document load.
     */
    static void setPathResolver(const RML_FileInterface::PathResolver& resolver);
    /**
     * @brief Decide how a document's links are joined to the document's path, before anything is opened
     *        (and so before setPathResolver sees it): where a host gives links a syntax of its own, or refuses
     *        some. See SystemInterface_SDL::PathJoiner. May be set before or after rmlGlobalInit.
     */
    static void setPathJoiner(const SystemInterface_SDL::PathJoiner& joiner);
    //Forget every parsed stylesheet and template, so the next load re-reads (and re-resolves) them.
    static void clearStyleCaches();
    bool initContext(std::string rmlCtxID);
    bool initContext();
    void destroyContext();

    void tick(bool alsoUpdate = true); void update();
    void render();
    void drawCopyAt(nch::Rect src, nch::Rect dst, double alpha = 1.0);
    void drawCopy(nch::Rect dst, double alpha = 1.0);
    void drawCopy();
    void drawScrollbars();
    void events(SDL_Event& evt);

    Rml::Context* getContext() const;
    Rml::ElementDocument* getWorkingDocument() const;
    GLSDL_Texture* getRawWebTexture() const;
    nch::Vec2i getDims() const;
    //The webview's box in DOCUMENT pixels at its screen position - screen dims only when the screen
    //scale is 1. getScreenRect() is the rectangle it actually occupies on screen.
    nch::Rect getScreenBox() const;
    nch::Rect getScreenRect() const;
    double getScreenScale() const;
    /**
     * @brief Convert a screen-space point into this webview's document space, undoing the screen
     *        position and scale. Scrolling is NOT applied - add getScroll() where the caller wants it.
     */
    nch::Vec2i screenToDoc(nch::Vec2i screenPos) const;
    nch::Rect getViewBox() const;
    nch::Vec2i getScroll() const;
    nch::Vec2i getMaxScroll() const;
    bool hasForcedFocus() const;
    bool isMouseDisabled() const;

    static void setLogging(bool shouldLog);
    void reload();
    bool resize(nch::Vec2i newRequestedDims);
    void setScreenPos(nch::Vec2i scrPos);
    void setScreenDims(nch::Vec2i scrDims);
    void setScreenBox(nch::Rect scrBox);
    /**
     * @brief Magnify the webview on screen: one document pixel is drawn as 'scrScale' screen pixels,
     *        and mouse input is divided back down by it. 1 (the default) is pixel-for-pixel.
     */
    void setScreenScale(double scrScale);
    void setScrollDist(int scrollDist);
    void resetScrollbar();
    void setScroll(nch::Vec2i scroll);
    void injectClick(nch::Vec2i pos, int button = 1);
    void injectScrollF(nch::Vec2f delta);
    void injectScroll(nch::Vec2i delta);
    void unfocusAll();
    void setForcedFocus(bool forcedFocus);
    void setMouseDisabled(bool md);
    void setUserCanScroll(bool ucs);
    void setReloadUsingF5(bool reloadUsingF5);
    void useAnimatedScrolling(bool use);
    void processResizes(bool forcedTexRecreation = false);
private:
    void updateResizingBody();
    void truncateViewBox();

    static SDL_RendererInfo sdlRendererInfo;
    static bool rmlInitialized;
    static GLSDL_Renderer* sdlRenderer;
    static std::string sdlBasePath;
    static std::string webAssetsSubpath;
    static bool loggingEnabled;
    static SystemInterface_SDL* sdlSystemInterface;
    static RenderInterface_SDL* sdlRenderInterface;
    static RML_FileInterface fileInterface;
    static SystemInterface_SDL::PathJoiner pathJoiner; //kept here too, since the system interface is built in rmlGlobalInit
    static std::set<SDL_Keycode> specialKeys;
    static nch::Vec2i maxDimSize;
    static int globalContextCount;

    std::string workingDocumentPath = "???null???";
    Rml::ElementDocument* workingDocument = nullptr;    
    std::string rmlCtxID = "???null???";    Rml::Context* rmlContext = nullptr;
    GLSDL_Texture* webTex = nullptr;
    nch::Vec2i dims = {1, 1};
    nch::Vec2i requestedDims = {1, 1};
    nch::Vec2i maxDims = {1, 1};
    uint64_t lastResizeMS = 0;

    nch::Vec2i lastMousePos = {-1, -1};
    nch::Rect screenBox = {-1,-1,-1,-1};
    double screenScale = 1.0;
    nch::Rect viewBox = {0,0,-1,-1};
    nch::Rect animViewBox = {0, 0, -1, -1};
    bool animatedScrolling = false;
    bool mouseDisabled = false;
    bool userCanScroll = true;
    int scrollDist = 26;
    bool forcedFocus = true;
    bool reloadUsingF5 = false;
}; }