#include "SobelProcessor.h"
#include "ShaderSobel.h"
#include "Renderer.h"
#include "Texture.h"

SobelProcessor::SobelProcessor()
{
    m_shader = nullptr;
    m_texRenderTarget = nullptr;
    m_rtvHeap = nullptr;
    m_rtvHandle = { 0 };
}

SobelProcessor::~SobelProcessor()
{
    if (m_shader != nullptr)
    {
        delete m_shader;
        m_shader = nullptr;
    }

    if (m_texRenderTarget != nullptr)
    {
        delete m_texRenderTarget;
        m_texRenderTarget = nullptr;
    }
}

void SobelProcessor::Initialize()
{
    m_shader = new ShaderSobel();
    m_shader->Initialize();
    Mesh::Initialize("..\\Assets\\Models\\FSQuad.obj", m_shader);
    CreateRenderTargetView();
}

void SobelProcessor::CreateRenderTargetView()
{
    auto& r = Renderer::GetInstance();
    auto device = r.GetDevice().Get();

    m_texRenderTarget = new Texture();
    m_texRenderTarget->Initialize("", m_shader);

    D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc = {};
    rtvHeapDesc.NumDescriptors = 1;
    rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    rtvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

    M_ASSERT(SUCCEEDED(device->CreateDescriptorHeap(&rtvHeapDesc, IID_PPV_ARGS(&m_rtvHeap))), "Failed to create RTV descriptor heap.");

    m_rtvHandle = m_rtvHeap->GetCPUDescriptorHandleForHeapStart();

    device->CreateRenderTargetView(m_texRenderTarget->GetTexture().Get(), nullptr, m_rtvHandle);
}



void SobelProcessor::RenderFighters(IRenderable* _renderable, XMMATRIX _viewProj, D3D12_CPU_DESCRIPTOR_HANDLE _rtvHandle, D3D12_CPU_DESCRIPTOR_HANDLE _dsvHandle)
{
    auto& r = Renderer::GetInstance();
    auto c = r.GetCommands()->GetCommandList().Get();

    ID3D12Resource* sceneTexRes = m_texRenderTarget->GetTexture().Get();

    r.GetCommands()->AddBarrier(sceneTexRes, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);

    // Render small fighters
    float clearColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    c->OMSetRenderTargets(1, &m_rtvHandle, FALSE, &_dsvHandle);
    c->ClearRenderTargetView(m_rtvHandle, clearColor, 0, nullptr);

    Shader* s = _renderable->GetShader();
    s->SetPipelineState(_renderable);
    s->BindObjectCB();
    _renderable->Render(_viewProj);
    s->IncrementCurrentObjectIndex();

    // Transition texture to shader resource
    r.GetCommands()->AddBarrier(sceneTexRes, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);

    // Render Sobel result to the normal scene texture
    c->OMSetRenderTargets(1, &_rtvHandle, FALSE, nullptr);

    m_shader->ResetCurrentObjectIndex();
    m_shader->SetPipelineState(this);
    m_shader->BindObjectCB();
    Render(XMMatrixIdentity());

    // Restore the original render target and depth buffer
    c->OMSetRenderTargets(1, &_rtvHandle, FALSE, &_dsvHandle);
}