class Object;

class FXListAtBonePosFXNugget
{
	friend void *forceFXListAtBonePosFXNuggetDoFxAtBones();
protected:
	void doFxAtBones(const Object *, int) const;
};

class FXListAtBonePosDoFxAtBonesShim
{
public:
	void run(const Object *obj, int bone) const;
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in FXList.cpp.
inline __declspec(noinline) void FXListAtBonePosFXNugget::doFxAtBones(const Object *obj, int bone) const
{
	((const FXListAtBonePosDoFxAtBonesShim *)this)->run(obj, bone);
}

// ?forceFXListAtBonePosFXNuggetDoFxAtBones@@YAPAXXZ absent-from-retail
void *forceFXListAtBonePosFXNuggetDoFxAtBones()
{
	void (FXListAtBonePosFXNugget::*function)(const Object *obj, int bone) const = &FXListAtBonePosFXNugget::doFxAtBones;
	return *(void **)&function;
}
