#pragma once

#include "StandardIncludes.h"

class ToolsController : public Singleton<ToolsController>
{
public:
    // Constructors/Destructors
    ToolsController();
    virtual ~ToolsController() {}

    // Typedefs
    typedef void(__stdcall* ShowToolsForm)();
    typedef bool(__stdcall* GetToolsFightersData)();
    typedef bool(__stdcall* GetToolsWindowData)();

    // Accessors
    void ShowForm() const { return m_showForm(); }
    bool GetFightersData() const { return m_getFightersData(); }
    bool GetWindowData() const { return m_getWindowData(); }

    // Methods
    void LoadToolsLibrary();

private:
    // Members
    HMODULE m_module;
    ShowToolsForm m_showForm;
    GetToolsFightersData m_getFightersData;
    GetToolsWindowData m_getWindowData;
};