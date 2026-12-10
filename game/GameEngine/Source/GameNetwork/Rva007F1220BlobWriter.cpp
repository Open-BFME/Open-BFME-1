// cl: /GS
//
// Retail 0x007F1220 writes the FESL blob result fields and its attribute list.
// The literal field keys and the six stack arguments identify this as a blob
// writer, but the original class and method name are not present in the tree.

#include <stdio.h>

#include "../../Include/Common/ScalarTypes/Source/FeslInt64.h"

// retail 0x007E8AC0: ?run@Rva007E8AC0@@QAEXXZ
class Rva007E8AC0
{
public:
	void run();
};

class Rva007E8810Message
{
public:
	void addString(const char *key, const char *value);
	void addInt(const char *key, int value);
	void addInt64(const char *key, FeslInt64 value);
	char m_pad00[0x1c];
	unsigned int m_category;
};

class BfmeThingCIC
{
public:
	void bfmeGoCIC(void *key, void *value);
};

class BfmeThingCIB
{
public:
	void bfmeGoCIB(void *key, void *value);
};

class BfmeMsgVIX
{
};

class BfmeThingVIY
{
public:
	void bfmeSubVIY(BfmeMsgVIX *message, void *content, void *size);
};

struct Rva007F1220Owner
{
	FeslInt64 owner;
	int ownerType;
};

struct Rva007F1220Attribute
{
	const char *type;
	const char *name;
};

struct Rva007F1220Record
{
	int formatType;
	int unused04;
	FeslInt64 iconId;
	const char *creator;
	const char *name;
	const char *version;
	const char *shortDescription;
	const char *longDescription;
	const char *locale;
	Rva007F1220Attribute *attributes;
	int downloadCount;
};

// VA 0x0130A5D0 is the +4 (transaction-name) field of the 12-byte Rva007F01F0
// slot at 0x0130A5CC ("AddBlob"): StaticRva007F01F0Initializers.cpp defines it
// once and its .CRT initializer 0x00C6CAC0 constructs it through 0x007F01F0.
class Rva007F01F0;
extern Rva007F01F0 bfmeRva0130A5CCSlot;

class Rva007F1220BlobWriter
{
public:
	void write(Rva007E8810Message *message,
		const Rva007F1220Owner *owner,
		int iconId,
		void *content,
		void *contentSize,
		const Rva007F1220Record *record);
};

void Rva007F1220BlobWriter::write(Rva007E8810Message *message,
	const Rva007F1220Owner *owner,
	int iconId,
	void *content,
	void *contentSize,
	const Rva007F1220Record *record)
{
	const char *txn = reinterpret_cast<const char *const *>(&bfmeRva0130A5CCSlot)[1];
	((Rva007E8AC0 *)message)->run();
	message->m_category = 'blob';
	message->addString("TXN", txn);
	message->addInt64("ownerId", owner->owner);
	message->addInt("ownerType", owner->ownerType);
	message->addInt("type", iconId);
	message->addInt("formatType", record->formatType);
	message->addInt64("iconId", record->iconId);
	message->addString("creator", record->creator);
	message->addString("name", record->name);
	message->addString("version", record->version);
	message->addString("shortDescription", record->shortDescription);
	message->addString("longDescription", record->longDescription);
	message->addString("locale", record->locale);
	((BfmeThingVIY *)this)->bfmeSubVIY((BfmeMsgVIX *)message, content, contentSize);
	message->addInt("attributes.[]", record->downloadCount);

	unsigned int index = 0;
	if ((unsigned int)record->downloadCount <= 0)
		goto attributes_done;
	attributes_loop:
	{
		char key[64] = { 0 };
		sprintf(key, "attributes.%d.name", index);
		message->addString(key, record->attributes[index].type);
		sprintf(key, "attributes.%d.type", index);
		message->addInt(key, 0);
		sprintf(key, "attributes.%d.value", index);
		message->addString(key, record->attributes[index].name);
	}
	++index;
	if (index < (unsigned int)record->downloadCount)
		goto attributes_loop;
	attributes_done:;
}
