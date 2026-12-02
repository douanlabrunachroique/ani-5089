// =============================================================================
// test.cpp — Exercice 10 : « Le test numerique qui prouve »
//
// Test sans fenetre (desc.window = nullptr) sur une pose scriptee
// (desc.simulator.poseFixed = true), qui avance de 10 trames et releve
// quatre valeurs entieres par trame :
//   - instant : instant predit d'affichage relatif au depart (microsecondes)
//   - image   : index d'image acquis dans la swapchain en anneau (2 images)
//   - x, y    : composantes x et y de la pose de l'oeil gauche en millimetres
// =============================================================================

#include "NKXR/NKXR.h"
#include "NKTime/NkChrono.h"

#include <cstdio>

namespace nkxr = nkentseu::xr;

int main() {
	nkxr::NkXrSessionDesc desc;
	desc.window = nullptr; // Mode sans tete / sans fenetre
	desc.backend = nkxr::NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
	desc.ipdMeters = 0.063f;
	desc.simulator.poseFixed = true; // Pose scriptee deterministe
	desc.simulator.yawDegrees = 0.f;
	desc.simulator.pitchDegrees = 0.f;
	desc.simulator.position = { 0.f, 1.70f, 0.f };
	desc.simulator.eyeHeightMeters = 1.70f;
	desc.simulator.displayHz = 72.f;

	// Permet de lancer la meme base de test sur une seconde configuration
	// via les variables d'environnement (ex: NK_XR_BACKEND=openxr).
	nkxr::NkXrApplyEnvOverrides(desc);

	nkxr::NkXrSession *session = nkxr::NkXrSession::Create(desc);
	if (session == nullptr && desc.backend == nkxr::NkXrBackendType::NK_XR_BACKEND_OPENXR) {
		nkxr::NkXrSessionDesc repli = desc;
		repli.backend = nkxr::NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
		session = nkxr::NkXrSession::Create(repli);
	}
	if (session == nullptr) {
		return 1;
	}

	nkxr::NkXrEvent ev;
	while (session->PollEvent(ev)) {
		if (ev.type == nkxr::NkXrEventType::NK_XR_EVENT_STATE_CHANGED &&
			ev.state == nkxr::NkXrSessionState::NK_XR_STATE_READY) {
			session->Begin();
		}
	}
	while (session->PollEvent(ev)) {
	}

	nkxr::NkXrSwapchainDesc scDesc;
	scDesc.width = 640u;
	scDesc.height = 720u;
	scDesc.imageCount = 2u;
	scDesc.eye = nkxr::NkXrEye::NK_XR_EYE_LEFT;
	scDesc.name = "OeilGaucheTest";
	nkxr::NkXrSwapchain *swapchain = session->CreateSwapchain(scDesc);
	if (swapchain == nullptr) {
		nkxr::NkXrSession::Destroy(session);
		return 2;
	}

	nkxr::NkXrSwapchainDesc scRightDesc = scDesc;
	scRightDesc.eye = nkxr::NkXrEye::NK_XR_EYE_RIGHT;
	scRightDesc.name = "OeilDroitTest";
	nkxr::NkXrSwapchain *swapchainRight = session->CreateSwapchain(scRightDesc);
	if (swapchainRight == nullptr) {
		session->DestroySwapchain(swapchain);
		nkxr::NkXrSession::Destroy(session);
		return 2;
	}

	const nkxr::NkXrSpace stage(nkxr::NkXrSpaceType::NK_XR_SPACE_STAGE);
	const nkxr::NkXrTime t0 = nkxr::NkXrSession::Now();

	for (int trame = 1; trame <= 10; ++trame) {
		nkxr::NkXrFrameState frame{};
		if (!session->WaitFrame(frame)) {
			return 3;
		}
		if (!session->BeginFrame()) {
			return 4;
		}

		nkxr::NkXrView views[nkxr::NK_XR_EYE_COUNT]{};
		if (!session->LocateViews(stage, frame.predictedDisplayTime, views)) {
			return 5;
		}

		nkentseu::uint32 imageIndex = 0u;
		nkentseu::uint32 rightIndex = 0u;
		if (!swapchain->AcquireImage(imageIndex) || !swapchainRight->AcquireImage(rightIndex)) {
			return 6;
		}

		const long long instantUs = static_cast<long long>((frame.predictedDisplayTime - t0) / 1000LL);
		const int image = static_cast<int>(imageIndex);
		const int xMm = static_cast<int>(views[0].position.x * 1000.f);
		const int yMm = static_cast<int>(views[0].position.y * 1000.f);

		swapchain->ReleaseImage();
		swapchainRight->ReleaseImage();

		nkxr::NkXrLayerProjection layer{};
		layer.space = nkxr::NkXrSpaceType::NK_XR_SPACE_STAGE;
		for (nkentseu::uint32 e = 0u; e < nkxr::NK_XR_EYE_COUNT; ++e) {
			layer.views[e].pose.position = views[e].position;
			layer.views[e].pose.orientation = views[e].orientation;
			layer.views[e].fov = views[e].fov;
			layer.views[e].swapchain = (e == 0u) ? swapchain : swapchainRight;
			layer.views[e].imageIndex = (e == 0u) ? swapchain->GetLastReleasedIndex()
												  : swapchainRight->GetLastReleasedIndex();
		}

		nkxr::NkXrFrameEndInfo endInfo{};
		endInfo.displayTime = frame.predictedDisplayTime;
		endInfo.projection = &layer;
		if (!session->EndFrame(endInfo)) {
			return 7;
		}

		std::printf("trame : %d, instant : %lld, image : %d, x : %d, y : %d\n",
					trame, instantUs, image, xMm, yMm);

		if (frame.predictedDisplayPeriod > 0) {
			nkentseu::NkChrono::SleepNanoseconds(frame.predictedDisplayPeriod);
		}
	}

	session->DestroySwapchain(swapchainRight);
	session->DestroySwapchain(swapchain);
	session->RequestExit();
	session->End();
	nkxr::NkXrSession::Destroy(session);
	return 0;
}
