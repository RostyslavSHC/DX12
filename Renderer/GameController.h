#pragma once

#include "StandardIncludes.h"

class Renderer;
class ToolsController;
class ShaderColor;
class ShaderPhong;
class IRenderable;
class Unit;
class ShaderWindow;

struct SmallFighterData
{
    XMFLOAT3 position;
    XMFLOAT3 destination;
    int targetIndex;
};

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
    void SceneInitialize(vector<IRenderable*>& _units, ShaderColor* _shaderColor, ShaderPhong* _shaderPhong);
    float RndF(float _min, float _max);
    double GetTime();
    void UpdateSmallFighters(float _deltaTime);
    void UpdateLargeFighters(float _deltaTime);
    void InitializeFighterPicking();
    void PickLargeFighter(int _mouseX, int _mouseY);
    void InitializeSmallFighters(ShaderPhong* _shaderPhong);
    void InitializeWindow(ShaderWindow* _shaderWindow);

    // Members
    WindowController* m_windowC;
    Renderer* m_renderer;
    // Camera* m_camera;
    ToolsController* m_toolsC;
    Unit* m_smallFighters;

    XMFLOAT3 m_largeFighterPositions[4];
    vector<SmallFighterData> m_smallFighterData;
    vector<InstanceData> m_smallInstances;

    Unit* m_largeFighters;
    vector<InstanceData> m_largeInstances;
    XMFLOAT3 m_largeFighterOriginalPositions[4];
    int m_selectedFighterIndex;

    vector<XMFLOAT3> m_fighterVertices;
    Unit* m_redWindow;
};