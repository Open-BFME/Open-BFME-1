# W3DMPO_GLUE: BFME's W3D classes have no memory pools

Zero Hour's W3DMPO_GLUE gives a class operator new and delete of its own, which use a pool named after the class. Its
delete ends in MemoryPool::freeBlock, which nothing in BFME 1 provides. always.h says that BFME kept these pools.
Retail says otherwise:

- Delete: the scalar deleting destructors of 46 classes that use the macro call the global operator delete 0x00881EB0.
  They were found through the vftables that the classes' matched constructors and destructors store, or by their row.
  No class was found whose deleting destructor calls anything else.
- New: the global operator new 0x00881F30 runs right before the constructors of 42 of 44 such classes, at 149 places.
  DynamicIBAccessClass and SurfaceClass had no allocation near a constructor.
- Names: a pool is created with its class's name as a string. None of the 71 class names is in the exe.
- The count of static initialisers, which always.h gives as its reason, does not show pools. Without the macro
  meshmdl.cpp has the same initialisers in the same order; only the compiler's _$E numbers move, by 8, and those are in
  our object files, not in the exe.

The 46 classes, with their deleting destructors: AABTreeClass 0x0096ACA0, AABoxRenderObjClass 0x00957820,
AdaptiveDeltaMotionChannelClass 0x0095B030, BitChannelClass 0x009594E0, BumpEnvTextureMapperClass 0x0096A550,
ClassicEnvironmentMapperClass 0x00921F50, DX8IndexBufferClass 0x0091D910, DX8VertexBufferClass 0x0091F360,
DistLODPrototypeClass 0x0014AAE0, EdgeMapperClass 0x009677E0, EnvironmentMapperClass 0x00921F80, FontCharsClass
0x00940770, GridClassicEnvironmentMapperClass 0x00922120, GridEnvironmentMapperClass 0x009221B0,
GridTextureMapperClass 0x00966A90, HLodDefClass 0x00970650, HLodPrototypeClass 0x0014ABA0, HTreeClass 0x009714C0,
Line3DClass 0x00951080, LinearOffsetTextureMapperClass 0x00966890, MatBufferClass 0x0092BA40, MaterialInfoClass
0x009312B0, MeshClass 0x0092E490, MeshLoadContextClass 0x0096FF50, MeshModelClass 0x0094F2E0, MotionChannelClass
0x009594C0, OBBoxRenderObjClass 0x00957B90, ParticleEmitterPrototypeClass 0x0014ABD0, ProxyArrayClass 0x0097C9B0,
RandomTextureMapperClass 0x00969310, Render2DClass 0x006E7C30, RotateTextureMapperClass 0x00967060,
ScaleTextureMapperClass 0x00964650, ScreenMapperClass 0x00922730, SineLinearOffsetTextureMapperClass 0x00967090,
SortingIndexBufferClass 0x0091D930, SortingNodeStruct 0x0093B830, SortingVertexBufferClass 0x0091F2D0,
StepLinearOffsetTextureMapperClass 0x009670C0, TexBufferClass 0x0092C0B0, TimeCodedBitChannelClass 0x0095B050,
TimeCodedMotionChannelClass 0x0095B010, VertexMaterialClass 0x00922220, WSClassicEnvironmentMapperClass 0x00921FD0,
WSEnvironmentMapperClass 0x00922040, ZigZagLinearOffsetTextureMapperClass 0x009670F0.

Without evidence of their own: AggregatePrototypeClass, BoxPrototypeClass, CollectionPrototypeClass,
DazzlePrototypeClass, DynamicIBAccessClass, DynamicMatrix3D, DynamicMeshModel, FVFInfoClass, FontCharsBuffer,
FontCharsClassCharDataStruct, GapFillerClass, HLodClass, HModelPrototypeClass, MatrixMapperClass, NullPrototypeClass,
PrimitivePrototypeClass, RingPrototypeClass, ShareBufferClass, ShdSubMeshClass, SoundRenderObjPrototypeClass,
SpherePrototypeClass, SurfaceClass, TextureClass, ThumbnailManagerClass, UVBufferClass.

The second half of always.h's remark, that W3DMPO is an empty base without a vptr, is not touched by this.

Applied: 32 sources define the macro as empty after always.h, as six others did before, and keep their bytes. always.h
itself is unchanged, because most of the tree includes it. Open: WorldHeightMap.cpp, which takes about 25 minutes to
compile, and the Zero Hour reference unit WW3D2/mapper.cpp, which still has 5 rows.

Related: AsciiString.cpp's Zero Hour copies of ensureUniqueBufferOfSize and freeBytes now use malloc and free, as
StringBase does (releaseBuffer 0x00887940). GameMemory.cpp still has freeBlock's last two callers,
DynamicMemoryAllocator::freeBytes and freeFromW3DMemPool. Neither is matched, and WinMain does not reach them.
