#include "NKWindow/NKMain.h"
#include "NKXR/NKXR.h"
#include "NKLogger/NkLog.h"

using namespace nkentseu;
namespace xr = nkentseu::xr;

int nkmain(const NkEntryState&) {
    xr::NkXrSessionDesc desc;
    desc.ipdMeters = 0.064f;
    desc.simulator.poseFixed = true;
    desc.simulator.position = {2.5f, 1.7f, -0.5f};
    auto* session = xr::NkXrSession::Create(desc);
    if (!session) return 1;
    xr::NkXrFrameState frame{};
    xr::NkXrView vues[xr::NK_XR_EYE_COUNT]{};
    bool valide = false;
    if (session->Begin() && session->WaitFrame(frame) && session->BeginFrame()) {
        const xr::NkXrSpace scene(xr::NkXrSpaceType::NK_XR_SPACE_STAGE);
        const bool pose = session->LocateViews(scene, frame.predictedDisplayTime, vues);
        xr::NkXrFrameEndInfo fin{};
        fin.displayTime = frame.predictedDisplayTime;
        const bool cycle = session->EndFrame(fin);
        const auto delta = vues[1].position - vues[0].position;
        const float ecartCarre = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        valide = pose && cycle && ecartCarre > 0.0039f && ecartCarre < 0.0043f;
        logger.Infof("[VR14] poses=%d fin=%d ecart_carre=%g (diagnostic sans images GPU)\n",
                     int(pose), int(cycle), double(ecartCarre));
    }
    xr::NkXrSession::Destroy(session);
    return valide ? 0 : 2;
}
