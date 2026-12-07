// cl: /GS
//
// Retail 0x007F14B0 writes the metadata and removal attributes of a FESL blob.
// The address-derived class preserves its unresolved original owner.

#include <stdio.h>

#include "../../Include/Common/ScalarTypes/Source/FeslInt64.h"

// Retail 0x007E8AC0 is matched as Rva007E8AC0::run (functions.csv).  This
// TU only calls that body through the message pointer, so it is spelled
// through its defining class; the same pattern is used in
// Common/Rva007F3980AttributeSerialize.cpp.
class Rva007E8AC0
{
public:
	void run( void );                                                // 0x007E8AC0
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

struct Rva007F14B0Attribute
{
	const char *type;
	const char *name;
};

struct Rva007F14B0Record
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
	Rva007F14B0Attribute *attributes;
	int downloadCount;
};

// Retail 0x0130A5F4: this request's TXN name pointer. The VA lies past .data's
// virtual size, so it is a loader-zero cell, and 0x007F14C1 (the load below) is
// its only absolute reference in retail .text. Defined here, the consumer being
// its only reader, the way the Fesl txn cells are defined in
// V2FeslTxnRequests.cpp.
extern const char *g_0130A5F4;
const char *g_0130A5F4 = 0;

class Rva007F14B0BlobWriter
{
public:
	static void __stdcall write(Rva007E8810Message *message,
		FeslInt64 ownerId,
		bool includeDownloadCount,
		const char *const *removeAttributes,
		int removeCount,
		const Rva007F14B0Record *record);
};

// ?write@Rva007F14B0BlobWriter@@SGXPAVRva007E8810Message@@_J_NPBQBDHPBURva007F14B0Record@@@Z
void __stdcall Rva007F14B0BlobWriter::write(Rva007E8810Message *message,
	FeslInt64 ownerId,
	bool includeDownloadCount,
	const char *const *removeAttributes,
	int removeCount,
	const Rva007F14B0Record *record)
{
	const char *txn = g_0130A5F4;
	((Rva007E8AC0 *)message)->run();
	message->m_category = 'blob';
	message->addString("TXN", txn);
	message->addInt64("blobId", ownerId);
	if (record->formatType > -1)
		message->addInt("formatType", record->formatType);
	if (record->iconId > -1)
		message->addInt64("iconId", record->iconId);
	if (record->creator)
		message->addString("creator", record->creator);
	if (record->name)
		message->addString("name", record->name);
	if (record->version)
		message->addString("version", record->version);
	if (record->shortDescription)
		message->addString("shortDescription", record->shortDescription);
	if (record->longDescription)
		message->addString("longDescription", record->longDescription);
	if (record->locale)
		message->addString("locale", record->locale);
	if (includeDownloadCount)
		message->addInt("downloadCount", 0);

	message->addInt("attributes.[]", record->downloadCount);
	unsigned int index;
	for (index = 0; index < (unsigned int)record->downloadCount; ++index)
	{
		char key[64] = { 0 };
		sprintf(key, "attributes.%d.name", index);
		message->addString(key, record->attributes[index].type);
		sprintf(key, "attributes.%d.type", index);
		message->addInt(key, 0);
		sprintf(key, "attributes.%d.value", index);
		message->addString(key, record->attributes[index].name);
	}

	message->addInt("removeAttributes.[]", removeCount);
	for (index = 0; index < (unsigned int)removeCount; ++index)
	{
		char key[64] = { 0 };
		sprintf(key, "removeAttributes.%d", index);
		message->addString(key, removeAttributes[index]);
	}
}
