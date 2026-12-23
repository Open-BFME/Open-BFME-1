class AudioEventInfoRef
{
public:
	~AudioEventInfoRef();
	void *m_info;
};

enum BodyDamageType { BODY_PRISTINE };

class Drawable
{
public:
	// GameClient/GUI/Rva0041ABE0ReplaceResource.cpp
	AudioEventInfoRef rva00417430AmbientInfo(BodyDamageType dt);
};

class BfmeVirtQR
{
public:
	virtual void bfmeV00QR();
	virtual void bfmeV04QR();
	virtual void bfmeV08QR();
	virtual void bfmeV0CQR();
	virtual void bfmeV10QR();
	virtual void bfmeV14QR();
	virtual void bfmeV18QR();
	virtual void bfmeV1CQR();
	virtual int bfmeV20QR();
};

class BfmeMidQR
{
public:
	unsigned char m_bfmeHeadQR[0x200];
	BfmeVirtQR *m_bfme200QR;
};

class BfmeHostQR
{
public:
	void *bfmeApplyQR(void *arg);
	void Rva00417430AudioSelector(void * a0,int a1) {
	 // the getter's hidden result pointer is the first argument here
	 union { AudioEventInfoRef (Drawable::*getter)(BodyDamageType); void (BfmeHostQR::*member)(void *,int); } c;
	 c.getter = &Drawable::rva00417430AmbientInfo;
	 (this->*c.member)(a0,a1);
	}

	unsigned char m_bfmeHeadQR[0xfc];
	BfmeMidQR *m_bfmeFCQR;
};

void *BfmeHostQR::bfmeApplyQR(void *arg)
{
	BfmeMidQR *p = m_bfmeFCQR;
	int r = 0;
	int volatile deadQR = r;

	if (p != 0)
		r = p->m_bfme200QR->bfmeV20QR();

	Rva00417430AudioSelector(arg, r);

	return arg;
}
