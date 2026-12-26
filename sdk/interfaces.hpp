#pragma once
#include "core/types.hpp"
#include <string>
#include <unordered_map>

namespace sdk {

// Interface strings observed in neverlose.cs2.dll (see resources/interfaces.json).
inline constexpr const char* kInterfaceNames[] = {
    "Source2ClientPrediction001",
    "Source2EngineToClient001",
    "VEngineCvar007",
    "VMaterialSystem2_001",
    "EngineServiceMgr001",
    "MeshSystem001",
    "PanoramaUIEngine001",
    "ParticleSystemMgr003",
    "ResourceSystem013",
    "SceneSystem_002",
    "SchemaSystem_001",
    "SoundOpSystem001",
    "WorldRendererMgr001",
    "Localize_001",
    "NetworkMessagesVersion001",
    "Source2Client001",
    "Source2Server001",
    "Source2EngineToServer001",
    "VEngineClient013",
    "VEngineServer022",
    "VModelInfoClient004",
    "VModelRender004",
    "VMaterialSystem080",
    "VPanelWrapper2",
    "VPhysics2_Interface_001",
    "VScriptManager009",
    "VSteamGameCoordinator001",
    "VGameEventManager001",
    "VGameResourceService001",
    "VGameUIService001",
    "VInputService001",
    "VInputSystem002",
    "VRenderDevice001",
    "VResourceSystem013",
    "VSchemaSystem001",
    "VWorldRenderer001",
    "VFileSystem017",
    "VSoundSystem001",
    "VLocalize001",
    "VEngineSound001",
    "VEngineTrace001",
    "VEngineEffects001",
    "VEngineGameUI001",
    "VEngineModel001",
    "VEngineRenderView001",
    "VEngineShadowMgr001",
    "VEngineViewPort001",
    "VEngineStaticProp001",
    "VEngineLight001",
    "VEngineDecal001",
    "VEngineCvar007",
    "VEngineConsole001",
    "VEngineBugReporter001",
};

class Interfaces {
public:
    static Interfaces& Instance();
    bool Resolve();
    void* Get(const char* name);
    template <typename T> T* GetAs(const char* name) { return reinterpret_cast<T*>(Get(name)); }
private:
    std::unordered_map<std::string, void*> cache_;
};

} // namespace sdk
