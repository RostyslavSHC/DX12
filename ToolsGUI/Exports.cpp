#include "ToolsForm.h"

using namespace ToolsGUI;

//Extern means it can be used outside of the file
extern "C" __declspec(dllexport)
void __stdcall ShowToolsForm()
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    ToolsForm^ form = gcnew ToolsForm();
    form->Show();
}

extern "C" __declspec(dllexport)
bool __stdcall GetToolsFightersData()
{
    ToolsForm^ form = (ToolsForm^)Application::OpenForms[0];
    return form->checkBoxFighters->Checked;
}

extern "C" __declspec(dllexport)
bool __stdcall GetToolsWindowData()
{
    ToolsForm^ form = (ToolsForm^)Application::OpenForms[0];
    return form->checkBoxWindow->Checked;
}