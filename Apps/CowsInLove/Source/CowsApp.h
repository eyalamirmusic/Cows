#pragma once

#include "Cow/CowSkin.h"
#include "Settings.h"
#include "Scene/CowsView.h"
#include "UI/Editor.h"
#include "UI/Menu.h"
#include "UI/Overlay.h"
#include "UI/TouchControls.h"

namespace Cows
{
struct CowsApp final
{
    CowsApp();

    void dressCow(const CowSkin& next);
    void showSkinInDressEditor();
    void showMainMenu();
    void showAbout();
    void showSettings();
    void chooseFrameRate(FrameRate rate);
    void writeSettingsFile() const;

    FilePath settingsFilePath = settingsFile();
    Settings savedSettings = loadSettings(settingsFilePath);
    RootView root;
    CowsView scene;
    Footer footer;
    // iOS, Android, and a phone's or a tablet's browser; asked once, at launch.
    bool showsTouchControls = Graphics::primaryPointerIsTouch();
    TouchControls touchControls;
    Menu menu;
    Editor dressEditor;
    Editor settingsPanel;
    bool showingAbout = false;
    Graphics::Window window;
    Graphics::GameInput gameInput {window};
};
} // namespace Cows
