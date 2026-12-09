#include "ShaderPhong.h"
#include "Renderer.h"

ShaderPhong::ShaderPhong()
{
    SetShaderFile(L"phong.hlsl");
}

void ShaderPhong::CreatePipelineState()
{
    VTX_PosNormTexTanBit* vtx = new VTX_PosNormTexTanBit();
    SetVertexType(vtx);
    SetInputElementDescs(vtx->InputElementDescs);
    SetInputElemDescSize(_countof(vtx->InputElementDescs));
    SetConstantBufferSize(sizeof(CB_Phong));
    Shader::CreatePipelineState();
}

void ShaderPhong::CreateConstantBuffer(UINT64 _bufferSize)
{
    Shader::CreateConstantBuffer(sizeof(CB_Phong));
}






void ShaderPhong::SetPipelineState(IRenderable* _renderable, PipelineStateDefs _def)
{
    // Shader::SetPipelineState(_renderable, EN_PSD_CULL_FRONT);
    Shader::SetPipelineState(_renderable);

    auto r = &Renderer::GetInstance();
    auto c = r->GetCommands()->GetCommandList().Get();
    auto cbData = reinterpret_cast<CB_Phong*>(ConstantBufferAddress());

    // FXMVECTOR lightPos = FXMVECTOR{ 0.0f, 0.5f, -2.5f, 0.0f };
    FXMVECTOR lightPos = FXMVECTOR{ 0.0f, 1.0f, -2.5f, 0.0f };

    XMStoreFloat4(&cbData->material.DiffuseColor, FXMVECTOR{ 1.0f, 1.0f, 1.0f, 1.0f });
    XMStoreFloat(&cbData->material.SpecularStrength, FXMVECTOR{ 4.0f });
    XMStoreFloat4(&cbData->material.SpecularColor, FXMVECTOR{ 1.0f, 1.0f, 1.0f, 1.0f });

    cbData->material.TexIndDiffuse = _renderable->GetTexDiffuse()->GetIndex();

    if (_renderable->GetTexSpecular() == nullptr) cbData->material.TexIndSpecular = -1;
    else cbData->material.TexIndSpecular = _renderable->GetTexSpecular()->GetIndex();
    if (_renderable->GetTexNormal() == nullptr) cbData->material.TexIndNormal = -1;
    else cbData->material.TexIndNormal = _renderable->GetTexNormal()->GetIndex();

    for (UINT count = 0; count < 1; count++)
    {
        FXMVECTOR origin = { -0.8f + (0.5f * count), 0, 0 };

        XMStoreFloat4(&cbData->lights[count].AmbientColor, FXMVECTOR{ 0.2f, 0.2f, 0.2f, 1.0f });
        XMStoreFloat3(&cbData->lights[count].Position, lightPos);
        XMStoreFloat4(&cbData->lights[count].Color, FXMVECTOR{ 1.0f, 1.0f, 1.0f, 1.0f });
        XMStoreFloat3(&cbData->lights[count].ConstLinQuad, FXMVECTOR{ 1.0f, 0.02f, 0.005f });

        // Tried
        // 1. {1.0f, 0.09f, 0.32f} - Current lighting
        // 2. {1.0f, 0.09f, 0.032f} - Brighter cubes farther from the light
        // 3. {1.0f, 0.7f, 1.8f} - Light fades more quickly

        XMStoreFloat3(&cbData->lights[count].SpotDirection, origin - lightPos);
        XMStoreFloat2(&cbData->lights[count].SpotConeFalloff, FXMVECTOR{ XMConvertToRadians(10), 100.0f });

        // Tried:
        // 1. 10 Degrees, 100.0f - Narrow spotlight, teacher's multiple-light setting
        // 2. 20 Degrees, 100.0f - Wider illuminated area
        // 3. 30 Degrees, 100.0f - Even wider spotlight
        // 4. 40 Degrees, 10.0f - Softer falloff inside the cone
    }

    // cbData->LightCount = 1;
    // Red light
    // Red light with localized illumination
    cbData->lights[1] = {};
    XMStoreFloat4(&cbData->lights[1].AmbientColor, FXMVECTOR{ 0.0f, 0.0f, 0.0f, 1.0f });
    XMStoreFloat3(&cbData->lights[1].Position, FXMVECTOR{ 0.0f, 0.55f, -2.15f });
    XMStoreFloat4(&cbData->lights[1].Color, FXMVECTOR{ 0.8f, 0.0f, 0.0f, 1.0f });
    XMStoreFloat3(&cbData->lights[1].ConstLinQuad, FXMVECTOR{ 1.0f, 0.35f, 0.25f });
    cbData->LightCount = 2;


















    cbData->InstancingEnabled = _renderable->IsInstanced();
    // ---------- PROBLEM: Camera class doesn't have a GetPosition() method, and XMStoreFloat4 requires XMVECTOR ----------
    // XMStoreFloat4(&cbData->CameraPosition, Camera::Current()->GetPosition());

    XMStoreFloat4(&cbData->CameraPosition, FXMVECTOR{ 0.0f, 1.0f, -3.0f });

}

