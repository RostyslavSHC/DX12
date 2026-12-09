#pragma once

#include "StandardIncludes.h"

class Renderer;
class ToolsController;
class ShaderColor;
class ShaderPhong;
class IRenderable;
class ShaderSobel;

class GameController : public Singleton<GameController>
{
public:
    // Constructors/Destructors
    GameController();
    virtual ~GameController();

    // Methods
    void Initialize(HINSTANCE _hInstance, int _nShowCmd);
    void Run();

private:
    // Methods
    // void SceneInitialize(vector<IRenderable*>& _units, ShaderColor* _shaderColor, ShaderPhong* _shaderPhong);
    void SceneInitialize(vector<IRenderable*>& _units, ShaderColor* _shaderColor, ShaderPhong* _shaderPhong, ShaderSobel* _shaderSobel);
	float RndF(float _min, float _max);
    double GetTime();

	// Members
    WindowController* m_windowC;
    Renderer* m_renderer;
    // Camera* m_camera;
    ToolsController* m_toolsC;
};