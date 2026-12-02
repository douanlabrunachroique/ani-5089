// =============================================================================
// fabrique.cpp — Exercice 9 : « Le champ qui decide »
//
// Architecture :
//   - Le choix du backend vit dans UN SEUL champ du descripteur de session :
//     `xrDesc.backend`.
//   - UN SEUL endroit du code lit ce champ : `CreerSessionXR()` ci-dessous.
//   - Si `NK_XR_BACKEND_OPENXR` est demande sans casque ni runtime actif,
//     la fabrique journalise le refus et se replie proprement sur
//     `NK_XR_BACKEND_SIMULATOR`.
//   - La boucle de trame (WaitFrame -> BeginFrame -> LocateViews -> rendu ->
//     EndFrame) ne consulte jamais le backend choisi.
// =============================================================================

#include "NKPlatform/NkPlatformDetect.h"
#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKTime/NkTime.h"
#include "NKLogger/NkLog.h"

#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Core/NkCamera.h"
#include "NKRenderer/Core/NkRenderGraph.h"
#include "NKRenderer/Core/NkTextureLibrary.h"
#include "NKRenderer/Materials/NkMaterialCollection.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRenderer/Tools/Offscreen/NkOffscreenTarget.h"
#include "NKRenderer/Tools/Shadow/NkVirtualShadowMaps.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"
#include "NKRenderer/Tools/Render2D/NkRender2D.h"
#include "NKRenderer/Tools/Overlay/NkOverlayRenderer.h"

#include "NKXR/NKXR.h"

#include <cstdlib>

#ifdef DrawText
#undef DrawText
#endif

using namespace nkentseu;
using namespace nkentseu::renderer;
namespace nkxr = nkentseu::xr;

static void ConfigureAppData(NkAppData &d) {
	d.appName = "FabriqueXR";
}
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigureAppData)

namespace {

	// ── L'UNIQUE ENDROIT QUI LIT `desc.backend` ──────────────────────────────
	// Concentrer la decision ici garantit qu'aucune fuite de branchement
	// backend ne peut atteindre la boucle metier ou le rendu.
	nkxr::NkXrSession *CreerSessionXR(const nkxr::NkXrSessionDesc &desc) {
		switch (desc.backend) {
			case nkxr::NkXrBackendType::NK_XR_BACKEND_OPENXR: {
				logger.Info("[Fabrique] Backend demande : OPENXR (casque).");
				nkxr::NkXrSession *session = nkxr::NkXrSession::Create(desc);
				if (session != nullptr) {
					return session;
				}
				logger.Warn("[Fabrique] Aucun casque ou runtime OpenXR disponible — repli sur le SIMULATEUR.");
				nkxr::NkXrSessionDesc repli = desc;
				repli.backend = nkxr::NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
				return nkxr::NkXrSession::Create(repli);
			}
			case nkxr::NkXrBackendType::NK_XR_BACKEND_SIMULATOR:
			default: {
				logger.Info("[Fabrique] Backend demande : SIMULATEUR.");
				return nkxr::NkXrSession::Create(desc);
			}
		}
	}

	// Scene metier identique sur les deux backends.
	void SubmitScene(NkRender3D *r3d, NkMeshSystem *meshes, float32 animTime) {
		{ // sol
			NkDrawCall3D dc;
			dc.mesh = meshes->GetPlane();
			dc.transform = NkMat4f::Scale({ 12.f, 1.f, 12.f });
			dc.aabb = { { -12.f, 0.f, -12.f }, { 12.f, 0.f, 12.f } };
			dc.castShadow = false;
			dc.tint = { 0.14f, 0.14f, 0.16f };
			dc.metallic = 1.f;
			dc.roughness = 1.f;
			r3d->Submit(dc);
		}
		{ // cube central
			NkDrawCall3D dc;
			dc.mesh = meshes->GetCube();
			dc.transform = NkMat4f::Translate({ 0.f, 1.f, -2.f }) *
						   NkMat4f::RotationY(NkAngle::FromRad(animTime * 0.8f)) *
						   NkMat4f::Scale({ 0.5f, 0.5f, 0.5f });
			dc.aabb = { { -0.8f, 0.2f, -2.8f }, { 0.8f, 1.8f, -1.2f } };
			dc.tint = { 1.f, 0.8f, 0.3f };
			dc.metallic = 1.f;
			dc.roughness = 0.2f;
			r3d->Submit(dc);
		}
		{ // sphere decalee
			NkDrawCall3D dc;
			dc.mesh = meshes->GetSphere();
			dc.transform = NkMat4f::Translate({ 1.2f, 0.35f, -1.2f }) * NkMat4f::Scale({ 0.7f, 0.7f, 0.7f });
			dc.aabb = { { 0.8f, 0.f, -1.6f }, { 1.6f, 0.8f, -0.8f } };
			dc.tint = { 0.9f, 0.9f, 0.95f };
			dc.metallic = 0.f;
			dc.roughness = 1.f;
			r3d->Submit(dc);
		}
		// Quatre piliers de repere
		const NkVec3f pillars[4] = { { -3.f, 0.f, -4.f }, { 3.f, 0.f, -4.f }, { -3.f, 0.f, 2.f }, { 3.f, 0.f, 2.f } };
		const NkVec3f colors[4] = { { 0.8f, 0.3f, 0.3f }, { 0.3f, 0.8f, 0.3f }, { 0.3f, 0.4f, 0.9f }, { 0.9f, 0.8f, 0.2f } };
		for (int i = 0; i < 4; ++i) {
			NkDrawCall3D dc;
			dc.mesh = meshes->GetCube();
			dc.transform = NkMat4f::Translate({ pillars[i].x, 1.25f, pillars[i].z }) *
						   NkMat4f::Scale({ 0.25f, 2.5f, 0.25f });
			dc.aabb = { { pillars[i].x - 0.3f, 0.f, pillars[i].z - 0.3f },
						{ pillars[i].x + 0.3f, 2.6f, pillars[i].z + 0.3f } };
			dc.tint = colors[i];
			dc.metallic = 0.f;
			dc.roughness = 0.7f;
			r3d->Submit(dc);
		}
	}

	NkCamera3D CameraFromXrView(const nkxr::NkXrView &view) {
		NkCamera3DData cd;
		cd.position = view.position;
		cd.target = cd.position + nkxr::NkXrForward(view.orientation);
		cd.up = nkxr::NkXrUp(view.orientation);
		cd.fovY = (view.fov.angleUp - view.fov.angleDown) * 180.f / math::NK_PI_F;
		const float32 tanW = math::NkTan(view.fov.angleRight) - math::NkTan(view.fov.angleLeft);
		const float32 tanH = math::NkTan(view.fov.angleUp) - math::NkTan(view.fov.angleDown);
		cd.aspect = (tanH > 1e-6f) ? (tanW / tanH) : 1.f;
		cd.nearPlane = 0.05f;
		cd.farPlane = 200.f;
		cd.useFovAsym = true;
		cd.fovLeft = view.fov.angleLeft;
		cd.fovRight = view.fov.angleRight;
		cd.fovUp = view.fov.angleUp;
		cd.fovDown = view.fov.angleDown;
		return NkCamera3D(cd);
	}

} // namespace

int nkmain(const NkEntryState &state) {
	(void)state;

	const char *captureEnv = getenv("NK_XR_CAPTURE_PATH");
	const char *capturePath = (captureEnv && *captureEnv) ? captureEnv : "simulateur.png";

	NkWindowConfig winCfg;
	winCfg.title = "FabriqueXR — Meme boucle sur les deux backends";
	winCfg.width = 1280;
	winCfg.height = 720;
	winCfg.centered = true;
	winCfg.resizable = false;

	NkWindow window(winCfg);
	if (!window.IsValid()) {
		return 1;
	}

	// ── 1) Descripteur de session : UN SEUL CHAMP decide du backend ──────────
	nkxr::NkXrSessionDesc xrDesc;
	xrDesc.window = &window;
	xrDesc.backend = nkxr::NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
	xrDesc.renderScale = 0.85f;
	xrDesc.halfRate = false;
	xrDesc.submitDepthLayer = true;
	xrDesc.simulator.poseFixed = true;
	xrDesc.simulator.yawDegrees = 0.f;
	xrDesc.simulator.pitchDegrees = -5.f;
	xrDesc.simulator.position = { 0.f, 1.70f, 0.f };

	nkxr::NkXrSession *xrSession = CreerSessionXR(xrDesc);
	if (xrSession == nullptr) {
		window.Close();
		return 2;
	}

	NkDeviceInitInfo devInfo{};
	devInfo.surface = window.GetSurfaceDesc();
	devInfo.width = (uint32)window.GetSize().width;
	devInfo.height = (uint32)window.GetSize().height;

	NkIDevice *device = NkDeviceFactory::CreateWithFallback(
		devInfo, { NkGraphicsApi::NK_GFX_API_OPENGL, NkGraphicsApi::NK_GFX_API_DX11,
				   NkGraphicsApi::NK_GFX_API_SOFTWARE });
	if (!device || !device->IsValid()) {
		nkxr::NkXrSession::Destroy(xrSession);
		window.Close();
		return 3;
	}
	devInfo.api = device->GetApi();

	const uint32 W = devInfo.width;
	const uint32 H = devInfo.height;
	const uint32 eyeW = W / 2u;
	const uint32 eyeH = H;

	NkRendererConfig cfgMain = NkRendererConfig::For2D(devInfo.api, W, H);
	cfgMain.Enable(NK_SS_OFFSCREEN);
	NkRenderer *rMain = NkRenderer::Create(device, cfgMain);
	if (!rMain) {
		NkDeviceFactory::Destroy(device);
		nkxr::NkXrSession::Destroy(xrSession);
		window.Close();
		return 4;
	}

	NkOffscreenTarget *eyeTargets[nkxr::NK_XR_EYE_COUNT] = { nullptr, nullptr };
	NkRenderer *rEye[nkxr::NK_XR_EYE_COUNT] = { nullptr, nullptr };
	nkxr::NkXrSwapchain *eyeSwapchains[nkxr::NK_XR_EYE_COUNT] = { nullptr, nullptr };
	for (uint32 e = 0u; e < nkxr::NK_XR_EYE_COUNT; ++e) {
		NkOffscreenDesc od;
		od.width = eyeW;
		od.height = eyeH;
		od.hasDepth = true;
		od.hdr = false;
		od.colorFmt = NkGPUFormat::NK_RGBA8_UNORM;
		od.readable = true;
		od.readback = true;
		eyeTargets[e] = rMain->CreateOffscreen(od);

		NkRendererConfig cfgEye = NkRendererConfig::ForGame(devInfo.api, eyeW, eyeH);
		cfgEye.Disable(NK_SS_RENDER2D);
		cfgEye.Disable(NK_SS_TEXT);
		cfgEye.Disable(NK_SS_OVERLAY);
		cfgEye.Enable(NK_SS_OFFSCREEN);
		rEye[e] = NkRenderer::Create(device, cfgEye);
		rEye[e]->SetRenderSizeOverride(eyeW, eyeH);
		rEye[e]->SetFinalColorTarget(rMain->GetTextures()->GetRHIHandle(eyeTargets[e]->GetColorResult()));
		rEye[e]->SetBackgroundColor({ 0.05f, 0.06f, 0.09f, 1.f });
		if (auto *shadow = rEye[e]->GetShadow()) {
			shadow->GetConfig().autoFitDirectional = true;
		}

		nkxr::NkXrSwapchainDesc scDesc;
		scDesc.width = eyeW;
		scDesc.height = eyeH;
		scDesc.imageCount = 1;
		scDesc.eye = nkxr::NkXrEye(e);
		eyeSwapchains[e] = xrSession->CreateSwapchain(scDesc);
		eyeSwapchains[e]->SetImageNative(0, uint64(rMain->GetTextures()->GetRHIHandle(eyeTargets[e]->GetColorResult()).id));
	}

	nkxr::NkXrActionSet actions;
	const nkxr::NkXrActionHandle actAim = actions.CreateAction(
		{ "viser", nkxr::NkXrActionType::NK_XR_ACTION_POSE, nkxr::NkXrActionUsage::NK_XR_USAGE_AIM_POSE });
	xrSession->AttachActionSet(actions);

	bool running = true;
	bool sessionRunning = false;
	uint64 frameIdx = 0u;
	NkEventSystem &events = NkEvents();
	events.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *) { running = false; });
	events.AddEventCallback<NkKeyPressEvent>([&](NkKeyPressEvent *e) {
		if (e->GetKey() == NkKey::NK_ESCAPE) {
			xrSession->RequestExit();
		}
	});

	nkxr::NkXrSpace stageSpace(nkxr::NkXrSpaceType::NK_XR_SPACE_STAGE);

	// ── 2) Boucle metier unique : aucune lecture du champ `backend` ──────────
	while (running && window.IsOpen()) {
		events.PollEvents();
		if (!running) {
			break;
		}

		nkxr::NkXrEvent xev;
		while (xrSession->PollEvent(xev)) {
			if (xev.type != nkxr::NkXrEventType::NK_XR_EVENT_STATE_CHANGED) {
				continue;
			}
			switch (xev.state) {
				case nkxr::NkXrSessionState::NK_XR_STATE_READY:    sessionRunning = xrSession->Begin(); break;
				case nkxr::NkXrSessionState::NK_XR_STATE_STOPPING: xrSession->End(); sessionRunning = false; break;
				case nkxr::NkXrSessionState::NK_XR_STATE_EXITING:  running = false; break;
				default: break;
			}
		}
		if (!running || !sessionRunning) {
			NkChrono::SleepMilliseconds(5);
			continue;
		}

		nkxr::NkXrFrameState frameState;
		if (!xrSession->WaitFrame(frameState)) {
			continue;
		}
		xrSession->BeginFrame();
		++frameIdx;

		xrSession->SyncActions();
		nkxr::NkXrView views[nkxr::NK_XR_EYE_COUNT];
		const bool haveViews = xrSession->LocateViews(stageSpace, frameState.predictedDisplayTime, views);
		nkxr::NkXrPose aimPose;
		const bool haveHand = xrSession->LocateActionPose(actAim, stageSpace, frameState.predictedDisplayTime, aimPose);

		const float32 animTime = float32(frameIdx) / 72.f;

		if (frameState.shouldRender && haveViews && rMain->BeginFrame()) {
			NkICommandBuffer *cmd = rMain->GetCmd();
			for (uint32 e = 0u; e < nkxr::NK_XR_EYE_COUNT; ++e) {
				uint32 imageIndex = 0u;
				eyeSwapchains[e]->AcquireImage(imageIndex);

				NkRenderer *r = rEye[e];
				NkRender3D *r3d = r->GetRender3D();
				r->FlushGraphRebuilds();
				r3d->ResetFrame();
				if (auto *mc = r->GetMaterialCollection()) {
					mc->Upload();
				}

				NkSceneContext sctx;
				sctx.camera = CameraFromXrView(views[e]);
				sctx.time = animTime;
				NkLightDesc sun;
				sun.type = NkLightType::NK_DIRECTIONAL;
				sun.direction = { -0.4f, -1.f, -0.3f };
				sun.color = { 1.f, 0.95f, 0.85f };
				sun.intensity = 3.f;
				sun.castShadow = true;
				sctx.lights.PushBack(sun);

				r3d->BeginScene(sctx);
				SubmitScene(r3d, r->GetMeshSystem(), animTime);
				if (haveHand) {
					NkDrawCall3D dc;
					dc.mesh = r->GetMeshSystem()->GetCube();
					dc.transform = NkMat4f::Translate(aimPose.position) * aimPose.orientation.ToMat4() *
								   NkMat4f::Scale({ 0.05f, 0.05f, 0.16f });
					dc.aabb = { { aimPose.position.x - 0.2f, aimPose.position.y - 0.2f, aimPose.position.z - 0.2f },
								{ aimPose.position.x + 0.2f, aimPose.position.y + 0.2f, aimPose.position.z + 0.2f } };
					dc.tint = { 0.2f, 0.9f, 1.f };
					dc.roughness = 0.4f;
					dc.castShadow = false;
					r3d->Submit(dc);
				}
				if (auto *graph = r->GetRenderGraph()) {
					graph->Execute(cmd);
				}

				eyeSwapchains[e]->ReleaseImage();
			}

			NkOverlayRenderer *overlay = rMain->GetOverlay();
			NkRender2D *r2d = rMain->GetRender2D();
			if (overlay && r2d) {
				overlay->BeginOverlay(cmd, W, H);
				r2d->DrawImage(eyeTargets[0]->GetColorResult(), { 0.f, 0.f, float32(W) * 0.5f, float32(H) });
				r2d->DrawImage(eyeTargets[1]->GetColorResult(), { float32(W) * 0.5f, 0.f, float32(W) * 0.5f, float32(H) });
				r2d->FillRect({ float32(W) * 0.5f - 1.f, 0.f, 2.f, float32(H) }, { 0.f, 0.f, 0.f, 1.f });
				overlay->DrawText({ 12.f, 20.f }, xrSession->GetSystemInfo().systemName);
				overlay->EndOverlay();
			}

			rMain->Present();
			rMain->EndFrame();
		}

		nkxr::NkXrLayerProjection projLayer;
		projLayer.space = nkxr::NkXrSpaceType::NK_XR_SPACE_STAGE;
		for (uint32 e = 0u; e < nkxr::NK_XR_EYE_COUNT; ++e) {
			projLayer.views[e].pose.position = views[e].position;
			projLayer.views[e].pose.orientation = views[e].orientation;
			projLayer.views[e].fov = views[e].fov;
			projLayer.views[e].swapchain = eyeSwapchains[e];
			projLayer.views[e].imageIndex = eyeSwapchains[e]->GetLastReleasedIndex();
		}
		nkxr::NkXrFrameEndInfo endInfo;
		endInfo.displayTime = frameState.predictedDisplayTime;
		endInfo.projection = haveViews ? &projLayer : nullptr;
		xrSession->EndFrame(endInfo);

		if (frameIdx == 10u) {
			device->WaitIdle();
			eyeTargets[0]->Capture(capturePath);
			xrSession->RequestExit();
		}
	}

	device->WaitIdle();
	for (uint32 e = 0u; e < nkxr::NK_XR_EYE_COUNT; ++e) {
		xrSession->DestroySwapchain(eyeSwapchains[e]);
		NkRenderer::Destroy(rEye[e]);
		rMain->DestroyOffscreen(eyeTargets[e]);
	}
	nkxr::NkXrSession::Destroy(xrSession);
	NkRenderer::Destroy(rMain);
	NkDeviceFactory::Destroy(device);
	window.Close();
	return 0;
}
