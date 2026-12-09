#include "ToolsController.h"

// Default constructor
ToolsController::ToolsController()
{
    m_module = nullptr;
    m_showForm = nullptr;
    m_getFightersData = nullptr;
    m_getWindowData = nullptr;
}

// Load the tools library
void ToolsController::LoadToolsLibrary()
{
    m_module = LoadLibraryW(L"ToolsGUI.dll");
    M_ASSERT(m_module != nullptr, "Failed to load ToolsGUI.dll");

    // Get the address of the ShowToolsForm function
    FARPROC address = GetProcAddress(m_module, "ShowToolsForm");
    m_showForm = reinterpret_cast<ShowToolsForm>(address);
    M_ASSERT(m_showForm != nullptr, "Failed to load ShowToolsForm");

    // Get the address of the GetToolsFightersData function
    address = GetProcAddress(m_module, "GetToolsFightersData");
    m_getFightersData = reinterpret_cast<GetToolsFightersData>(address);
    M_ASSERT(m_getFightersData != nullptr, "Failed to load GetToolsFightersData");

    // Get the address of the GetToolsWindowData function
    address = GetProcAddress(m_module, "GetToolsWindowData");
    m_getWindowData = reinterpret_cast<GetToolsWindowData>(address);
    M_ASSERT(m_getWindowData != nullptr, "Failed to load GetToolsWindowData");
}