// Grand Theft Auto IV's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside the C
// runtime functions and the D3D GPU wait step that any360_bind_xdk_crt finds on
// its own (CMakeLists.txt; they are not bound again here). Each binding keeps the function's own code as its fallback;
// --any360_xdk_natives=false runs the functions' own code alone.
//
// d3d_layout.h, the device layout of this title's runtime, is made by the build from Any360's
// titles/gta4/d3d_layout.json.
#include "any360/host/d3d_cases.h"
#include "any360/host/d3d_draw.h"
#include "any360/host/d3d_selftest.h"
#include "any360/host/xdk_cases.h"
#include "any360/host/xdk_natives.h"
#include "d3d_layout.h"

// The D3D device layout of this title's runtime, set before the title's first D3D call.
[[maybe_unused]] static const bool kD3dLayoutSet =
    (::any360::host::rexglue::xdk::SetD3dLayout(gta4_d3d::kLayout), true);
// The window scissor's packets function the viewport and scissor natives call: the title's own.
extern "C" void sub_829C7AD8(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kScissorPacketsSet =
    (::any360::host::rexglue::xdk::d3d_state::g_scissor_packets = &sub_829C7AD8, true);

// The C runtime functions tools/xdk_crt.py does not find by signature here.
ANY360_XDK_BIND(829915A0, CrtStrrchr)
ANY360_XDK_BIND(8298FEF0, CrtStrncpy)
inline constexpr ::any360::xdk::CrtTrigBuild kTrig{0x82A968F0, 0x820AE500, 0x82A96FE8};
ANY360_XDK_BIND_WITH(8298F098, CrtSin, kTrig)
ANY360_XDK_BIND_WITH(8298F168, CrtCos, kTrig)
ANY360_XDK_BIND_WITH(829914D0, CrtAsin, ::any360::xdk::CrtAsinBuild{0x82A96AB0})
ANY360_XDK_BIND_WITH(8298FD78, CrtAtan2, ::any360::xdk::CrtAtan2Build{0x82A969E8})
ANY360_XDK_BIND(82991E00, CrtStrncat)
ANY360_XDK_BIND(82992D08, CrtToupper)
ANY360_XDK_BIND(82993FD8, CrtTolower)
ANY360_XDK_BIND(82993598, CrtWcslen)
ANY360_XDK_BIND(82995D18, CrtSetExp)
ANY360_XDK_BIND(82995D40, CrtGetExp)
ANY360_XDK_BIND(82995D58, CrtAddExp)
ANY360_XDK_BIND(82995D90, CrtSptype)
ANY360_XDK_BIND(82990D60, CrtCeilNative)
ANY360_XDK_BIND(8298FF50, CrtFloorNative)

// XAPI. XMemCpy steps by the global at 0x82A97F20 (lis -32087; lwz 32544).
ANY360_XDK_BIND(829A92A0, XapiGetLastError)
ANY360_XDK_BIND(829A9250, XapiSetLastError)
ANY360_XDK_BIND_WITH(829A0EA8, XMemCpy, 0x82A97F20)
// XAudio (the mix as tools/xaudio_bindings.py gta4 prints it). kFused: the code is generated with the
// shared SDK, whose vmaddfp rounds once. Run the tool again after any code generation.
ANY360_XDK_BIND_XAUDIO_MIX(8216D7E0, 0x8314749C, 0x82A97F24, kFused)
ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT(8216C968, kNone)

// D3D: resources and texture sizes.
ANY360_XDK_BIND(829D19A0, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureDimensions>)
ANY360_XDK_BIND(829D1AC0, D3dState<::any360::host::rexglue::xdk::d3d_state::FormatBlock>)
ANY360_XDK_BIND(829D1BE0, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureLevelBytes>)
ANY360_XDK_BIND(829D8D00, D3dState<::any360::host::rexglue::xdk::d3d_state::ResourceType>)
ANY360_XDK_BIND(829D94D0, D3dState<::any360::host::rexglue::xdk::d3d_state::VertexBufferUnlock>)
ANY360_XDK_BIND(829DE2F0, D3dState<::any360::host::rexglue::xdk::d3d_state::FlushCpuRange>)
// The ANY360_D3D_BIND functions of this file are d3d_draw.h handlers, which any360_xdk_verify does not compare; Any360's
// tests do, on this title's own code.
ANY360_D3D_BIND(829D92C0, ResourceAddRefOrOriginal)
ANY360_D3D_BIND(829D9338, ResourceReleaseOrOriginal)
// The function D3DResource_Release calls on a resource whose count reached 0.
extern "C" void sub_829D8D90(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kDestroyResourceSet =
    (::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_829D8D90, true);
// D3DResource_LockCpu and D3DVertexBuffer_Lock (needs Any360 0.1.1476 or later), and what the lock goes through: the
// title's global that leads to the device, its wait on a fence and its room in the command buffer.
extern "C" void sub_829D7D90(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_829D8568(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kResourceLockSet =
    (::any360::host::rexglue::d3d_draw::g_runtime.device_slot = 0x82000768u,
     ::any360::host::rexglue::d3d_draw::g_runtime.block_on_fence = &sub_829D7D90,
     ::any360::host::rexglue::d3d_draw::g_runtime.make_room = &sub_829D8568, true);
ANY360_D3D_BIND(829D8F78, ResourceLockOrOriginal)
ANY360_D3D_BIND(829D9480, VertexBufferLockOrOriginal)

// D3D: what the draws flush into the command buffer.
ANY360_XDK_BIND_WITH(829D9FD8, D3dDirtyConstants, gta4_d3d::kLayout.command_cursor)
ANY360_XDK_BIND_WITH(829D9C38, D3dDirtyWords, gta4_d3d::kLayout.command_cursor)
ANY360_D3D_BIND(829D9E78, FlushFetchConstantsOrOriginal)
ANY360_D3D_BIND(829D9CF8, FlushWaitGroupOrOriginal)
ANY360_D3D_BIND(829DA8D0, LinkShadersWith<4, 8, 20, 9>)
// The D3D self-test's cases for the ANY360_D3D_BIND functions but the two locks, which it has no case for: each
// against its own code on generated inputs, on a copy of the device (3,000 calls a case). The two uploads in both
// forms Any360 writes them, PM4 and records.
ANY360_D3D_CASE(resource_addref, "Resource AddRef", __imp__sub_829D92C0, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", __imp__sub_829D9338, state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(fetch_upload, "Fetch constants upload (PM4)", __imp__sub_829D9E78, state::GroupHelper<false, false>);
ANY360_D3D_CASE(fetch_upload_records, "Fetch constants upload (records)", __imp__sub_829D9E78,
                state::GroupHelper<true, false>);
ANY360_D3D_CASE(wait_group, "Wait group upload (PM4)", __imp__sub_829D9CF8, state::GroupHelper<false, true>);
ANY360_D3D_CASE(wait_group_records, "Wait group upload (records)", __imp__sub_829D9CF8,
                state::GroupHelper<true, true>);
ANY360_D3D_CASE(link_shaders, "D3D_LinkShaders", __imp__sub_829DA8D0, state::ShaderLinkWith<4, 8, 20, 9>);

// D3D: textures, streams, shaders and constants bound.
ANY360_XDK_BIND(829CA240, D3dState<::any360::host::rexglue::xdk::d3d_state::SetStreamSource>)
ANY360_XDK_BIND(829CA360, D3dState<::any360::host::rexglue::xdk::d3d_state::SetVertexDeclaration>)
ANY360_XDK_BIND(829D0EE8, D3dState<::any360::host::rexglue::xdk::d3d_state::BoolConstants<false>>)
ANY360_XDK_BIND(829D0F48, D3dState<::any360::host::rexglue::xdk::d3d_state::BoolConstants<true>>)
ANY360_XDK_BIND(829D0FA8, D3dState<::any360::host::rexglue::xdk::d3d_state::IntConstants<false>>)
ANY360_XDK_BIND(829D1000, D3dState<::any360::host::rexglue::xdk::d3d_state::IntConstants<true>>)
ANY360_XDK_BIND(829D1058, D3dState<::any360::host::rexglue::xdk::d3d_state::SetShader<false>>)
ANY360_XDK_BIND(829D1310, D3dState<::any360::host::rexglue::xdk::d3d_state::SetShader<true>>)
ANY360_XDK_BIND(829D14E0, D3dState<::any360::host::rexglue::xdk::d3d_state::SetIndices>)
ANY360_XDK_BIND(829D3728, D3dState<::any360::host::rexglue::xdk::d3d_state::SetTexture>)

// D3D: the viewport and the scissor.
ANY360_XDK_BIND(829CA0F0, D3dState<::any360::host::rexglue::xdk::d3d_state::ApplyScissor>)
ANY360_XDK_BIND(829CA750, D3dState<::any360::host::rexglue::xdk::d3d_state::ViewportFloats>)
ANY360_XDK_BIND(829CA9C8, D3dState<::any360::host::rexglue::xdk::d3d_state::Viewport>)
ANY360_XDK_BIND(829CAA68, D3dState<::any360::host::rexglue::xdk::d3d_state::ViewportOfSurface>)

// D3D: the samplers' state, set and read.
ANY360_XDK_BIND(829C9700, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerFilter<false>>)
ANY360_XDK_BIND(829C97F8, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerLodFlag<1>>)
ANY360_XDK_BIND(829C9890, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerFilter<true>>)
ANY360_XDK_BIND(829C9988, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerLodFlag<0>>)
ANY360_XDK_BIND(829C9A20, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kMipFilter>>)
ANY360_XDK_BIND(829C9B10, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerAnisotropy>)
ANY360_XDK_BIND(829C9DD0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kBorderColor>>)
ANY360_XDK_BIND(829C9E40, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAddressU>>)
ANY360_XDK_BIND(829C9E90, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAddressV>>)
ANY360_XDK_BIND(829C9EE0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAddressW>>)
ANY360_XDK_BIND(829C9F30, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kTrilinearThreshold>>)
ANY360_XDK_BIND(829C9F88, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHGradientExpAdjust>>)
ANY360_XDK_BIND(829C9FE0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kVGradientExpAdjust>>)
ANY360_XDK_BIND(829CA038, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kForceBorderWToMax>>)

// D3D: the render states set.
ANY360_XDK_BIND(829C7DB8, D3dState<::any360::host::rexglue::xdk::d3d_state::CullMode>)
ANY360_XDK_BIND(829C7DE8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kFillMode>>)
ANY360_XDK_BIND(829C7E18, D3dState<::any360::host::rexglue::xdk::d3d_state::AlphaTestEnable>)
ANY360_XDK_BIND(829C7E50, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendEnable>)
ANY360_XDK_BIND(829C7EE0, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorOperation>>)
ANY360_XDK_BIND(829C7F70, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorSource>>)
ANY360_XDK_BIND(829C8000, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorDestination>>)
ANY360_XDK_BIND(829C8090, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaOperation>>)
ANY360_XDK_BIND(829C8100, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaSource>>)
ANY360_XDK_BIND(829C8170, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaDestination>>)
ANY360_XDK_BIND(829C81E0, D3dState<::any360::host::rexglue::xdk::d3d_state::SeparateAlphaBlend>)
ANY360_XDK_BIND(829C82E0, D3dState<::any360::host::rexglue::xdk::d3d_state::AlphaFunc>)
ANY360_XDK_BIND(829C8310, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendFactor>)
ANY360_XDK_BIND(829C8508, D3dState<::any360::host::rexglue::xdk::d3d_state::ZEnable>)
ANY360_XDK_BIND(829C8548, D3dState<::any360::host::rexglue::xdk::d3d_state::ZWriteEnable>)
ANY360_XDK_BIND(829C8578, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kZFunc>>)
ANY360_XDK_BIND(829C85F0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kTwoSidedStencilMode>>)
ANY360_XDK_BIND(829C8628, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilFunc>>)
ANY360_XDK_BIND(829C8658, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilFail>>)
ANY360_XDK_BIND(829C8690, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilZFail>>)
ANY360_XDK_BIND(829C86C8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilPass>>)
ANY360_XDK_BIND(829C86F8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilFunc>>)
ANY360_XDK_BIND(829C8728, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilFail>>)
ANY360_XDK_BIND(829C8760, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilZFail>>)
ANY360_XDK_BIND(829C8798, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilPass>>)
ANY360_XDK_BIND(829C87C8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilRef>>)
ANY360_XDK_BIND(829C87E8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilMask>>)
ANY360_XDK_BIND(829C8808, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kStencilWriteMask>>)
ANY360_XDK_BIND(829C8828, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilRef>>)
ANY360_XDK_BIND(829C8848, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilMask>>)
ANY360_XDK_BIND(829C8868, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kCcwStencilWriteMask>>)
ANY360_XDK_BIND(829C8888, D3dState<::any360::host::rexglue::xdk::d3d_state::ClipPlaneEnable>)
ANY360_XDK_BIND(829C88E0, D3dState<::any360::host::rexglue::xdk::d3d_state::SlopeScaleDepthBias>)
ANY360_XDK_BIND(829C89A8, D3dState<::any360::host::rexglue::xdk::d3d_state::DepthBias>)
ANY360_XDK_BIND(829C8A50, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kMultiSampleAntiAlias>>)
ANY360_XDK_BIND(829C8CC0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap0>>)
ANY360_XDK_BIND(829C8CE0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap1>>)
ANY360_XDK_BIND(829C8D08, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap2>>)
ANY360_XDK_BIND(829C8D30, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap3>>)
ANY360_XDK_BIND(829C8D58, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap4>>)
ANY360_XDK_BIND(829C8D80, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap5>>)
ANY360_XDK_BIND(829C8DA8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap6>>)
ANY360_XDK_BIND(829C8DD0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kWrap7>>)
ANY360_XDK_BIND(829C9020, D3dState<::any360::host::rexglue::xdk::d3d_state::ViewportEnable>)
ANY360_XDK_BIND(829C9410, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kPrimitiveResetEnable>>)
ANY360_XDK_BIND(829C9440, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kPrimitiveResetIndex>>)
ANY360_XDK_BIND(829C9468, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAlphaToMaskEnable>>)
ANY360_XDK_BIND(829C9498, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kAlphaToMaskOffsets>>)
ANY360_XDK_BIND(829C9620, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlBit3>>)
ANY360_XDK_BIND(829C9650, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlBit2>>)
ANY360_XDK_BIND(829C9680, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlBit5>>)
ANY360_XDK_BIND(829C96B0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::kHiZControlByte1>>)
ANY360_XDK_BIND(829CA608, D3dState<::any360::host::rexglue::xdk::d3d_state::SetClipPlane>)

ANY360_XDK_BIND(829C83B0, D3dState<::any360::host::rexglue::xdk::d3d_state::GetBlendFactor>)

// The self-test's cases of the other D3D replacements above: each against the title's own code on generated inputs.
namespace {
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace cs = ::any360::host::rexglue::d3d::state;
using namespace ::any360::host::rexglue::d3d;
ANY360_D3D_CASE(f829d19a0, "D3D_TextureDimensions", __imp__sub_829D19A0, State<xs::TextureDimensions, cs::TextureDimensionInputs>);
ANY360_D3D_CASE(f829d1ac0, "D3D_GpuFormatBlock", __imp__sub_829D1AC0, State<xs::FormatBlock, cs::FormatBlocks>);
ANY360_D3D_CASE(f829d1be0, "D3D_TextureLevelBytes", __imp__sub_829D1BE0, State<xs::TextureLevelBytes, cs::TextureLevelInputs>);
ANY360_D3D_CASE(f829d8d00, "D3DResource_GetType", __imp__sub_829D8D00, State<xs::ResourceType, cs::ResourceTypes>);
ANY360_D3D_CASE(f829d94d0, "D3DVertexBuffer_Unlock", __imp__sub_829D94D0, State<xs::VertexBufferUnlock, cs::VertexBufferUnlocks>);
ANY360_D3D_CASE(f829de2f0, "D3D_FlushCpuCacheRange", __imp__sub_829DE2F0, State<xs::FlushCpuRange, cs::FlushRange>);
ANY360_D3D_CASE(f829ca240, "D3DDevice_SetStreamSource", __imp__sub_829CA240, State<xs::SetStreamSource, cs::Stream>);
ANY360_D3D_CASE(f829ca360, "D3DDevice_SetVertexDeclaration", __imp__sub_829CA360, State<xs::SetVertexDeclaration, cs::VertexDeclaration>);
ANY360_D3D_CASE(f829d0ee8, "D3DDevice_SetVertexShaderConstantB", __imp__sub_829D0EE8, State<xs::BoolConstants<false>, cs::Constants<128, 4>>);
ANY360_D3D_CASE(f829d0f48, "D3DDevice_SetPixelShaderConstantB", __imp__sub_829D0F48, State<xs::BoolConstants<true>, cs::Constants<128, 4>>);
ANY360_D3D_CASE(f829d0fa8, "D3DDevice_SetVertexShaderConstantI", __imp__sub_829D0FA8, State<xs::IntConstants<false>, cs::Constants<16, 16>>);
ANY360_D3D_CASE(f829d1000, "D3DDevice_SetPixelShaderConstantI", __imp__sub_829D1000, State<xs::IntConstants<true>, cs::Constants<16, 16>>);
ANY360_D3D_CASE(f829d1058, "D3DDevice_SetPixelShader", __imp__sub_829D1058, State<xs::SetShader<false>, cs::Shader<false>>);
ANY360_D3D_CASE(f829d3728, "D3DDevice_SetTexture", __imp__sub_829D3728, State<xs::SetTexture, cs::Texture>);
ANY360_D3D_CASE(f829c9700, "D3DDevice_SetSamplerState_MinFilter", __imp__sub_829C9700, State<xs::SamplerFilter<false>, cs::SamplerFilter>);
ANY360_D3D_CASE(f829c97f8, "D3DDevice_SetSamplerState_LodByteBit1", __imp__sub_829C97F8, State<xs::SamplerLodFlag<1>, cs::SamplerStates>);
ANY360_D3D_CASE(f829c9890, "D3DDevice_SetSamplerState_MagFilter", __imp__sub_829C9890, State<xs::SamplerFilter<true>, cs::SamplerFilter>);
ANY360_D3D_CASE(f829c9988, "D3DDevice_SetSamplerState_LodByteBit0", __imp__sub_829C9988, State<xs::SamplerLodFlag<0>, cs::SamplerStates>);
ANY360_D3D_CASE(f829c9a20, "D3DDevice_SetSamplerState_MipFilter", __imp__sub_829C9A20, State<xs::Field<::any360::xdk::d3d_fields::kMipFilter>, cs::FieldInputs<::any360::xdk::d3d_fields::kMipFilter>>);
ANY360_D3D_CASE(f829c9b10, "D3DDevice_SetSamplerState_MaxAnisotropy", __imp__sub_829C9B10, State<xs::SamplerAnisotropy, cs::SamplerStates>);
ANY360_D3D_CASE(f829c9dd0, "D3DDevice_SetSamplerState_BorderColor", __imp__sub_829C9DD0, State<xs::Field<::any360::xdk::d3d_fields::kBorderColor>, cs::FieldInputs<::any360::xdk::d3d_fields::kBorderColor>>);
ANY360_D3D_CASE(f829c9e40, "D3DDevice_SetSamplerState_AddressU", __imp__sub_829C9E40, State<xs::Field<::any360::xdk::d3d_fields::kAddressU>, cs::FieldInputs<::any360::xdk::d3d_fields::kAddressU>>);
ANY360_D3D_CASE(f829c9e90, "D3DDevice_SetSamplerState_AddressV", __imp__sub_829C9E90, State<xs::Field<::any360::xdk::d3d_fields::kAddressV>, cs::FieldInputs<::any360::xdk::d3d_fields::kAddressV>>);
ANY360_D3D_CASE(f829c9ee0, "D3DDevice_SetSamplerState_AddressW", __imp__sub_829C9EE0, State<xs::Field<::any360::xdk::d3d_fields::kAddressW>, cs::FieldInputs<::any360::xdk::d3d_fields::kAddressW>>);
ANY360_D3D_CASE(f829c9f30, "D3DDevice_SetSamplerState_TrilinearThreshold", __imp__sub_829C9F30, State<xs::Field<::any360::xdk::d3d_fields::kTrilinearThreshold>, cs::FieldInputs<::any360::xdk::d3d_fields::kTrilinearThreshold>>);
ANY360_D3D_CASE(f829c9f88, "D3DDevice_SetSamplerState_HGradientExpAdjust", __imp__sub_829C9F88, State<xs::Field<::any360::xdk::d3d_fields::kHGradientExpAdjust>, cs::FieldInputs<::any360::xdk::d3d_fields::kHGradientExpAdjust>>);
ANY360_D3D_CASE(f829c9fe0, "D3DDevice_SetSamplerState_VGradientExpAdjust", __imp__sub_829C9FE0, State<xs::Field<::any360::xdk::d3d_fields::kVGradientExpAdjust>, cs::FieldInputs<::any360::xdk::d3d_fields::kVGradientExpAdjust>>);
ANY360_D3D_CASE(f829ca038, "D3D_SetSamplerForceBorderWToMax", __imp__sub_829CA038, State<xs::Field<::any360::xdk::d3d_fields::kForceBorderWToMax>, cs::FieldInputs<::any360::xdk::d3d_fields::kForceBorderWToMax>>);
ANY360_D3D_CASE(f829c7db8, "D3DDevice_SetRenderState_CullMode", __imp__sub_829C7DB8, State<xs::CullMode, cs::RenderStateFields>);
ANY360_D3D_CASE(f829c7de8, "D3DDevice_SetRenderState_FillMode", __imp__sub_829C7DE8, State<xs::Field<::any360::xdk::d3d_fields::kFillMode>, cs::FieldInputs<::any360::xdk::d3d_fields::kFillMode>>);
ANY360_D3D_CASE(f829c7e18, "D3DDevice_SetRenderState_AlphaTestEnable", __imp__sub_829C7E18, State<xs::AlphaTestEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f829c7e50, "D3DDevice_SetRenderState_AlphaBlendEnable", __imp__sub_829C7E50, State<xs::BlendEnable, cs::Blend>);
ANY360_D3D_CASE(f829c7ee0, "D3DDevice_SetRenderState_BlendOp", __imp__sub_829C7EE0, State<xs::BlendField<::any360::xdk::D3dBlendField::kColorOperation>, cs::Blend>);
ANY360_D3D_CASE(f829c7f70, "D3DDevice_SetRenderState_SrcBlend", __imp__sub_829C7F70, State<xs::BlendField<::any360::xdk::D3dBlendField::kColorSource>, cs::Blend>);
ANY360_D3D_CASE(f829c8000, "D3DDevice_SetRenderState_DestBlend", __imp__sub_829C8000, State<xs::BlendField<::any360::xdk::D3dBlendField::kColorDestination>, cs::Blend>);
ANY360_D3D_CASE(f829c8090, "D3DDevice_SetRenderState_BlendOpAlpha", __imp__sub_829C8090, State<xs::BlendField<::any360::xdk::D3dBlendField::kAlphaOperation>, cs::Blend>);
ANY360_D3D_CASE(f829c8100, "D3DDevice_SetRenderState_SrcBlendAlpha", __imp__sub_829C8100, State<xs::BlendField<::any360::xdk::D3dBlendField::kAlphaSource>, cs::Blend>);
ANY360_D3D_CASE(f829c8170, "D3DDevice_SetRenderState_DestBlendAlpha", __imp__sub_829C8170, State<xs::BlendField<::any360::xdk::D3dBlendField::kAlphaDestination>, cs::Blend>);
ANY360_D3D_CASE(f829c81e0, "D3DDevice_SetRenderState_SeparateAlphaBlendEnable", __imp__sub_829C81E0, State<xs::SeparateAlphaBlend, cs::Blend>);
ANY360_D3D_CASE(f829c82e0, "D3DDevice_SetRenderState_AlphaFunc", __imp__sub_829C82E0, State<xs::AlphaFunc, cs::RenderStateFields>);
ANY360_D3D_CASE(f829c8310, "D3DDevice_SetRenderState_BlendFactor", __imp__sub_829C8310, State<xs::BlendFactor, cs::RenderStateFields>);
ANY360_D3D_CASE(f829c8508, "D3DDevice_SetRenderState_ZEnable", __imp__sub_829C8508, State<xs::ZEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f829c8548, "D3DDevice_SetRenderState_ZWriteEnable", __imp__sub_829C8548, State<xs::ZWriteEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f829c8578, "D3DDevice_SetRenderState_ZFunc", __imp__sub_829C8578, State<xs::Field<::any360::xdk::d3d_fields::kZFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kZFunc>>);
ANY360_D3D_CASE(f829c85f0, "D3DDevice_SetRenderState_TwoSidedStencilMode", __imp__sub_829C85F0, State<xs::Field<::any360::xdk::d3d_fields::kTwoSidedStencilMode>, cs::FieldInputs<::any360::xdk::d3d_fields::kTwoSidedStencilMode>>);
ANY360_D3D_CASE(f829c8628, "D3DDevice_SetRenderState_StencilFunc", __imp__sub_829C8628, State<xs::Field<::any360::xdk::d3d_fields::kStencilFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilFunc>>);
ANY360_D3D_CASE(f829c8658, "D3DDevice_SetRenderState_StencilFail", __imp__sub_829C8658, State<xs::Field<::any360::xdk::d3d_fields::kStencilFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilFail>>);
ANY360_D3D_CASE(f829c8690, "D3DDevice_SetRenderState_StencilZFail", __imp__sub_829C8690, State<xs::Field<::any360::xdk::d3d_fields::kStencilZFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilZFail>>);
ANY360_D3D_CASE(f829c86c8, "D3DDevice_SetRenderState_StencilPass", __imp__sub_829C86C8, State<xs::Field<::any360::xdk::d3d_fields::kStencilPass>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilPass>>);
ANY360_D3D_CASE(f829c86f8, "D3DDevice_SetRenderState_CCW_StencilFunc", __imp__sub_829C86F8, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilFunc>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilFunc>>);
ANY360_D3D_CASE(f829c8728, "D3DDevice_SetRenderState_CCW_StencilFail", __imp__sub_829C8728, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilFail>>);
ANY360_D3D_CASE(f829c8760, "D3DDevice_SetRenderState_CCW_StencilZFail", __imp__sub_829C8760, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilZFail>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilZFail>>);
ANY360_D3D_CASE(f829c8798, "D3DDevice_SetRenderState_CCW_StencilPass", __imp__sub_829C8798, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilPass>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilPass>>);
ANY360_D3D_CASE(f829c87c8, "D3DDevice_SetRenderState_StencilRef", __imp__sub_829C87C8, State<xs::Field<::any360::xdk::d3d_fields::kStencilRef>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilRef>>);
ANY360_D3D_CASE(f829c87e8, "D3DDevice_SetRenderState_StencilMask", __imp__sub_829C87E8, State<xs::Field<::any360::xdk::d3d_fields::kStencilMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilMask>>);
ANY360_D3D_CASE(f829c8808, "D3DDevice_SetRenderState_StencilWriteMask", __imp__sub_829C8808, State<xs::Field<::any360::xdk::d3d_fields::kStencilWriteMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kStencilWriteMask>>);
ANY360_D3D_CASE(f829c8828, "D3DDevice_SetRenderState_CCW_StencilRef", __imp__sub_829C8828, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilRef>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilRef>>);
ANY360_D3D_CASE(f829c8848, "D3DDevice_SetRenderState_CCW_StencilMask", __imp__sub_829C8848, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilMask>>);
ANY360_D3D_CASE(f829c8868, "D3DDevice_SetRenderState_CCW_StencilWriteMask", __imp__sub_829C8868, State<xs::Field<::any360::xdk::d3d_fields::kCcwStencilWriteMask>, cs::FieldInputs<::any360::xdk::d3d_fields::kCcwStencilWriteMask>>);
ANY360_D3D_CASE(f829c8888, "D3DDevice_SetRenderState_ClipPlaneEnable", __imp__sub_829C8888, State<xs::ClipPlaneEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(f829c88e0, "D3DDevice_SetRenderState_SlopeScaleDepthBias", __imp__sub_829C88E0, State<xs::SlopeScaleDepthBias, cs::RenderStateFields>);
ANY360_D3D_CASE(f829c89a8, "D3DDevice_SetRenderState_DepthBias", __imp__sub_829C89A8, State<xs::DepthBias, cs::DepthBias>);
ANY360_D3D_CASE(f829c8a50, "D3DDevice_SetRenderState_MultiSampleAntiAlias", __imp__sub_829C8A50, State<xs::Field<::any360::xdk::d3d_fields::kMultiSampleAntiAlias>, cs::FieldInputs<::any360::xdk::d3d_fields::kMultiSampleAntiAlias>>);
ANY360_D3D_CASE(f829c8cc0, "D3DDevice_SetRenderState_Wrap0", __imp__sub_829C8CC0, State<xs::Field<::any360::xdk::d3d_fields::kWrap0>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap0>>);
ANY360_D3D_CASE(f829c8ce0, "D3DDevice_SetRenderState_Wrap1", __imp__sub_829C8CE0, State<xs::Field<::any360::xdk::d3d_fields::kWrap1>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap1>>);
ANY360_D3D_CASE(f829c8d08, "D3DDevice_SetRenderState_Wrap2", __imp__sub_829C8D08, State<xs::Field<::any360::xdk::d3d_fields::kWrap2>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap2>>);
ANY360_D3D_CASE(f829c8d30, "D3DDevice_SetRenderState_Wrap3", __imp__sub_829C8D30, State<xs::Field<::any360::xdk::d3d_fields::kWrap3>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap3>>);
ANY360_D3D_CASE(f829c8d58, "D3DDevice_SetRenderState_Wrap4", __imp__sub_829C8D58, State<xs::Field<::any360::xdk::d3d_fields::kWrap4>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap4>>);
ANY360_D3D_CASE(f829c8d80, "D3DDevice_SetRenderState_Wrap5", __imp__sub_829C8D80, State<xs::Field<::any360::xdk::d3d_fields::kWrap5>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap5>>);
ANY360_D3D_CASE(f829c8da8, "D3DDevice_SetRenderState_Wrap6", __imp__sub_829C8DA8, State<xs::Field<::any360::xdk::d3d_fields::kWrap6>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap6>>);
ANY360_D3D_CASE(f829c8dd0, "D3DDevice_SetRenderState_Wrap7", __imp__sub_829C8DD0, State<xs::Field<::any360::xdk::d3d_fields::kWrap7>, cs::FieldInputs<::any360::xdk::d3d_fields::kWrap7>>);
ANY360_D3D_CASE(f829c9020, "D3DDevice_SetRenderState_ViewportEnable", __imp__sub_829C9020, State<xs::ViewportEnable, cs::ViewportEnable>);
ANY360_D3D_CASE(f829c9410, "D3DDevice_SetRenderState_PrimitiveResetEnable", __imp__sub_829C9410, State<xs::Field<::any360::xdk::d3d_fields::kPrimitiveResetEnable>, cs::FieldInputs<::any360::xdk::d3d_fields::kPrimitiveResetEnable>>);
ANY360_D3D_CASE(f829c9440, "D3DDevice_SetRenderState_PrimitiveResetIndex", __imp__sub_829C9440, State<xs::Field<::any360::xdk::d3d_fields::kPrimitiveResetIndex>, cs::FieldInputs<::any360::xdk::d3d_fields::kPrimitiveResetIndex>>);
ANY360_D3D_CASE(f829c9468, "D3DDevice_SetRenderState_AlphaToMaskEnable", __imp__sub_829C9468, State<xs::Field<::any360::xdk::d3d_fields::kAlphaToMaskEnable>, cs::FieldInputs<::any360::xdk::d3d_fields::kAlphaToMaskEnable>>);
ANY360_D3D_CASE(f829c9498, "D3DDevice_SetRenderState_AlphaToMaskOffsets", __imp__sub_829C9498, State<xs::Field<::any360::xdk::d3d_fields::kAlphaToMaskOffsets>, cs::FieldInputs<::any360::xdk::d3d_fields::kAlphaToMaskOffsets>>);
ANY360_D3D_CASE(f829c9620, "D3D_SetHiZControlBit3", __imp__sub_829C9620, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlBit3>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlBit3>>);
ANY360_D3D_CASE(f829c9650, "D3D_SetHiZControlBit2", __imp__sub_829C9650, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlBit2>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlBit2>>);
ANY360_D3D_CASE(f829c9680, "D3D_SetHiZControlBit5", __imp__sub_829C9680, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlBit5>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlBit5>>);
ANY360_D3D_CASE(f829c96b0, "D3D_SetHiZControlByte1", __imp__sub_829C96B0, State<xs::Field<::any360::xdk::d3d_fields::kHiZControlByte1>, cs::FieldInputs<::any360::xdk::d3d_fields::kHiZControlByte1>>);
ANY360_D3D_CASE(f829ca608, "D3DDevice_SetClipPlane", __imp__sub_829CA608, State<xs::SetClipPlane, cs::ClipPlane>);
ANY360_D3D_CASE(f829c83b0, "D3DDevice_GetRenderState_BlendFactor", __imp__sub_829C83B0, State<xs::GetBlendFactor, cs::RenderStateFields>);
ANY360_D3D_CASE(f829d14e0, "D3DDevice_SetIndices", __imp__sub_829D14E0, State<xs::SetIndices, cs::RenderStateFields>);
ANY360_D3D_CASE(f829d9fd8, "D3D dirty constants (PM4)", __imp__sub_829D9FD8, DirtyUpload<48, false>);
ANY360_D3D_CASE(f829d9fd8_records, "D3D dirty constants (records)", __imp__sub_829D9FD8, DirtyUpload<48, false, true>);
ANY360_D3D_CASE(f829d9c38, "D3D dirty words (PM4)", __imp__sub_829D9C38, DirtyUpload<48, true>);
ANY360_D3D_CASE(f829d9c38_records, "D3D dirty words (records)", __imp__sub_829D9C38, DirtyUpload<48, true, true>);
ANY360_D3D_CASE(f829d1310, "D3DDevice_SetVertexShader", __imp__sub_829D1310, State<xs::SetShader<true>, cs::Shader<true>>);
ANY360_D3D_CASE(f829ca0f0, "D3D_ApplyScissor", __imp__sub_829CA0F0, State<xs::ApplyScissor, cs::Viewports<0>>);
ANY360_D3D_CASE(f829ca750, "D3D_SetViewportFloats", __imp__sub_829CA750, State<xs::ViewportFloats, cs::Viewports<1>>);
ANY360_D3D_CASE(f829ca9c8, "D3DDevice_SetViewport", __imp__sub_829CA9C8, State<xs::Viewport, cs::Viewports<2>>);
ANY360_D3D_CASE(f829caa68, "D3D_SurfaceViewport", __imp__sub_829CAA68, State<xs::ViewportOfSurface, cs::Viewports<3>>);
// C runtime functions the game's runs never call, or hardly.
ANY360_D3D_CASE(f82995d90, "_sptype", __imp__sub_82995D90, CrtDoubleToR3<&any360::xdk::CrtSptype>);
ANY360_D3D_CASE(f82995d58, "_add_exp", __imp__sub_82995D58, CrtAddExpCase);
ANY360_D3D_CASE(f82992d08, "toupper", __imp__sub_82992D08, CrtToupperCase);
ANY360_D3D_CASE(f82993fd8, "tolower", __imp__sub_82993FD8, CrtTolowerCase);
ANY360_D3D_CASE(f82993598, "wcslen", __imp__sub_82993598, CrtWcslenCase);
ANY360_D3D_CASE(f829915a0, "strrchr", __imp__sub_829915A0, CrtStrrchrCase);
}  // namespace

// Recognised but not bound, and why:
// - 8216EC60 XAudio I3DL2 reverb, 829A4490 / 829A43F0 / 829A4440 / 829A4418 the XMem decompression: not proven on this
//   title yet.
// - 8299C248 mbtowc: runs the title's own code while any360_xdk_unchecked is off by default.
// - the 50 render and sampler state getters matched (829C7DD8 to 829CA078): Any360 runs the title's own code for them in
//   every mode (kTitleCode).
// - 82997160 and 829A1578 (strtol's shape), 82155490 / 82992650 / 82992660 (atoi's or _atoi64's): small entries whose
//   instructions do not tell which function they are.
// - 8216DBB0 XAudio mix ramp: another form than kA and kB (tools/xaudio_bindings.py).
// - 829D98A0 FlushStateGroup, 829C7AD8 WindowScissorPackets: no test of them on this title's code yet.
// - 829C8DF0 to 829C8F00 SetRenderState_Wrap8-15: dirty bit 0x1000 here, 0x2000 in the native.
// - 829D0D18, 829D0E00 SetVertexShaderConstantF, SetPixelShaderConstantF: other stack words written than the native's.
// - SetRenderTarget, 829CAE68 SetDepthStencilSurface: the host's verify ranges are Crackdown's device offsets.
// - 829CCB10, 829CCEF8, 829CC660 the draws and BeginVertices, 829D4360 Clear, 829D3400 CreateTexture, 829CD958
//   EndTiling, 829D7CB8 KickOff, 829D7D90 BlockOnFence, 829D8780 RingAlloc, 829D83E0 SegmentClose: need the whole
//   draw runtime table (g_runtime) with helpers this build compiles differently.
