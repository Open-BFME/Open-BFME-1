// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
extern "C" void _ReadWriteBarrier( void );
#pragma intrinsic( _ReadWriteBarrier )
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : dx8 caps                                                     *
 *                                                                                             *
 *                     $Archive:: /Commando/Code/ww3d2/dx8caps.cpp                            $*
 *                                                                                             *
 *              Original Author:: Hector Yee                                                   *
 *                                                                                             *
 *                       Author : Kenny Mitchell                                               * 
 *                                                                                             * 
 *                     $Modtime:: 06/27/02 1:27p                                              $*
 *                                                                                             *
 *                    $Revision:: 31                                                          $*
 *                                                                                             *
 * 06/27/02 KM Z Format support																						*
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"
#include "dx8caps.h"
#include "dx8wrapper.h"
#include "formconv.h"
#pragma warning (disable : 4201)		// nonstandard extension - nameless struct
#include <windows.h>
#include <mmsystem.h>

static StringClass CapsWorkString;

#define DXLOG(n) CapsWorkString.Format n ; CapsLog+=CapsWorkString;
#define COMPACTLOG(n) CapsWorkString.Format n ; CompactLog+=CapsWorkString;

static const char* VendorNames[]={
	"Unknown",
	"NVidia",
	"ATI",
	"Intel",
	"S3",
	"PowerVR",
	"Matrox",
	"3Dfx",
	"3DLabs",
	"CirrusLogic",
	"Rendition"
};

DX8Caps::VendorIdType DX8Caps::Define_Vendor(unsigned vendor_id)
{
	switch (vendor_id) {
	case 0x3d3d:
	case 0x104c: return VENDOR_3DLABS;
	case 0x12D2: // STB - NVIDIA's Riva128
	case 0x14AF: // Guillemot's NVIDIA based cards
	case 0x10de: return VENDOR_NVIDIA;
	case 0x1002: return VENDOR_ATI;
	case 0x8086: return VENDOR_INTEL;
	case 0x5333: return VENDOR_S3;
	case 0x104A: return VENDOR_POWERVR;
	case 0x102B: return VENDOR_MATROX;
	case 0x1142: // Alliance based reference cards
	case 0x109D: // Macronix based reference cards
	case 0x121A: return VENDOR_3DFX;
	default:
		return VENDOR_UNKNOWN;
	}
}

static const char* DeviceNamesNVidia[]={
	"Unknown NVidia device",
	"GeForce3",
	"Quadro2 PRO",
	"GeForce2 Go",
	"GeForce2 ULTRA",
	"GeForce2 GTS",
	"Quadro",
	"GeForce DDR",
	"GeForce 256",
	"TNT2 Aladdin",
	"TNT2",
	"TNT2 ULTRA",
	"TNT2 Vanta",
	"TNT2 M64",
	"TNT",
	"RIVA 128",
	"TNT Vanta",
	"NV1",
	"GeForce2 MX"
	"GeForce4 Ti 4600",
	"GeForce4 Ti 4400",
	"GeForce4 Ti",
	"GeForce4 Ti 4200",
	"GeForce4 MX 460",
	"GeForce4 MX 440",
	"GeForce4 MX 420",
	"GeForce4",
	"GeForce4 Go 440",
	"GeForce4 Go 420",
	"GeForce4 Go 420 32M",
	"GeForce4 Go 440 64M",
	"GeForce4 Go",
	"GeForce3 Ti 500",
	"GeForce3 Ti 200",
	"GeForce2 Integrated",
	"GeForce2 Ti",
	"Quadro2 MXR//EX//GO",
	"GeFORCE2_MX 100//200",
	"GeFORCE2_MX 400",
	"Quadro DCC"
};

static const char* DeviceNamesATI[]={
	"Unknown ATI Device",
	"Rage II",
	"Rage II+",
	"Rage IIc PCI",
	"Rage IIc AGP",
	"Rage 128 Mobility",
	"Rage 128 Mobility M3",
	"Rage 128 Mobility M4",
	"Rage 128 PRO ULTRA",
	"Rage 128 4X",
	"Rage 128 PRO GL",
	"Rage 128 PRO VR",
	"Rage 128 GL",
	"Rage 128 VR",
	"Rage PRO",
	"Rage PRO Mobility",
	"Mobility Radeon",
	"Mobility Radeon VE(M6)",
	"Radeon VE",
	"Radeon DDR",
	"Radeon",
	"Mobility R7500",
	"R7500",
	"R8500"
};

static const char* DeviceNames3DLabs[]={
	"Unknown 3DLabs Device",
	"Permedia",
	"300SX",
	"500TX",
	"Delta",
	"MX",
	"Gamma",
	"Permedia2S (ST)",
	"Permedia3",
	"R3",
	"Permedia4",
	"R4",
	"G2",
	"Oxygen VX1",
	"TI P1",
	"Permedia2"
};

static const char* DeviceNames3Dfx[]={
	"Unknown 3Dfx Device",
	"Voodoo 5500 AGP",
	"Voodoo 3",
	"Banshee",
	"Voodoo 2",
	"Voodoo Graphics",
	"Voodoo Rush"
};

static const char* DeviceNamesMatrox[]={
	"Unknown Matrox Device",
	"G550",
	"G400",
	"G200 AGP",
	"G200 PCI",
	"G100 PCI",
	"G100 AGP",
	"Millennium II AGP",
	"Millennium II PCI",
	"Mystique",
	"Millennium",
	"Parhelia",
	"Parhelia AGP 8X"
};

static const char* DeviceNamesPowerVR[]={
	"Unknown PowerVR Device",
	"Kyro"
};

static const char* DeviceNamesS3[]={
	"Unknown S3 Device",
	"Savage MX",
	"Savage 4",
	"Savage 200"
};

static const char* DeviceNamesIntel[]={
	"Unknown Intel Device",
	"i810",
	"i810e",
	"i815"
};

DX8Caps::DeviceTypeATI DX8Caps::Get_ATI_Device(unsigned device_id)
{
	switch (device_id) {
	case 0x4754: return DEVICE_ATI_RAGE_II;
	case 0x4755: return DEVICE_ATI_RAGE_II_PLUS;
	case 0x5656: return DEVICE_ATI_RAGE_IIC_PCI;
	case 0x4756: return DEVICE_ATI_RAGE_IIC_PCI;
	case 0x475A: return DEVICE_ATI_RAGE_IIC_AGP;
	case 0x4759: return DEVICE_ATI_RAGE_IIC_AGP;
	case 0x4757: return DEVICE_ATI_RAGE_IIC_AGP;
	case 0x4742:
	case 0x4744:
	case 0x4749:
	case 0x4750:
	case 0x474C:
	case 0x474E:
	case 0x474D:
	case 0x474F:
	case 0x4752: return DEVICE_ATI_RAGE_PRO;

	case 0x4C4D:
	case 0x4C52:
	case 0x4C42:
	case 0x4C49:
	case 0x4C50: return DEVICE_ATI_RAGE_PRO_MOBILITY;

	case 0x4C57: return DEVICE_ATI_MOBILITY_R7500;

	case 0x4C59:
	case 0x4C5A: return DEVICE_ATI_MOBILITY_RADEON_VE_M6;

	case 0x4D46:
	case 0x4D4C: return DEVICE_ATI_RAGE_128_MOBILITY_M4;
	case 0x4C45:
	case 0x4C46: return DEVICE_ATI_RAGE_128_MOBILITY_M3;

	case 0x5041: 
	case 0x5042: 
	case 0x5043: 
	case 0x5044: 
	case 0x5045: 
	case 0x5046: return DEVICE_ATI_RAGE_128_PRO_GL;

	case 0x5047:
	case 0x5048:
	case 0x5049:
	case 0x504A:
	case 0x504B:
	case 0x504C:
	case 0x504D:
	case 0x504E:
	case 0x504F:
	case 0x5050:
	case 0x5051:
	case 0x5052:
	case 0x5053:
	case 0x5054:
	case 0x5055:
	case 0x5056:
	case 0x5057:
	case 0x5058: return DEVICE_ATI_RAGE_128_PRO_VR;

	case 0x5159:
	case 0x515A: return DEVICE_ATI_RADEON_VE;

	case 0x5144:
	case 0x5145:
	case 0x5146:
	case 0x5147: return DEVICE_ATI_RADEON_DDR;

	case 0x514c:
	case 0x514e:
	case 0x514f: return DEVICE_ATI_R8500;

	case 0x5157: return DEVICE_ATI_R7500;

	case 0x5245: 
	case 0x5246: 
	case 0x534B: 
	case 0x534C: 
	case 0x534D: return DEVICE_ATI_RAGE_128_GL;

	case 0x524B:
	case 0x524C:
	case 0x5345:
	case 0x5346:
	case 0x5347: return DEVICE_ATI_RAGE_128_VR;

	case 0x5446:
	case 0x544C:
	case 0x5452:
	case 0x5453:
	case 0x5454:
	case 0x5455: return DEVICE_ATI_RAGE_128_PRO_ULTRA;

	case 0x534E: return DEVICE_ATI_RAGE_128_4X;

	default: return DEVICE_ATI_UNKNOWN;
	}
}

DX8Caps::DeviceType3DLabs DX8Caps::Get_3DLabs_Device(unsigned device_id)
{
	switch (device_id) {
	case 0x0001: return DEVICE_3DLABS_300SX;
	case 0x0002: return DEVICE_3DLABS_500TX;
	case 0x0003: return DEVICE_3DLABS_DELTA;
	case 0x0004: return DEVICE_3DLABS_PERMEDIA;
	case 0x0006: return DEVICE_3DLABS_MX;
	case 0x0007: return DEVICE_3DLABS_PERMEDIA2;
	case 0x0008: return DEVICE_3DLABS_GAMMA;
	case 0x0009: return DEVICE_3DLABS_PERMEDIA2S_ST;
	case 0x000a: return DEVICE_3DLABS_PERMEDIA3;
	case 0x000b: return DEVICE_3DLABS_R3;
	case 0x000c: return DEVICE_3DLABS_PERMEDIA4;
	case 0x000d: return DEVICE_3DLABS_R4;
	case 0x000e: return DEVICE_3DLABS_G2;
	case 0x4C59: return DEVICE_3DLABS_OXYGEN_VX1;
	case 0x3D04: return DEVICE_3DLABS_TI_P1;
	case 0x3D07: return DEVICE_3DLABS_PERMEDIA2;
	default: return DEVICE_3DLABS_UNKNOWN;
	}
}

DX8Caps::DeviceTypeNVidia DX8Caps::Get_NVidia_Device(unsigned device_id)
{
	switch (device_id) {
	case 0x0250: return DEVICE_NVIDIA_GEFORCE4_TI_4600;
	case 0x0251: return DEVICE_NVIDIA_GEFORCE4_TI_4400;
	case 0x0252: return DEVICE_NVIDIA_GEFORCE4_TI;
	case 0x0253: return DEVICE_NVIDIA_GEFORCE4_TI_4200;
	case 0x0170: return DEVICE_NVIDIA_GEFORCE4_MX_460;
	case 0x0171: return DEVICE_NVIDIA_GEFORCE4_MX_440;
	case 0x0172: return DEVICE_NVIDIA_GEFORCE4_MX_420;
	case 0x0173: return DEVICE_NVIDIA_GEFORCE4;
	case 0x0174: return DEVICE_NVIDIA_GEFORCE4_GO_440;
	case 0x0175: return DEVICE_NVIDIA_GEFORCE4_GO_420;
	case 0x0176: return DEVICE_NVIDIA_GEFORCE4_GO_420_32M;
	case 0x0178: return DEVICE_NVIDIA_GEFORCE4_GO;
	case 0x0179: return DEVICE_NVIDIA_GEFORCE4_GO_440_64M;
	case 0x0203: return DEVICE_NVIDIA_QUADRO_DCC;
	case 0x0202: return DEVICE_NVIDIA_GEFORCE3_TI_500;
	case 0x0201: return DEVICE_NVIDIA_GEFORCE3_TI_200;
	case 0x0200: return DEVICE_NVIDIA_GEFORCE3;
	case 0x01A0: return DEVICE_NVIDIA_GEFORCE2_INTEGRATED;
	case 0x0153: return DEVICE_NVIDIA_QUADRO2_PRO;
	case 0x0152: return DEVICE_NVIDIA_GEFORCE2_ULTRA;
	case 0x0151: return DEVICE_NVIDIA_GEFORCE2_TI;
	case 0x0150: return DEVICE_NVIDIA_GEFORCE2_GTS;
	case 0x0113: return DEVICE_NVIDIA_QUADRO2_MXR_EX_GO;
	case 0x0112: return DEVICE_NVIDIA_GEFORCE2_GO;
	case 0x0111: return DEVICE_NVIDIA_GEFORCE2_MX_100_200;
	case 0x0110: return DEVICE_NVIDIA_GEFORCE2_MX_400;
	case 0x0103: return DEVICE_NVIDIA_QUADRO;
	case 0x0101: return DEVICE_NVIDIA_GEFORCE_DDR;
	case 0x0100: return DEVICE_NVIDIA_GEFORCE_256;
	case 0x00A0: return DEVICE_NVIDIA_TNT2_ALADDIN;
	case 0x0028: return DEVICE_NVIDIA_TNT2;
	case 0x0029: return DEVICE_NVIDIA_TNT2_ULTRA;
	case 0x002C: return DEVICE_NVIDIA_TNT2_VANTA;
	case 0x002D: return DEVICE_NVIDIA_TNT2_M64;
	case 0x0020: return DEVICE_NVIDIA_TNT;
	case 0x0008: return DEVICE_NVIDIA_NV1;

	// STB cards
	case 0x0019:
	case 0x0018: return DEVICE_NVIDIA_RIVA_128;

	// Guillemot Cards
	case 0x5008: return DEVICE_NVIDIA_TNT_VANTA;		// Maxi Gamer Phoenix 2
	case 0x5810: return DEVICE_NVIDIA_TNT2;			// Maxi Gamer Xentor
	case 0x5820: return DEVICE_NVIDIA_TNT2_ULTRA;	// Maxi Gamer Xentor 32
	case 0x4d20: return DEVICE_NVIDIA_TNT2_M64;		// Maxi Gamer Cougar
	case 0x5620: return DEVICE_NVIDIA_TNT2_M64;		// Maxi Gamer Cougar Video Edition
	case 0x5020: return DEVICE_NVIDIA_GEFORCE_256;	// Maxi Gamer 3D Prophet

	default: return DEVICE_NVIDIA_UNKNOWN;
	}
}


DX8Caps::DeviceType3Dfx DX8Caps::Get_3Dfx_Device(unsigned device_id)
{
	switch (device_id) {
	case 0x0009: return DEVICE_3DFX_VOODOO_5500_AGP;
	case 0x0005: return DEVICE_3DFX_VOODOO_3;
	case 0x0003: return DEVICE_3DFX_BANSHEE;
	case 0x0002: return DEVICE_3DFX_VOODOO_2;
	case 0x0001: return DEVICE_3DFX_VOODOO_GRAPHICS;
	case 0x643d: // Alliance AT25/AT3D based reference board
	case 0x8626: // Macronix based reference board
		return DEVICE_3DFX_VOODOO_RUSH;
	default: return DEVICE_3DFX_UNKNOWN;
	}
}

DX8Caps::DeviceTypeMatrox DX8Caps::Get_Matrox_Device(unsigned device_id)
{
	switch (device_id) {
	case 0x2527: return DEVICE_MATROX_G550;
	case 0x0525: return DEVICE_MATROX_G400;
	case 0x0521: return DEVICE_MATROX_G200_AGP;
	case 0x0520: return DEVICE_MATROX_G200_PCI;
	case 0x1000: return DEVICE_MATROX_G100_PCI;
	case 0x1001: return DEVICE_MATROX_G100_AGP;
	case 0x051F: return DEVICE_MATROX_MILLENNIUM_II_AGP;
	case 0x051B: return DEVICE_MATROX_MILLENNIUM_II_PCI;
	case 0x051A: return DEVICE_MATROX_MYSTIQUE;
	case 0x0519: return DEVICE_MATROX_MILLENNIUM;
	case 0x0527: return DEVICE_MATROX_PARHELIA;
	case 0x0528: return DEVICE_MATROX_PARHELIA_AGP8X;

	default: return DEVICE_MATROX_UNKNOWN;
	}
}
 
DX8Caps::DeviceTypePowerVR DX8Caps::Get_PowerVR_Device(unsigned device_id)
{
	switch (device_id) {
	case 0x0010: return DEVICE_POWERVR_KYRO;
	default: return DEVICE_POWERVR_UNKNOWN;
	}
}

DX8Caps::DeviceTypeS3 DX8Caps::Get_S3_Device(unsigned device_id)
{
	switch (device_id) {
	case 0x8C10: return DEVICE_S3_SAVAGE_MX;
	case 0x8A22: return DEVICE_S3_SAVAGE_4;
	case 0x9102: return DEVICE_S3_SAVAGE_200;
	default: return DEVICE_S3_UNKNOWN;
	}
}

DX8Caps::DeviceTypeIntel DX8Caps::Get_Intel_Device(unsigned device_id)
{
	switch (device_id) {
	case 0x7123: return DEVICE_INTEL_810;
	case 0x7121: return DEVICE_INTEL_810E;
	case 0x1132: return DEVICE_INTEL_815;
	default: return DEVICE_INTEL_UNKNOWN;
	}
}

// Both retail DX8Caps constructors are owned by DX8Caps_ctor_caps_Thunk.cpp:
// device form at RVA 0091CB00 (233 bytes), capability record at 0091CBF0
// (261 bytes). The upstream capability-record constructor uses the wrong
// class layout and must not compete with the verified retail provider.

//Don't really need this but I added this function to free static variables so
//they don't show up in our memory manager as a leak. -MW 7-22-03
// ?Shutdown@DX8Caps@@SAXXZ present-unmatched
void DX8Caps::Shutdown(void)
{
	CapsWorkString.Release_Resources();
}

// ----------------------------------------------------------------------------
//
// Init the caps structure
//
// ----------------------------------------------------------------------------

// BFME's device interface is IDirect3DDevice9, not IDirect3DDevice8, so the
// software-vertex-processing switch is the dedicated method at vtable slot 77
// (+0x134) rather than the D3DRS_SOFTWAREVERTEXPROCESSING render state ZH sets
// through SetRenderState. Three independent slots confirm the D3D9 numbering
// against retail: SetRenderState +0xe4 (D3D9 index 57), SetVertexShaderConstantF
// +0x178 (94) and SetPixelShaderConstantF +0x1b4 (109) -- exactly the offsets
// inputs/reference/shims/d3d8_shim_validated.h was padded to reproduce. That shim
// still models the intervening slots with DX8 names, so slot 77 is spelled here
// as a direct dispatch rather than renamed out from under every other WW3D2
// source in the tree.
typedef HRESULT (__stdcall *SetSoftwareVertexProcessingProc)(IDirect3DDevice8 *device, BOOL software);

static void Set_Software_Vertex_Processing(IDirect3DDevice8 *device, BOOL software)
{
	(*(SetSoftwareVertexProcessingProc **)device)[0x134 / 4](device, software);
}

// Same overlay trick as BFME_DX8Caps_CheckBumpmapFields and
// BFME_DX8Caps_CheckShaderFields: SupportTnL sits at 0x138 in BFME's DX8Caps
// where ours puts it at 0xdc, exactly four bytes ahead of the 0x13c
// SupportBumpEnvmap the bumpmap overlay already uses -- the two agree, which is
// what says this is one layout and not two guesses. The 92-byte gap is
// sizeof(D3DCAPS9) - sizeof(D3DCAPS8): BFME's Caps member is the D3D9 struct,
// which is the same D3D9 device interface the slot-77 dispatch above needs.
// Caps itself still starts at 0x08, so &Caps and Caps.DevCaps at 0x24 are
// already at their retail offsets and need no overlay.
struct BFME_DX8Caps_InitCapsFields
{
	char pad[0x138];
	bool supportTnL;						// 0x138
};

void DX8Caps::Init_Caps(IDirect3DDevice8* D3DDevice)
{
	BFME_DX8Caps_InitCapsFields *retail = (BFME_DX8Caps_InitCapsFields *)this;

	Set_Software_Vertex_Processing(D3DDevice,TRUE);
	DX8CALL(GetDeviceCaps(&Caps));

	if ((Caps.DevCaps&D3DDEVCAPS_HWTRANSFORMANDLIGHT)==D3DDEVCAPS_HWTRANSFORMANDLIGHT) {
		retail->supportTnL=true;

		Set_Software_Vertex_Processing(D3DDevice,FALSE);
		DX8CALL(GetDeviceCaps(&Caps));	
	} else {
		retail->supportTnL=false;			
	}
}

// ----------------------------------------------------------------------------
//
// Compute the caps bits
//
// ----------------------------------------------------------------------------
// BFME fills the caps through D3D9, so the caps record is the D3D9 struct, the
// adapter record has D3D9's 32 byte DeviceName, and the class layout differs from
// Zero Hour's.  Same overlay trick as the other bodies in this file.
// Two bits have other values in the build's d3d8 shim than in the Direct3D 9
// header retail used (there the first is called D3DPRASTERCAPS_DEPTHBIAS).
#undef D3DPRASTERCAPS_ZBIAS
#define D3DPRASTERCAPS_ZBIAS 0x04000000L
#undef D3DPTEXTURECAPS_CUBEMAP
#define D3DPTEXTURECAPS_CUBEMAP 0x00000800L
enum {
	BFME_D3DCAPS2_DYNAMICTEXTURES=0x20000000L
};

struct BFME_DX8Caps_ComputeFields
{
	int maxDisplayWidth;					// 0x000
	int maxDisplayHeight;					// 0x004
	D3DCAPS8 caps;							// 0x008
	char padToFlags[0x138 - 0x008 - sizeof(D3DCAPS8)];
	bool supportTnL;						// 0x138
	bool supportDXTC;						// 0x139
	bool supportGamma;						// 0x13a
	bool supportNPatches;					// 0x13b
	char padToZBias[0x26f - 0x13c];
	bool supportZBias;						// 0x26f
	bool supportAnisotropicFiltering;		// 0x270
	bool supportModAlphaAddClr;				// 0x271
	bool supportDot3;						// 0x272
	bool supportPointSprites;				// 0x273
	bool supportCubemaps;					// 0x274
	bool canDoMultiPass;					// 0x275
	bool isFogAllowed;						// 0x276
	bool supportDynamicTextures;			// 0x277
	int maxTexturesPerPass;					// 0x278
	int vertexShaderVersion;				// 0x27c
	int pixelShaderVersion;					// 0x280
	int maxSimultaneousTextures;			// 0x284
	unsigned mappedDevice;					// 0x288
	unsigned rawDevice;						// 0x28c
	unsigned driverBuildVersion;			// 0x290
	int driverVersionStatus;				// 0x294
	int vendorId;							// 0x298
	StringClass driverDLL;					// 0x29c
	IDirect3D8 *direct3D;					// 0x2a0
	StringClass capsLog;					// 0x2a4
	StringClass compactLog;					// 0x2a8
};

struct BFME_D3DADAPTER_IDENTIFIER9
{
	char Driver[512];
	char Description[512];
	char DeviceName[32];
	LARGE_INTEGER DriverVersion;
	DWORD VendorId;
	DWORD DeviceId;
	DWORD SubSysId;
	DWORD Revision;
	GUID DeviceIdentifier;
	DWORD WHQLLevel;
};

#undef DXLOG
#undef COMPACTLOG
#define DXLOG(n) CapsWorkString.Format n ; retail->capsLog+=CapsWorkString;
#define COMPACTLOG(n) CapsWorkString.Format n ; retail->compactLog+=CapsWorkString;

// ?Compute_Caps@DX8Caps@@QAEXW4WW3DFormat@@ABU_D3DADAPTER_IDENTIFIER8@@@Z
// Ported from Open BFME 2 Code/Libraries/Source/WWVegas/WW3D2/dx8caps.cpp.
void DX8Caps::Compute_Caps(WW3DFormat display_format, const D3DADAPTER_IDENTIFIER8& original_adapter_id)
{
	BFME_DX8Caps_ComputeFields *retail=(BFME_DX8Caps_ComputeFields *)this;
	const BFME_D3DADAPTER_IDENTIFIER9 &adapter_id=(const BFME_D3DADAPTER_IDENTIFIER9 &)original_adapter_id;
//	Init_Caps(D3DDevice);

	retail->canDoMultiPass=true;
	retail->isFogAllowed=true;

	retail->capsLog="";
	retail->compactLog="";
	DXLOG(("Video Card: %s\r\n",adapter_id.Description));
	DXLOG(("Driver: %s\r\n",adapter_id.Driver));

	retail->driverDLL=adapter_id.Driver;
	int Product = HIWORD(adapter_id.DriverVersion.HighPart);
	int Version = LOWORD(adapter_id.DriverVersion.HighPart);
	int SubVersion = HIWORD(adapter_id.DriverVersion.LowPart);
	retail->driverBuildVersion = LOWORD(adapter_id.DriverVersion.LowPart);

	DXLOG(("Product=%d, Version=%d, SubVersion=%d, Build=%d\r\n",Product, Version, SubVersion, retail->driverBuildVersion));

	retail->vendorId=Define_Vendor(adapter_id.VendorId);
	// Make a guess - if driver doesn't intruduce itself and the name starts with 3, what could it possibly be?
	if (retail->vendorId==VENDOR_UNKNOWN) {
		if (retail->driverDLL[0]=='3') retail->vendorId=VENDOR_3DFX;
	}
	COMPACTLOG(("%s\t",VendorNames[retail->vendorId]));
	DXLOG(("Video Card Chip Vendor: %s\r\n",VendorNames[retail->vendorId]));
	retail->rawDevice=adapter_id.DeviceId;
	DXLOG(("Type of chip: "));
	switch (retail->vendorId) {
	default:
	case VENDOR_UNKNOWN:
		retail->mappedDevice=0;
		DXLOG(("Unknown"));
		COMPACTLOG(("Unknown"));
		break;
	case VENDOR_NVIDIA:
		retail->mappedDevice=(unsigned)Get_NVidia_Device(adapter_id.DeviceId);
		DXLOG((DeviceNamesNVidia[retail->mappedDevice]));
		COMPACTLOG((DeviceNamesNVidia[retail->mappedDevice]));
		break;
	case VENDOR_ATI:
		retail->mappedDevice=(unsigned)Get_ATI_Device(adapter_id.DeviceId);
		DXLOG((DeviceNamesATI[retail->mappedDevice]));
		COMPACTLOG((DeviceNamesATI[retail->mappedDevice]));
		break;
	case VENDOR_INTEL:
		retail->mappedDevice=(unsigned)Get_Intel_Device(adapter_id.DeviceId);
		DXLOG((DeviceNamesIntel[retail->mappedDevice]));
		COMPACTLOG((DeviceNamesIntel[retail->mappedDevice]));
		break;
	case VENDOR_S3:
		retail->mappedDevice=(unsigned)Get_S3_Device(adapter_id.DeviceId);
		DXLOG((DeviceNamesS3[retail->mappedDevice]));
		COMPACTLOG((DeviceNamesS3[retail->mappedDevice]));
		break;
	case VENDOR_POWERVR:
		retail->mappedDevice=(unsigned)Get_PowerVR_Device(adapter_id.DeviceId);
		DXLOG((DeviceNamesPowerVR[retail->mappedDevice]));
		COMPACTLOG((DeviceNamesPowerVR[retail->mappedDevice]));
		break;
	case VENDOR_MATROX:
		retail->mappedDevice=(unsigned)Get_Matrox_Device(adapter_id.DeviceId);
		DXLOG((DeviceNamesMatrox[retail->mappedDevice]));
		COMPACTLOG((DeviceNamesMatrox[retail->mappedDevice]));
		break;
	case VENDOR_3DFX:
		retail->mappedDevice=(unsigned)Get_3Dfx_Device(adapter_id.DeviceId);
		DXLOG((DeviceNames3Dfx[retail->mappedDevice]));
		COMPACTLOG((DeviceNames3Dfx[retail->mappedDevice]));
		break;
	case VENDOR_3DLABS:
		retail->mappedDevice=(unsigned)Get_3DLabs_Device(adapter_id.DeviceId);
		DXLOG((DeviceNames3DLabs[retail->mappedDevice]));
		COMPACTLOG((DeviceNames3DLabs[retail->mappedDevice]));
		break;
	}

	COMPACTLOG(("\t%d\t",retail->driverBuildVersion));

	DXLOG(("\r\n"));

	DXLOG(("Vendor id: 0x%x\r\n",adapter_id.VendorId));
	DXLOG(("Device id: 0x%x\r\n",adapter_id.DeviceId));
	DXLOG(("SubSys id: 0x%x\r\n",adapter_id.SubSysId));
	DXLOG(("Revision: %d\r\n",adapter_id.Revision));

	DXLOG(("GUID = {0x%x, 0x%x, 0x%x}, {0x%2.2x, 0x%2.2x, 0x%2.2x, 0x%2.2x, 0x%2.2x, 0x%2.2x, 0x%2.2x, 0x%2.2x}\r\n",
		adapter_id.DeviceIdentifier.Data1,
		adapter_id.DeviceIdentifier.Data2,
		adapter_id.DeviceIdentifier.Data3,
		adapter_id.DeviceIdentifier.Data4[0],
		adapter_id.DeviceIdentifier.Data4[1],
		adapter_id.DeviceIdentifier.Data4[2],
		adapter_id.DeviceIdentifier.Data4[3],
		adapter_id.DeviceIdentifier.Data4[4],
		adapter_id.DeviceIdentifier.Data4[5],
		adapter_id.DeviceIdentifier.Data4[6],
		adapter_id.DeviceIdentifier.Data4[7]));


	retail->supportPointSprites = (retail->caps.MaxPointSize > 1.0f);
	retail->supportNPatches = ((retail->caps.DevCaps&D3DDEVCAPS_NPATCHES)==D3DDEVCAPS_NPATCHES);
	retail->supportZBias = ((retail->caps.RasterCaps&D3DPRASTERCAPS_ZBIAS)==D3DPRASTERCAPS_ZBIAS);
	retail->supportGamma=((retail->caps.Caps2&D3DCAPS2_FULLSCREENGAMMA)==D3DCAPS2_FULLSCREENGAMMA);
	retail->supportModAlphaAddClr = (retail->caps.TextureOpCaps & D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR) == D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR;
	retail->supportDot3=(retail->caps.TextureOpCaps & D3DTEXOPCAPS_DOTPRODUCT3) == D3DTEXOPCAPS_DOTPRODUCT3;
	retail->supportCubemaps=(retail->caps.TextureCaps & D3DPTEXTURECAPS_CUBEMAP) == D3DPTEXTURECAPS_CUBEMAP;
	retail->supportAnisotropicFiltering=
		(retail->caps.TextureFilterCaps&D3DPTFILTERCAPS_MAGFANISOTROPIC) && (retail->caps.TextureFilterCaps&D3DPTFILTERCAPS_MINFANISOTROPIC);

	// Older NVIDIA drivers falsely advertise support for dynamic textures.
	retail->supportDynamicTextures=(retail->caps.Caps2 & BFME_D3DCAPS2_DYNAMICTEXTURES)==BFME_D3DCAPS2_DYNAMICTEXTURES;
 if(retail->vendorId==VENDOR_NVIDIA && retail->driverBuildVersion<6176)	// Older NVIDIA drivers falsely advertise support for dynamic textures.
	retail->supportDynamicTextures=false;

	DXLOG(("Hardware T&L support: %s\r\n",retail->supportTnL ? "Yes" : "No"));
	DXLOG(("NPatch support: %s\r\n",retail->supportNPatches ? "Yes" : "No"));
	DXLOG(("ZBias support: %s\r\n",retail->supportZBias ? "Yes" : "No"));
	DXLOG(("Gamma support: %s\r\n",retail->supportGamma ? "Yes" : "No"));
	DXLOG(("ModAlphaAddClr support: %s\r\n",retail->supportModAlphaAddClr ? "Yes" : "No"));
	DXLOG(("Dot3 support: %s\r\n",retail->supportDot3 ? "Yes" : "No"));
	DXLOG(("Anisotropic filtering support: %s\r\n",retail->supportAnisotropicFiltering ? "Yes" : "No"));

	Check_Texture_Format_Support(display_format,retail->caps);
	Check_Render_To_Texture_Support(display_format,retail->caps);
	Check_Depth_Stencil_Support(display_format,retail->caps);
	Check_Texture_Compression_Support(retail->caps);
	Check_Bumpmap_Support(retail->caps);
	Check_Shader_Support(retail->caps);
	Check_Driver_Version_Status();
	Check_Maximum_Texture_Support(retail->caps);

	retail->maxTexturesPerPass=retail->maxSimultaneousTextures;

	DXLOG(("Max textures per pass: %d\r\n",retail->maxTexturesPerPass));

	Vendor_Specific_Hacks(original_adapter_id);
	CapsWorkString="";
}

#undef DXLOG
#undef COMPACTLOG
#define DXLOG(n) CapsWorkString.Format n ; CapsLog+=CapsWorkString;
#define COMPACTLOG(n) CapsWorkString.Format n ; CompactLog+=CapsWorkString;

// ----------------------------------------------------------------------------
//
// Check bump map texture support
//
// ----------------------------------------------------------------------------

// Same overlay trick as BFME_DX8Caps_CheckShaderFields below: BFME's DX8Caps is
// laid out differently from Zero Hour's and reconciling the whole class is a
// separate job, so the two members this function touches are reached at retail's
// offsets. SupportBumpEnvmap sits at 0x13c where our class puts it at 0xe0, and
// CapsLog at 0x2a4 where ours has 0x14c -- the same 0x2a4 the shader overlay
// already uses, which is the corroboration that these two are one layout and not
// two guesses.
struct BFME_DX8Caps_CheckBumpmapFields
{
	char pad[0x13c];
	bool supportBumpEnvmap;					// 0x13c
	bool supportBumpEnvmapLuminance;		// 0x13d
	char padAfterFlags[0x2a4 - 0x13e];
	StringClass capsLog;					// 0x2a4
};

// ?Check_Bumpmap_Support@DX8Caps@@AAEXABU_D3DCAPS8@@@Z
void DX8Caps::Check_Bumpmap_Support(const D3DCAPS8& caps)
{
	BFME_DX8Caps_CheckBumpmapFields *retail = (BFME_DX8Caps_CheckBumpmapFields *)this;
	retail->supportBumpEnvmap=!!(caps.TextureOpCaps & D3DTEXOPCAPS_BUMPENVMAP);
	retail->supportBumpEnvmapLuminance=!!(caps.TextureOpCaps & D3DTEXOPCAPS_BUMPENVMAPLUMINANCE);
	CapsWorkString.Format("Bumpmap support: %s\r\n",retail->supportBumpEnvmap ? "Yes" : "No");
	retail->capsLog+=CapsWorkString;
	CapsWorkString.Format("Bumpmap luminance support: %s\r\n",retail->supportBumpEnvmapLuminance ? "Yes" : "No");
	retail->capsLog+=CapsWorkString;
}

// ----------------------------------------------------------------------------
//
// Check compressed texture support
//
// ----------------------------------------------------------------------------

struct BFME_DX8Caps_CompressionFields
{
    char pad[0x139];
    bool supportDXTC;
    char padToDXT[0x1a2 - 0x13a];
    bool supportDXT1;
    bool supportDXT2;
    bool supportDXT3;
    bool supportDXT4;
    bool supportDXT5;
    char padToLog[0x2a4 - 0x1a7];
    StringClass capsLog;
};

// ?Check_Texture_Compression_Support@DX8Caps@@AAEXABU_D3DCAPS8@@@Z
// Ported from Open BFME 2 Code/Libraries/Source/WWVegas/WW3D2/dx8caps.cpp.
void DX8Caps::Check_Texture_Compression_Support(const D3DCAPS8& caps)
{
    BFME_DX8Caps_CompressionFields *retail = (BFME_DX8Caps_CompressionFields *)this;
    bool supportDXT1 = retail->supportDXT1;
    bool supportDXT2 = retail->supportDXT2;
    bool supportDXT3 = retail->supportDXT3;
    bool supportDXT4 = retail->supportDXT4;
    bool ok = (supportDXT1 ? supportDXT1 : supportDXT1) | supportDXT2 | retail->supportDXT5 | supportDXT3 | supportDXT4;
    retail->supportDXTC = ok;
    CapsWorkString.Format("Texture compression support: %s\r\n", ok ? "Yes" : "No");
    retail->capsLog += CapsWorkString;
}

struct BFME_DX8Caps_CheckTextureFormatFields
{
	char pad[0x13e];
	bool supportTextureFormat[105];
	char padAfterFormats[0x2a0 - 0x1a7];
	IDirect3D8 *direct3D;
};

static __forceinline D3DFORMAT BFME_WW3DFormat_To_D3DFormat(WW3DFormat format)
{
	if ((unsigned)format < 100) {
		return (D3DFORMAT)format;
	}
	return (D3DFORMAT)(D3DFMT_DXT1 + (unsigned)format - 100);
}

void DX8Caps::Check_Texture_Format_Support(WW3DFormat display_format,const D3DCAPS8& caps)
{
	BFME_DX8Caps_CheckTextureFormatFields *retail =
		(BFME_DX8Caps_CheckTextureFormatFields *)this;
	if (display_format==WW3D_FORMAT_UNKNOWN) {
		memset(retail->supportTextureFormat, 0, sizeof(retail->supportTextureFormat));
		return;
	}
	for (unsigned i=0;i<105;++i) {
		D3DFORMAT format=BFME_WW3DFormat_To_D3DFormat((WW3DFormat)i);
		retail->supportTextureFormat[i]=SUCCEEDED(
			retail->direct3D->CheckDeviceFormat(
				caps.AdapterOrdinal,
				caps.DeviceType,
				(D3DFORMAT)display_format,
				0,
				D3DRTYPE_TEXTURE,
				format));
	}
}

struct BFME_DX8Caps_RenderTextureFields
{
	char pad[0x1a7];
	bool supportRenderToTextureFormat[100];
	char padAfterFormats[0x2a0 - 0x20b];
	IDirect3D8 *direct3D;
};

void DX8Caps::Check_Render_To_Texture_Support(WW3DFormat display_format,const D3DCAPS8& caps)
{
	BFME_DX8Caps_RenderTextureFields *retail =
		(BFME_DX8Caps_RenderTextureFields *)this;
	if (display_format==WW3D_FORMAT_UNKNOWN) {
		for (unsigned i=0;i<100;++i) {
			retail->supportRenderToTextureFormat[i]=false;
		}
		return;
	}
	for (unsigned i=0;i<100;++i) {
		retail->supportRenderToTextureFormat[i]=SUCCEEDED(
			retail->direct3D->CheckDeviceFormat(
				caps.AdapterOrdinal,
				caps.DeviceType,
				(D3DFORMAT)display_format,
				D3DUSAGE_RENDERTARGET,
				D3DRTYPE_TEXTURE,
				(D3DFORMAT)i));
	}
}

//**********************************************************************************************
//! Check Depth Stencil Format Support
/*! KJM
*/
struct Rva0091B750Fields
{
	char pad0[0x20b];
	bool field20B[100];
	char pad26F[0x2a0 - 0x26f];
	IDirect3D8 *field2A0;
};

// Retail RVA0091B750: Compute_Caps calls this after the two texture checks.
// Its 120-byte body is followed by an 8-byte jump table and 14 selectors.
void DX8Caps::Check_Depth_Stencil_Support(WW3DFormat display_format, const D3DCAPS8& caps)
{
	Rva0091B750Fields *retail = reinterpret_cast<Rva0091B750Fields *>(this);
	if (display_format == WW3D_FORMAT_UNKNOWN) {
		for (unsigned i = 0; i < 100; ++i) {
			retail->field20B[i] = false;
		}
		return;
	}
	for (unsigned i = 70; i < 81; ++i) {
		D3DFORMAT format = (D3DFORMAT)i;
		switch (format) {
		case 70: case 71: case 73: case 75: case 77:
		// The retail selector table includes 82/83 beyond the loop bound.
		case 79: case 80: case 82: case 83:
			retail->field20B[i] = SUCCEEDED(
				retail->field2A0->CheckDeviceFormat(
					caps.AdapterOrdinal, caps.DeviceType, (D3DFORMAT)display_format,
					D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, format));
			break;
		}
	}
}

// 0x284 falls immediately after the two shader-version words the overlay below
// places at 0x27c and 0x280, which is the corroboration that these are one layout.
struct BFME_DX8Caps_MaxTextureField
{
	char pad[0x284];
	int maxSimultaneousTextures;			// 0x284
};

// ?Check_Maximum_Texture_Support@DX8Caps@@AAEXABU_D3DCAPS8@@@Z
void DX8Caps::Check_Maximum_Texture_Support(const D3DCAPS8& caps)
{
	BFME_DX8Caps_MaxTextureField *retail = (BFME_DX8Caps_MaxTextureField *)this;
	retail->maxSimultaneousTextures=caps.MaxSimultaneousTextures;
}

struct BFME_DX8Caps_CheckShaderFields
{
	char pad[0x27c];
	int vertexShaderVersion;
	int pixelShaderVersion;
	char padAfterVersions[0x20];
	StringClass capsLog;
};

// ?Check_Shader_Support@DX8Caps@@AAEXABU_D3DCAPS8@@@Z
void DX8Caps::Check_Shader_Support(const D3DCAPS8& caps)
{
	BFME_DX8Caps_CheckShaderFields *retail = (BFME_DX8Caps_CheckShaderFields *)this;
	retail->vertexShaderVersion = caps.VertexShaderVersion;
	retail->pixelShaderVersion = caps.PixelShaderVersion;
	CapsWorkString.Format("Vertex shader version: %d.%d, pixel shader version: %d.%d\r\n",
		(retail->vertexShaderVersion>>8)&0xff,retail->vertexShaderVersion&0xff,
		(retail->pixelShaderVersion>>8)&0xff,retail->pixelShaderVersion&0xff);
	retail->capsLog += CapsWorkString;
}

struct BFME_DX8Caps_DriverFields
{
	char pad[0x290];
	unsigned driverBuildVersion;
	DX8Caps::DriverVersionStatusType driverVersionStatus;
	DX8Caps::VendorIdType vendorId;
	StringClass driverDLL;
	char padAfterDriverDLL[4];
	StringClass capsLog;
};

#undef DXLOG
#define DXLOG(n) CapsWorkString.Format n; retail->capsLog += CapsWorkString;
// Retail IAT VA0135933C names MSVCR71!_strcmpi. Use that exact import
// spelling with its existing int __cdecl(const char *, const char *) ABI.
void DX8Caps::Check_Driver_Version_Status()
{
	BFME_DX8Caps_DriverFields *retail = (BFME_DX8Caps_DriverFields *)this;
	retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;

	switch (retail->vendorId) {
	// All 3Dfx drivers are bad
	case VENDOR_3DFX:
		retail->driverVersionStatus=DRIVER_STATUS_BAD;
		break;
	case VENDOR_NVIDIA:
		if (!_strcmpi(retail->driverDLL,"nv4.dll")) {
			switch (retail->driverBuildVersion) {
			case 327:	// 5.00.2165.327
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
			}
		}

		if (!_strcmpi(retail->driverDLL,"nv4_disp.dll") || !_strcmpi(retail->driverDLL,"nvdd32.dll")) {
			switch (retail->driverBuildVersion) {
			// 23.11 Is known to be very unstable
			case 2311:
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			// 21.83 Has occasional lock-up at start or exit
			// Darren Korman (DKORMAN2389-2K GeForce3)
			case 2183:
			case 2240:
				retail->driverVersionStatus=DRIVER_STATUS_OK;
				break;
			// 21.81 Has occasional lock-up at start or exit
			case 2181:
				retail->driverVersionStatus=DRIVER_STATUS_OK;
				break;
			case 1440:		// Denzil had problems in opening 16 bit modes, fixed by updating driver
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			case 1410:
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			case 1260:	// Byon - BYONG
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			case 1241:	// Steve Tall gets occasional blue screening with this driver version (blue screen happens in the driver dll)
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			case 1240:	// Robert Powers
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			case 1101:
				retail->driverVersionStatus=DRIVER_STATUS_BAD;//retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
				break;
			case 650:	// Rich Donelly - RENEGADE-JENNA2
				retail->driverVersionStatus=DRIVER_STATUS_BAD;//retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
				break;
			case 649:
				retail->driverVersionStatus=DRIVER_STATUS_BAD;//retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
				break;
			case 635:
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			case 634:	// Sean Decker - SDECKER2339-2K
				retail->driverVersionStatus=DRIVER_STATUS_BAD;//retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
				break;
			case 625:	// TESTIBM240
				retail->driverVersionStatus=DRIVER_STATUS_BAD;//retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
				break;
			case 618:
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			default:
				if (retail->driverBuildVersion<2000) {	// All under 20.xx versions are too old!
					retail->driverVersionStatus=DRIVER_STATUS_BAD;
				}
				else {
					retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
				}
			}
		}
		// Elsa OEM drivers?
		if (!_strcmpi(retail->driverDLL,"egdad.dll")) {
			// We know of version 5.9.0.312 (asked MShelling if he the drivers seem ok)
			switch (retail->driverBuildVersion) {
			default:
				retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
			case 312:
				retail->driverVersionStatus=DRIVER_STATUS_OK;
			}
		}

		// Elsa GLoria
		if (!_strcmpi(retail->driverDLL,"egliid.dll")) {
			switch (retail->driverBuildVersion) {
			default:
				retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
			case 172:
				retail->driverVersionStatus=DRIVER_STATUS_OK;
			}

		}

		// ASUS OEM drivers?
		if (!_strcmpi(retail->driverDLL,"v66_disp.dll")) {
		// TOMSS1: 5.0.2195.379
		}
		break;
	case VENDOR_ATI:
		if (!_strcmpi(retail->driverDLL,"ati2dvag.dll")) {
			switch (retail->driverBuildVersion) {
			case 3287:
				retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
				break;
			case 3281:
				retail->driverVersionStatus=DRIVER_STATUS_OK;	// Not really ok, but we have to accept something...
				break;
			case 3063:
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			case 3273:
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			case 3276:
				retail->driverVersionStatus=DRIVER_STATUS_BAD;
				break;
			}
		}
		if (!_strcmpi(retail->driverDLL,"atid32ae.dll")) {
			switch (retail->driverBuildVersion) {
			case 1010:
				retail->driverVersionStatus=DRIVER_STATUS_OK;
			}
		}
		if (!_strcmpi(retail->driverDLL,"ati3drai.dll")) {
			switch (retail->driverBuildVersion) {
			case 1119:
				retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
			}
		}
		break;
	case VENDOR_POWERVR:
		if (!_strcmpi(retail->driverDLL,"pmx2hal.dll")) {
			switch (retail->driverBuildVersion) {
			case 3111:	// Michael Ruppert - TESTIBM104
			default: retail->driverVersionStatus=DRIVER_STATUS_UNKNOWN;
			}
		}
		break;
	}

	switch (retail->driverVersionStatus) {
	default:
	case DRIVER_STATUS_UNKNOWN:
		DXLOG(("Driver version status: Unknown\r\n"));
		break;
	case DRIVER_STATUS_OK:
		DXLOG(("Driver version status: OK (No known problems)\r\n"));
		break;
	case DRIVER_STATUS_GOOD:
		DXLOG(("Driver version status: Good\r\n"));
		break;
	case DRIVER_STATUS_BAD:
		DXLOG(("Driver version status: Bad (Driver update recommended)\r\n"));
		break;
	}
}

#undef DXLOG
#define DXLOG(n) CapsWorkString.Format n ; CapsLog+=CapsWorkString;

bool DX8Caps::Is_Valid_Display_Format(int width, int height, WW3DFormat format)
{
	// If nothing limits the maximum resolution, accept any resolution
	if (MaxDisplayWidth==0 && MaxDisplayHeight==0) return true;

	if (width>MaxDisplayWidth || height>MaxDisplayHeight) return false;
	return true;
}

// ----------------------------------------------------------------------------
//
// Implement some vendor-specific hacks to fix certain driver bugs that can't be
// avoided otherwise.
//
// ----------------------------------------------------------------------------

struct BFME_DX8Caps_VendorFields
{
	int maxDisplayWidth;
	int maxDisplayHeight;
	char padBeforeDXTC[0x139 - 8];
	bool supportDXTC;
	bool unused13a;
	bool supportNPatches;
	char padBeforeTextureFormats[0x13e - 0x13c];
	bool supportTextureFormat[105];
	char supportRenderToTextureFormat[0x64];
	char padBeforeAnisotropic[0x270 - 0x20b];
	bool supportAnisotropicFiltering;
	bool supportModAlphaAddClr;
	char padBeforeCanDoMultiPass[0x275 - 0x272];
	bool canDoMultiPass;
	bool isFogAllowed;
	char padBeforeMaxTextures[0x278 - 0x277];
	int maxTexturesPerPass;
	char padBeforeDeviceId[0x288 - 0x27c];
	unsigned deviceId;
	char padBeforeVendorId[0x298 - 0x28c];
	DX8Caps::VendorIdType vendorId;
	char padBeforeCapsLog[0x2a4 - 0x29c];
	StringClass capsLog;
};

#define BFME_DX8CAPS_VENDOR_FIELDS BFME_DX8Caps_VendorFields *retail = (BFME_DX8Caps_VendorFields *)this;
#define MaxDisplayWidth retail->maxDisplayWidth
#define MaxDisplayHeight retail->maxDisplayHeight
#define SupportDXTC retail->supportDXTC
#define SupportNPatches retail->supportNPatches
#define SupportRenderToTextureFormat retail->supportRenderToTextureFormat
#define SupportAnisotropicFiltering retail->supportAnisotropicFiltering
#define SupportModAlphaAddClr retail->supportModAlphaAddClr
#define CanDoMultiPass retail->canDoMultiPass
#define IsFogAllowed retail->isFogAllowed
#define MaxTexturesPerPass retail->maxTexturesPerPass
#define DeviceId retail->deviceId
#define VendorId retail->vendorId
#undef DXLOG
#define DXLOG(n) CapsWorkString.Format n; retail->capsLog+=CapsWorkString;

// ?Vendor_Specific_Hacks@DX8Caps@@AAEXABU_D3DADAPTER_IDENTIFIER8@@@Z
// Ported from Open BFME 2 Code/Libraries/Source/WWVegas/WW3D2/dx8caps.cpp.
void DX8Caps::Vendor_Specific_Hacks(const D3DADAPTER_IDENTIFIER8& adapter_id)
{
	BFME_DX8CAPS_VENDOR_FIELDS
	if (VendorId==VENDOR_NVIDIA)
	{
		if (SupportNPatches) {
			DXLOG(("NVidia Driver reported N-Patch support, disabling.\r\n"));
		}
		if (retail->supportTextureFormat[100]) {
			DXLOG(("Disabling DXT1 support on NVidia hardware.\r\n"));
		}

		SupportNPatches = false;
		retail->supportTextureFormat[100] = false;
		bool supportDxt2 = retail->supportTextureFormat[101];
		bool supportDxt3 = retail->supportTextureFormat[102];
		bool supportDxt4 = retail->supportTextureFormat[103];
		bool supportDxt5 = retail->supportTextureFormat[104];
		SupportDXTC = (supportDxt5 ? supportDxt5 : supportDxt5) | supportDxt4 | supportDxt3 | supportDxt2;
	}

	if (VendorId==VENDOR_MATROX) {
		// G400 and G550 claim support for ModAlphaAddClr but argument limitations make it unusable.
		if (DeviceId==DEVICE_MATROX_G400 ||
			DeviceId==DEVICE_MATROX_G550) {
			DXLOG(("ModAlphaAddClr disabled Matrox G400 and G550 cards (cannot put texture in 2nd arg)\r\n"));
			SupportModAlphaAddClr = false;
		}
	}

	if (VendorId==VENDOR_ATI) {
		// Rage Pro doesn't handle multitexturing well enough...
		// It also doesn't really handle render-to-texture...
		if (DeviceId==DEVICE_ATI_RAGE_PRO || DeviceId==DEVICE_ATI_RAGE_PRO_MOBILITY) {
			DXLOG(("Disabling multitexturing on ATI Rage Pro\r\n"));			
			MaxTexturesPerPass=1;
			CanDoMultiPass=false;

			DXLOG(("Disabling render-to-texture on Rage Pro\r\n"));
			for (unsigned i=0;i<100;++i) {
				SupportRenderToTextureFormat[i]=false;
			}
		}

		// Rage 128 Pro GL is used in ATI Rage Fury Maxx
		// The driver support is bad and the card seems to suffer quite a bit from
		// lock-ups and rendering errors. These ease up when multitexturing and
		// render-to-texture are disabled.
		// However, E&B requires multitexturing, so renabling it.
		if (DeviceId==DEVICE_ATI_RAGE_128_PRO_GL) {
			CanDoMultiPass=false;

			DXLOG(("Disabling render-to-texture on ATI Rage 128 Pro GL\r\n"));
			for (unsigned i=0;i<100;++i) {
				SupportRenderToTextureFormat[i]=false;
			}

		}

		if (DeviceId==DEVICE_ATI_RAGE_128_MOBILITY ||
			DeviceId==DEVICE_ATI_RAGE_128_MOBILITY_M3 ||
			DeviceId==DEVICE_ATI_RAGE_128_MOBILITY_M4 ||
			DeviceId==DEVICE_ATI_RAGE_128_PRO_ULTRA ||
			DeviceId==DEVICE_ATI_RAGE_128_4X ||
			DeviceId==DEVICE_ATI_RAGE_128_PRO_GL ||
			DeviceId==DEVICE_ATI_RAGE_128_PRO_VR ||
			DeviceId==DEVICE_ATI_RAGE_128_GL ||
			DeviceId==DEVICE_ATI_RAGE_128_VR) {
			DXLOG(("Maximum screen resolution limited to 1280 x 1024 on ATI Rage 128 cards\r\n"));			
			MaxDisplayWidth=1280;
			MaxDisplayHeight=1024;
			DXLOG(("ModAlphaAddClr disabled ATI Rage 128 cards (cannot put texture in 2nd arg)\r\n"));
			SupportModAlphaAddClr = false;
		}

		if (DeviceId==DEVICE_ATI_MOBILITY_RADEON ||
			DeviceId==DEVICE_ATI_MOBILITY_RADEON_VE_M6 ||
			DeviceId==DEVICE_ATI_RADEON_VE ||
			DeviceId==DEVICE_ATI_RADEON_DDR ||
			DeviceId==DEVICE_ATI_RADEON ||
			DeviceId==DEVICE_ATI_MOBILITY_R7500 ||
			DeviceId==DEVICE_ATI_R7500) {
			DXLOG(("Disabling render-to-texture on Radeon\r\n"));
			for (unsigned i=0;i<100;++i) {
				SupportRenderToTextureFormat[i]=false;
			}
		}

		// CAT-lab reported that selecting anisotorpic filtering on Radeon VE causes a lock up after a while
		if (DeviceId==DEVICE_ATI_RADEON_VE) {
			DXLOG(("Disabling anisotropic filtering on Radeon VE\r\n"));
			SupportAnisotropicFiltering=false;
		}


	}

	if (VendorId==VENDOR_3DFX) {
		// Voodoo2, Banshee and Voodoo3 don't handle multi-texturing with DX8 well enough.
		if (DeviceId==DEVICE_3DFX_VOODOO_3 ||
			DeviceId==DEVICE_3DFX_BANSHEE ||
			DeviceId==DEVICE_3DFX_VOODOO_2) {
			DXLOG(("Disabling multitexturing on Voodoo2/Voodoo3/Banshee\r\n"));			
			MaxTexturesPerPass=1;	// Especially important on Banshee (multitexturing crashes)!!!

			DXLOG(("Maximum screen resolution limited to 1280 x 1024 on Voodoo2/Voodoo3/Banshee\r\n"));			
			MaxDisplayWidth=1280;
			MaxDisplayHeight=1024;
		}

		if (DeviceId==DEVICE_3DFX_VOODOO_3) {
			DXLOG(("Disabling render-to-texture on Voodoo3\r\n"));
			for (unsigned i=0;i<100;++i) {
				SupportRenderToTextureFormat[i]=false;
			}
		}
	}

	if (VendorId==VENDOR_POWERVR) {
		DXLOG(("Maximum screen resolution limited to 1280 x 1024 on PowerVR Kyro cards\r\n"));			
		MaxDisplayWidth=1280;
		MaxDisplayHeight=1024;

		// No fog on scene capture cards! (They don't like fog color changes in mid-frame)
		IsFogAllowed=false;
	}

	if (VendorId==VENDOR_S3) {
		if (DeviceId==DEVICE_S3_SAVAGE_4) {
			DXLOG(("Maximum screen resolution limited to 1024 x 768 on S3 Savage 4 cards\r\n"));			
			MaxDisplayWidth=800;//1024;
			MaxDisplayHeight=600;//768;
		}

		if (DeviceId==DEVICE_S3_SAVAGE_200) {
			DXLOG(("Disabling multitexturing on S3 Savage 2000\r\n"));			
			MaxTexturesPerPass=1;
			CanDoMultiPass=false;
		}


	}
}
