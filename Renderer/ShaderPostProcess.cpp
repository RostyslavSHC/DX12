#include "ShaderPostProcess.h"
#include "Renderer.h"
#include "PostProcessor.h"

ShaderPostProcess::ShaderPostProcess()
{
    SetShaderFile(L"PostProcess.hlsl");
}

void ShaderPostProcess::CreatePipelineState()
{
    VTX_PosTex* vtx = new VTX_PosTex();
    SetVertexType(vtx);
    SetInputElementDescs(vtx->InputElementDescs);
    SetInputElemDescSize(_countof(vtx->InputElementDescs));
    SetConstantBufferSize(sizeof(CB_PostProcess));
    Shader::CreatePipelineState();
}

void ShaderPostProcess::CreateConstantBuffer(UINT64 _bufferSize)
{
    Shader::CreateConstantBuffer(sizeof(CB_PostProcess));
}

void ShaderPostProcess::SetPipelineState(IRenderable* _renderable, PipelineStateDefs _def)
{
    Shader::SetPipelineState(_renderable, EN_PSD_POST_PROCESS);
}