// Grand Theft Auto IV's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside the C
// runtime functions and the D3D GPU wait step that any360_bind_xdk_crt finds on
// its own (CMakeLists.txt; they are not bound again here). Each binding keeps the function's own code as its fallback;
// --any360_xdk_natives=false runs the functions' own code alone.
//
// Static work: compared instruction by instruction with Crackdown's build of each function, through this runtime's
// device layout (src/d3d_layout.h, generated from Any360's titles/gta4/d3d_layout.json). NOT compiled and NOT verified
// yet: any360_xdk_verify must report 0 different before this is committed.
#include "any360/host/d3d_cases.h"
#include "any360/host/d3d_draw.h"
#include "any360/host/d3d_selftest.h"
#include "any360/host/xdk_natives.h"
#include "d3d_layout.h"

// The D3D device layout of this title's runtime, set before the title's first D3D call.
[[maybe_unused]] static const bool kD3dLayoutSet =
    (::any360::host::rexglue::xdk::SetD3dLayout(gta4_d3d::kLayout), true);

// The C runtime functions tools/xdk_crt.py does not find by signature here.
ANY360_XDK_BIND(829915A0, CrtStrrchr)
ANY360_XDK_BIND(8298FEF0, CrtStrncpy)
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
// Native only with --any360_xdk_unchecked=true.
ANY360_XDK_BIND(82990D60, CrtCeilNative)

// XAPI. XMemCpy steps by the global at 0x82A97F20 (lis -32087; lwz 32544).
ANY360_XDK_BIND(829A92A0, XapiGetLastError)
ANY360_XDK_BIND(829A9250, XapiSetLastError)
ANY360_XDK_BIND_WITH(829A0EA8, XMemCpy, 0x82A97F20)
// The LZX decompression of the game's resources, bound together: the decompression finds the stream that the context's
// creation made. GTA IV keeps two contexts, one for each "[RAGE] pgStreamer::Worker" thread (window 128 KB). Native
// only with --any360_xdk_unchecked=true until checked in game.
ANY360_XDK_BIND(829A4490, XMemCreateDecompressionContext)
ANY360_XDK_BIND(829A43F0, XMemResetDecompressionContext)
ANY360_XDK_BIND(829A4440, XMemDestroyDecompressionContext)
ANY360_XDK_BIND(829A4418, XMemDecompressStream)

// XAudio (the mix and the reverb as tools/xaudio_bindings.py gta4 prints them). kFused: the code is generated with the
// shared SDK, whose vmaddfp rounds once. Run the tool again after any code generation.
ANY360_XDK_BIND_XAUDIO_MIX(8216D7E0, 0x8314749C, 0x82A97F24, kFused)
ANY360_XDK_BIND_XAUDIO_I3DL2(8216EC60, kE, kFused)
ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT(8216C968, kNone)

// D3D: resources and texture sizes.
ANY360_XDK_BIND(829D19A0, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureDimensions>)
ANY360_XDK_BIND(829D1AC0, D3dState<::any360::host::rexglue::xdk::d3d_state::FormatBlock>)
ANY360_XDK_BIND(829D1BE0, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureLevelBytes>)
ANY360_XDK_BIND(829D8D00, D3dState<::any360::host::rexglue::xdk::d3d_state::ResourceType>)
ANY360_XDK_BIND(829D94D0, D3dState<::any360::host::rexglue::xdk::d3d_state::VertexBufferUnlock>)
ANY360_XDK_BIND(829DE2F0, D3dState<::any360::host::rexglue::xdk::d3d_state::FlushCpuRange>)
// The four ANY360_D3D_BIND functions of this file are d3d_draw.h handlers, which any360_xdk_verify does not compare.
// fn-handler's test did, with this title's own code (2026-12-24: 256 random calls each, 0 different).
ANY360_D3D_BIND(829D92C0, ResourceAddRefOrOriginal)
ANY360_D3D_BIND(829D9338, ResourceReleaseOrOriginal)
// The function D3DResource_Release calls on a resource whose count reached 0.
extern "C" void sub_829D8D90(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kDestroyResourceSet =
    (::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_829D8D90, true);

// D3D: what the draws flush into the command buffer.
ANY360_XDK_BIND_WITH(829D9FD8, D3dDirtyConstants, gta4_d3d::kLayout.command_cursor)
ANY360_XDK_BIND_WITH(829D9C38, D3dDirtyWords, gta4_d3d::kLayout.command_cursor)
ANY360_D3D_BIND(829D9E78, FlushFetchConstantsOrOriginal)
ANY360_D3D_BIND(829D9CF8, FlushWaitGroupOrOriginal)
// The D3D self-test's cases for the four ANY360_D3D_BIND functions: each against its own code on generated inputs, on
// a copy of the device (3,000 calls a case). The two uploads in both forms Any360 writes them, PM4 and records.
ANY360_D3D_CASE(resource_addref, "Resource AddRef", __imp__sub_829D92C0, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", __imp__sub_829D9338, state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(fetch_upload, "Fetch constants upload (PM4)", __imp__sub_829D9E78, state::GroupHelper<false, false>);
ANY360_D3D_CASE(fetch_upload_records, "Fetch constants upload (records)", __imp__sub_829D9E78,
                state::GroupHelper<true, false>);
ANY360_D3D_CASE(wait_group, "Wait group upload (PM4)", __imp__sub_829D9CF8, state::GroupHelper<false, true>);
ANY360_D3D_CASE(wait_group_records, "Wait group upload (records)", __imp__sub_829D9CF8,
                state::GroupHelper<true, true>);

// D3D: textures, streams, shaders and constants bound.
ANY360_XDK_BIND(829CA240, D3dState<::any360::host::rexglue::xdk::d3d_state::SetStreamSource>)
ANY360_XDK_BIND(829CA360, D3dState<::any360::host::rexglue::xdk::d3d_state::SetVertexDeclaration>)
ANY360_XDK_BIND(829D0EE8, D3dState<::any360::host::rexglue::xdk::d3d_state::BoolConstants<false>>)
ANY360_XDK_BIND(829D0F48, D3dState<::any360::host::rexglue::xdk::d3d_state::BoolConstants<true>>)
ANY360_XDK_BIND(829D0FA8, D3dState<::any360::host::rexglue::xdk::d3d_state::IntConstants<false>>)
ANY360_XDK_BIND(829D1000, D3dState<::any360::host::rexglue::xdk::d3d_state::IntConstants<true>>)
ANY360_XDK_BIND(829D1058, D3dState<::any360::host::rexglue::xdk::d3d_state::SetShader<false>>)
// SetIndices also starts the D3D self-test (--any360_d3d_selftest=true): the functions that start it in Any360
// (SetShaderConstants, EndVertices) are not bound here. One test of a number when it is off.
extern "C" void __imp__sub_829D14E0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_829D14E0(PPCContext& __restrict ctx, uint8_t* base) {
  ::any360::host::rexglue::d3d::SawDevice(ctx, base, ctx.r3.u32);
  ::any360::host::rexglue::xdk::D3dState<::any360::host::rexglue::xdk::d3d_state::SetIndices>(ctx, base,
                                                                                              &__imp__sub_829D14E0);
}
ANY360_XDK_BIND(829D3728, D3dState<::any360::host::rexglue::xdk::d3d_state::SetTexture>)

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

// Recognised but not bound, and why:
// - the 50 render and sampler state getters matched (829C7DD8 to 829CA078): Any360 runs the title's own code for them in
//   every mode (kTitleCode).
// - 8299C248 mbtowc: Fable II leaves the same function to its own code; the reason is not known.
// - 82997160 and 829A1578 (strtol's shape), 82155490 / 82992650 / 82992660 (atoi's or _atoi64's): small entries whose
//   instructions do not tell which function they are.
// - 8216DBB0 XAudio mix ramp: another form than kA and kB (tools/xaudio_bindings.py).
// - 829D98A0 FlushStateGroup, 829C7AD8 WindowScissorPackets: this runtime tests bit 0x20 of the tiling options byte
//   (10943) where the native tests 0x40.
// - 829CA0F0 ApplyScissor, 829CA750 viewport floats, 829CA9C8 SetViewport, 829CAA68 surface viewport: verify and
//   bench size the packets of 829C7AD8 with that 0x40.
// - 829C8DF0 to 829C8F00 SetRenderState_Wrap8-15: dirty bit 0x1000 here, 0x2000 in the native.
// - 829D1310 SetVertexShader: clears another bit of the shader flags byte (clrlwi 25) than the native (0,0,30).
// - 829DA8D0 LinkShaders: its arguments are in r4-r7, the native reads r3-r6 (fn-handler is writing one for this form).
// - 829D0D18, 829D0E00 SetVertexShaderConstantF, SetPixelShaderConstantF: other stack words written than the native's.
// - SetRenderTarget, 829CAE68 SetDepthStencilSurface: the host's verify ranges are Crackdown's device offsets.
// - 829D8F78 D3DResource_Lock, 829D9480 D3DVertexBuffer_Lock: read the pending range field, not mapped yet.
// - 829CCB10, 829CCEF8, 829CC660 the draws and BeginVertices, 829D4360 Clear, 829D3400 CreateTexture, 829CD958
//   EndTiling, 829D7CB8 KickOff, 829D7D90 BlockOnFence, 829D8780 RingAlloc, 829D83E0 SegmentClose: need the whole
//   draw runtime table (g_runtime) with helpers this build compiles differently.
