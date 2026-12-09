#include "ShaderWindow.h"

ShaderWindow::ShaderWindow()
{
    SetShaderFile(L"Window.hlsl");
}

void ShaderWindow::CreatePipelineState()
{
    VTX_PosTex* vtx = new VTX_PosTex();

    SetVertexType(vtx);
    SetInputElementDescs(vtx->InputElementDescs);
    SetInputElemDescSize(_countof(vtx->InputElementDescs));
    SetConstantBufferSize(sizeof(ConstantBuffer));

    Shader::CreatePipelineState();
}