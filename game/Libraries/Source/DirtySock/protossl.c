// cl: /Od /GZ /GS /MD /DNDEBUG
/* EA DirtySDK protossl.c. Function names are EA's, from the public
 * DirtySDKEAWebKit 7.5.3 copy at achellies/DuiBrowser commit
 * 03db25634fe8696ee060e1c01bff8fa0911fcba8 (local/core/source/proto/protossl.c).
 * BFME 1 shipped an older release: the public entries come first and the
 * private helpers after them, the handshake steps are inline in
 * ProtoSSLUpdate, and the bodies below are the ones reconstructed from retail.
 * ProtoSSLReset, _GenerateRandom, _ParseHeader, _ParseObject and _ParseString
 * are byte-identical to the 7.5.3 text.
 * Three functions of this unit are still in other files because they are
 * C++-compiled fragments: _ResetState (Rva0080ADE0CommStateReset.cpp) and
 * ProtoSSLConnect / ProtoSSLUpdate (Y2Rva00806580Module.cpp).
 * The one-shot MD5, SHA-1 and RSA helpers at 0x0080D590, 0x0080D620 and
 * 0x0080D6C0 have no 7.5.3 counterpart and keep address-derived names.
 * BFME 1 evidence: targets/game/reverse/identity_evidence/0080ad00-dirtysdk-protossl.md.
 */

/* ---- 0x0080AD00 _GenerateRandom ---- */

/* DirtySock -- mix the tick counters with a 32-dword window off iCount, then
 * optionally RC4-key the caller's state from those 16 bytes.  Retail names the
 * index local iCount (GZ frame descriptor). */

unsigned int NetTick( void );
void CryptArc4Init( void *state, const unsigned char *key, int length, int rounds );
void CryptArc4Apply( void *state, unsigned char *data, int length );

unsigned int g_Rva0130ACE8;
unsigned int g_Rva0130ACEC;
unsigned int g_Rva0130ACF0;
unsigned int g_Rva0130ACF4;

void _GenerateRandom( unsigned char *data, int length, void *state )
{
	int iCount[ 1 ];

	if ( g_Rva0130ACE8 == 0 )
	{
		g_Rva0130ACE8 = NetTick();
	}
	g_Rva0130ACEC = g_Rva0130ACEC + NetTick();
	g_Rva0130ACF0 = g_Rva0130ACF0 + 1;

	for ( iCount[ 0 ] = 0; iCount[ 0 ] < 0x20; iCount[ 0 ]++ )
	{
		g_Rva0130ACF4 = g_Rva0130ACF4 + ( (int *)iCount )[ iCount[ 0 ] ];
	}

	if ( data != 0 )
	{
		CryptArc4Init( state, (unsigned char *)&g_Rva0130ACE8, 0x10, 3 );
		CryptArc4Apply( state, data, length );
	}
}

/* ---- 0x0080B000..0x0080B4AF public entries, 0x0080C390 _SendPacket, 0x0080D980 ProtoSSLSend ---- */

/* EA DirtySock -- allocation helpers for the comm layer, /Od with /GZ.  The
 * first of the 0x00800000..0x00820000 group to be converted; placement is by
 * address neighbourhood and by which allocator each body calls.
 */

/* Rva007F0000Allocator.cpp and BfmeConv1019.cpp define the two entry points. */
#pragma comment(linker, "/alternatename:_Rva007F0000=?Rva007F0000Alloc@@YAPAXH@Z")
#pragma comment(linker, "/alternatename:_Rva007F0030=?bfmeGo1019C@@YAXH@Z")

/* The FESL allocator entry point at 0x007F0000.  It is OPTIMISED code -- no
 * frame pointer, a lazy global and a virtual call -- so it is pinned rather
 * than converted here; it takes a size cdecl and returns the block.  If no
 * allocator has been installed it prints "no FESL allocator defined" and then
 * dereferences the null anyway, so a missing allocator is a crash with a
 * message rather than a null return. */
void *Rva007F0000( unsigned int size );

void * __cdecl memset( void *dest, int c, unsigned int count );
void * __cdecl memcpy( void *dest, const void *source, unsigned int count );
unsigned int __cdecl strlen( const char *text );

/* 0x0080B000 ALLOCATES AND ZEROES A 0x124-BYTE OBJECT.  The size is a literal
 * in two places -- once for the allocation and once for the clear -- so the
 * two cannot disagree at run time but nothing ties them together either.
 *
 * THE ZEROING IS CONDITIONAL AND THE RETURN IS NOT.  A failed allocation
 * skips the clear and returns null, which is correct; but the allocator this
 * calls does not return null on failure, it crashes, so the guard is
 * unreachable in practice and only the shape of it survives.
 */
void *ProtoSSLCreate( void )
{
	void *pObject;

	pObject = Rva007F0000( 0x124 );

	if ( pObject != 0 )
	{
		memset( pObject, 0, 0x124 );
	}

	return pObject;
}

void _ResetState( void *object, int releaseState );
void Rva007F0030( void *object );

void ProtoSSLReset( void *object )
{
	_ResetState( object, 0 );
}

void ProtoSSLDestroy( void *object )
{
	_ResetState( object, 0 );
	Rva007F0030( object );
}

struct Rva0080B000Comm
{
	void *m_socket;
	char m_gap04[ 0x104 ];
	char m_address[ 0x10 ];
	int m_addressLength;
	char m_gap11C[ 4 ];
	void *m_backend;
};

void *SocketOpen( int family, int type, int protocol );
void SocketClose( void *socket );
int SocketBind( void *socket, const void *address, int addressLength );
int SocketListen( void *socket, int mode );
void *SocketAccept( void *socket, void *address, int *addressLength );

int ProtoSSLBind( struct Rva0080B000Comm *comm, const void *address,
	int addressLength )
{
	if ( comm->m_socket != 0 )
	{
		SocketClose( comm->m_socket );
	}

	comm->m_socket = SocketOpen( 2, 1, 0 );
	if ( comm->m_socket == 0 )
	{
		return -7;
	}

	return SocketBind( comm->m_socket, address, addressLength );
}

int ProtoSSLListen( struct Rva0080B000Comm *comm, int mode )
{
	return SocketListen( comm->m_socket, mode );
}

int ProtoSSLDisconnect( struct Rva0080B000Comm *comm )
{
	_ResetState( comm, comm->m_backend != 0 );
	return 0;
}

struct Rva0080B000Comm *ProtoSSLAccept( struct Rva0080B000Comm *comm,
	int unsupported, void *address, int *addressLength )
{
	struct Rva0080B000Comm *accepted;
	void *socket;

	if ( unsupported != 0 )
	{
		return 0;
	}

	socket = SocketAccept( comm->m_socket, address, addressLength );
	if ( socket == 0 )
	{
		return 0;
	}

	accepted = (struct Rva0080B000Comm *)ProtoSSLCreate();
	if ( accepted == 0 )
	{
		SocketClose( socket );
		return 0;
	}

	accepted->m_socket = socket;
	memcpy( accepted->m_address, address, *addressLength );
	accepted->m_addressLength = 0x14;
	return accepted;
}

struct Rva0080D980Backend
{
	int m_field00;
	int m_field04;
};

void CryptMD5Init( void *context );
void CryptMD5Update( void *context, const unsigned char *data, int length );
void CryptMD5Final( void *context, char *out, int outSize );
void CryptArc4Apply( void *state, unsigned char *data, int length );
int SocketSendto( void *socket, const void *data, int length, int flags,
	const void *address, int addressLength );

int _SendPacket( struct Rva0080B000Comm *comm, const void *data, int length )
{
	int payloadLength;
	int headerOffset;
	int writeOffset;
	int baseOffset;
	int padding;
	unsigned char MD5Context[ 0x54 ];
	unsigned char uSeqn[ 4 ];
	unsigned char *state;
	int remainder;

	state = (unsigned char *)comm->m_backend;
	if ( length < 1 || length > 0x3E80 )
		return -1;

	writeOffset = 4;
	headerOffset = writeOffset;
	if ( *(int *)( state + 0x812C ) > 0 )
		writeOffset += 0x10;
	baseOffset = writeOffset;

	memcpy( state + writeOffset + 8, data, length );
	writeOffset += length;

	if ( *(int *)( state + 0x81B0 ) > 0 )
	{
		remainder = ( *(int *)( state + 0x81B0 )
			- ( length % *(int *)( state + 0x81B0 ) ) )
			% *(int *)( state + 0x81B0 );
	}
	else
		remainder = 0;
	padding = remainder;

	memset( state + writeOffset + 8, 0, padding );
	writeOffset += padding;

	if ( *(int *)( state + 0x812C ) > 0 )
	{
		uSeqn[ 0 ] = (unsigned char)( ( *(unsigned int *)( state + 0x4008 ) >> 24 ) & 0xff );
		uSeqn[ 1 ] = (unsigned char)( ( *(unsigned int *)( state + 0x4008 ) >> 16 ) & 0xff );
		uSeqn[ 2 ] = (unsigned char)( ( *(unsigned int *)( state + 0x4008 ) >> 8 ) & 0xff );
		uSeqn[ 3 ] = (unsigned char)( *(unsigned int *)( state + 0x4008 ) & 0xff );

		CryptMD5Init( MD5Context );
		CryptMD5Update( MD5Context, state + 0x8130,
			*(int *)( state + 0x812C ) );
		CryptMD5Update( MD5Context, state + baseOffset + 8,
			writeOffset - baseOffset );
		CryptMD5Update( MD5Context, uSeqn, 4 );
		CryptMD5Final( MD5Context, (char *)( state + headerOffset + 8 ), 0x10 );
	}

	payloadLength = writeOffset - headerOffset;
	if ( *(int *)( state + 0x812C ) > 0 )
	{
		CryptArc4Apply( state + 0x87BE, state + headerOffset + 8,
			payloadLength );
	}
	if ( padding > 0 )
	{
		headerOffset--;
		state[ headerOffset + 8 ] = (unsigned char)( padding & 0xff );
	}
	headerOffset--;
	state[ headerOffset + 8 ] = (unsigned char)( payloadLength & 0xff );
	headerOffset--;
	state[ headerOffset + 8 ] =
		(unsigned char)( ( payloadLength >> 8 ) & 0xff );
	if ( padding == 0 )
	{
		state[ headerOffset + 8 ] |= 0x80;
	}

	*(int *)state = headerOffset;
	*(int *)( state + 4 ) = writeOffset;
	*(unsigned int *)( state + 0x4008 ) += 1;
	return 0;
}

int ProtoSSLSend( struct Rva0080B000Comm *comm, const char *data, int length )
{
	int result;
	struct Rva0080D980Backend *backend;

	result = -1;
	backend = (struct Rva0080D980Backend *)comm->m_backend;
	if ( length < 0 )
	{
		length = strlen( data );
	}
	if ( length > 16000 )
	{
		length = 16000;
	}

	if ( comm->m_addressLength == 0x10 )
	{
		result = 0;
		if ( backend->m_field04 == 0 )
		{
			result = _SendPacket( comm, data, length );
			if ( result >= 0 )
			{
				result = length;
			}
		}
	}

	if ( comm->m_addressLength == 0x14 )
	{
		result = SocketSendto( comm->m_socket, data, length, 0, 0, 0 );
	}
	return result;
}

/* ---- 0x0080C6F0 _RecvPacket, 0x0080DA50 ProtoSSLRecv, 0x0080DBF0 ProtoSSLStat ---- */

int SocketRecvfrom(void *socket, char *buffer, int length, int flags,
	void *from, int *fromLength);
int SocketInfo(void *socket, int selector, void *buffer, int bufferSize);

/* 0x0080C6F0 builds the next received packet from the framed input ring.
 * ProtoSSLRecv is the matched caller: it invokes this helper when the ring is
 * drained and then consumes the returned packet pointer.  The backend fields
 * are the same state words used by that reader and by the Y2 comm pump. */
unsigned char *_RecvPacket(unsigned char *object)
{
	int length;
	unsigned char MD5Context[ 0x54 ];
	unsigned char uSeqn[ 4 ];
	unsigned char MD5Data[ 0x10 ];
	unsigned char *state;
	unsigned char *packet;

	state = *(unsigned char **)(object + 0x120);
	packet = state + 0x4018;
	packet = packet + ( packet[ 0 ] <= 0x7F ? 3 : 2 );
	length = (int)( state + 0x4018 + *(int *)(state + 0x4010) - packet );

	if( *(int *)(state + 0x80A8) > 0 )
	{
		CryptArc4Apply( state + 0x86BC, packet, length );

		uSeqn[ 0 ] = (unsigned char)( *(unsigned int *)(state + 0x8018) >> 24 );
		uSeqn[ 1 ] = (unsigned char)( *(unsigned int *)(state + 0x8018) >> 16 );
		uSeqn[ 2 ] = (unsigned char)( *(unsigned int *)(state + 0x8018) >> 8 );
		uSeqn[ 3 ] = (unsigned char)*(unsigned int *)(state + 0x8018);

		CryptMD5Init( MD5Context );
		CryptMD5Update( MD5Context, state + 0x80AC,
			*(int *)(state + 0x80A8) );
		CryptMD5Update( MD5Context, packet + 0x10, length - 0x10 );
		CryptMD5Update( MD5Context, uSeqn, 4 );
		CryptMD5Final( MD5Context, (char *)MD5Data, 0x10 );

		if( memcmp( MD5Data, packet, 0x10 ) != 0 )
			packet = 0;
		else
		{
			packet = packet + 0x10;
			*(int *)(state + 0x4010) = length - 0x10;
			*(int *)(state + 0x400C) = *(int *)(state + 0x4010);
		}
	}

	*(unsigned int *)(state + 0x8018) =
		*(unsigned int *)(state + 0x8018) + 1;

	return packet;
}

int ProtoSSLRecv(unsigned char *object, char *output, int length)
{
	int result;
	unsigned char *state;

	result = -1;
	state = *(unsigned char **)(object + 0x120);
	if (*(int *)(object + 0x118) == 0x10)
	{
		result = 0;
		if (*(void **)(state + 0x801C) == 0)
		{
			if (*(int *)(state + 0x400C) == *(int *)(state + 0x4010))
			{
				if (*(int *)(state + 0x4010) > 4)
				{
					*(int *)(state + 0x4014) = 0;
					*(unsigned char **)(state + 0x801C) = _RecvPacket(object);
				}
				else if (*(int *)(object + 0x11C) != 0)
					result = -1;
			}
		}
		if (*(void **)(state + 0x801C) != 0)
		{
			result = *(int *)(state + 0x4010) - *(int *)(state + 0x4014);
			if (length < result)
				result = length;
			memcpy(output, *(unsigned char **)(state + 0x801C)
				+ *(int *)(state + 0x4014), result);
			*(int *)(state + 0x4014) += result;
			if (*(int *)(state + 0x4014) >= *(int *)(state + 0x4010))
			{
				*(int *)(state + 0x4010) = 0;
				*(int *)(state + 0x400C) = 0;
				*(void **)(state + 0x801C) = 0;
			}
		}
	}
	if (*(int *)(object + 0x118) == 0x14)
		result = SocketRecvfrom(*(void **)object, output, length, 0, 0, 0);
	if (result > 0 && result < length)
		output[result] = 0;
	return result;
}

int ProtoSSLStat(unsigned char *object, int selector, void *buffer,
	int bufferSize)
{
	int result;

	result = -1;
	if (*(void **)object != 0)
	{
		result = SocketInfo(*(void **)object, selector, buffer, bufferSize);
		if (selector == 'stat' && *(int *)(object + 0x118) == 1)
			result = 0;
		if (selector == 'stat' && result > 0
			&& *(int *)(object + 0x118) != 0x14
			&& *(int *)(object + 0x118) != 0x10)
			result = 0;
	}
	return result;
}


/* ---- 0x0080C960 _ParseCertificate ---- */

/* BFME-era DirtySock ProtoSSL certificate parser and verifier. */

typedef unsigned char uint8_t;

enum
{
	ASN_TYPE_INTEGER = 0x02,
	ASN_TYPE_BITSTRING = 0x03,
	ASN_TYPE_OBJECT = 0x06,
	ASN_TYPE_SEQN = 0x10,
	ASN_TYPE_SET = 0x11,
	ASN_TYPE_PRINTSTR = 0x13,
	ASN_TYPE_T61 = 0x14,
	ASN_TYPE_UTCTIME = 0x17,
	ASN_CONSTRUCT = 0x20,
	ASN_OBJ_NONE = 0,
	ASN_OBJ_COUNTRY = 1,
	ASN_OBJ_STATE = 2,
	ASN_OBJ_CITY = 3,
	ASN_OBJ_ORGANIZATION = 4,
	ASN_OBJ_UNIT = 5,
	ASN_OBJ_COMMON = 6,
	ASN_OBJ_RSA_PKCS_KEY = 7,
	ASN_OBJ_RSA_PKCS_MD5 = 8,
	ASN_OBJ_RSA_PKCS_SHA1 = 9
};

struct ProtoSSLCertIdent
{
	char country[32];
	char state[32];
	char city[32];
	char organization[32];
	char unit[32];
	char common[32];
};

struct X509Certificate
{
	int unused00;
	struct ProtoSSLCertIdent issuer;
	struct ProtoSSLCertIdent subject;
	char goodFrom[32];
	char goodTill[32];
	int serialSize;
	uint8_t serialData[32];
	int sigType;
	int sigSize;
	uint8_t sigData[128];
	int keyType;
	uint8_t unused274[64];
	int keyDataSize;
	uint8_t keyData[256];
	int keyModSize;
	uint8_t keyModData[128];
	int unused43c;
	int keyExpSize;
	uint8_t keyExpData[129];
};

struct ProtoSSLCACert
{
	const char *country;
	const char *state;
	const char *city;
	const char *organization;
	const char *unit;
	const char *common;
	const uint8_t *keyModData;
	int keyModSize;
	uint8_t keyExpData[4];
};

extern struct ProtoSSLCACert g_Rva0112CB48[];

const uint8_t *_ParseHeader(const uint8_t *, const uint8_t *, int *, int *);
int _ParseObject(const void *, int);
void _ParseString(const char *, int, char *, int);
void Rva0080D590(const uint8_t *, int, char *);
void Rva0080D620(const uint8_t *, int, uint8_t *);
void Rva0080D6C0(struct ProtoSSLCACert *, const void *, int, void *, int);
void NetPrintfCode(const char *, ...);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int memcmp(const void *, const void *, unsigned int);
int strcmp(const char *, const char *);

int _ParseCertificate(void *state, struct X509Certificate *cert,
	const uint8_t *data, int size)
{
	int iType;
	int objectType;
	const uint8_t *infoSkip;
	const uint8_t *sigSkip;
	const uint8_t *issuerSkip;
	const uint8_t *subjectSkip;
	const uint8_t *keySkip;
	const uint8_t *infoData;
	const uint8_t *last = data + size;
	int infoSize;
	int hashSize;
	uint8_t strHash[20];
	uint8_t strSigHash[20];
	struct ProtoSSLCACert *ca;

	memset(cert, 0, sizeof(*cert));
	data = _ParseHeader(data, last, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_SEQN + ASN_CONSTRUCT)
		return -1;

	infoData = data;
	data = _ParseHeader(data, last, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_SEQN + ASN_CONSTRUCT)
		return -2;
	infoSize = size + 4;
	infoSkip = data + size;

	if (*data != ASN_TYPE_INTEGER)
	{
		data = _ParseHeader(data, last, 0, &size);
		if (data == 0)
			return -3;
		data += size;
	}

	data = _ParseHeader(data, infoSkip, &iType, &size);
	if (data == 0 || size < 0 || (unsigned int)size > sizeof(cert->serialData))
		return -4;
	cert->serialSize = size;
	memcpy(cert->serialData, data, size);
	data += size;

	data = _ParseHeader(data, infoSkip, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_SEQN + ASN_CONSTRUCT)
		return -5;
	sigSkip = data + size;
	data = _ParseHeader(data, infoSkip, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_OBJECT)
		return -6;
	cert->sigType = _ParseObject(data, size);
	if (cert->sigType == ASN_OBJ_NONE)
	{
		NetPrintfCode("ProtoSSL: unsupported signature algorithm\n");
		return -7;
	}
	data += size;

	data = _ParseHeader(sigSkip, infoSkip, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_SEQN + ASN_CONSTRUCT)
		return -8;
	issuerSkip = data + size;
	objectType = 0;
	while ((data = _ParseHeader(data, issuerSkip, &iType, &size)) != 0)
	{
		if (iType != ASN_TYPE_SEQN + ASN_CONSTRUCT && iType != ASN_TYPE_SET + ASN_CONSTRUCT)
		{
			if (iType == ASN_TYPE_OBJECT)
				objectType = _ParseObject(data, size);
			if (iType == ASN_TYPE_PRINTSTR || iType == ASN_TYPE_T61)
			{
				if (objectType == ASN_OBJ_COUNTRY) _ParseString((const char *)data, size, cert->issuer.country, 32);
				if (objectType == ASN_OBJ_STATE) _ParseString((const char *)data, size, cert->issuer.state, 32);
				if (objectType == ASN_OBJ_CITY) _ParseString((const char *)data, size, cert->issuer.city, 32);
				if (objectType == ASN_OBJ_ORGANIZATION) _ParseString((const char *)data, size, cert->issuer.organization, 32);
				if (objectType == ASN_OBJ_UNIT) _ParseString((const char *)data, size, cert->issuer.unit, 32);
				if (objectType == ASN_OBJ_COMMON) _ParseString((const char *)data, size, cert->issuer.common, 32);
				objectType = 0;
			}
			data += size;
		}
	}

	data = _ParseHeader(issuerSkip, last, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_SEQN + ASN_CONSTRUCT)
		return -9;
	data = _ParseHeader(data, last, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_UTCTIME)
		return -10;
	_ParseString((const char *)data, size, cert->goodFrom, 32);
	data += size;
	data = _ParseHeader(data, last, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_UTCTIME)
		return -11;
	_ParseString((const char *)data, size, cert->goodTill, 32);
	data += size;

	data = _ParseHeader(data, last, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_SEQN + ASN_CONSTRUCT)
		return -12;
	subjectSkip = data + size;
	objectType = 0;
	while ((data = _ParseHeader(data, subjectSkip, &iType, &size)) != 0)
	{
		if (iType != ASN_TYPE_SEQN + ASN_CONSTRUCT && iType != ASN_TYPE_SET + ASN_CONSTRUCT)
		{
			if (iType == ASN_TYPE_OBJECT)
				objectType = _ParseObject(data, size);
			if (iType == ASN_TYPE_PRINTSTR || iType == ASN_TYPE_T61)
			{
				if (objectType == ASN_OBJ_COUNTRY) _ParseString((const char *)data, size, cert->subject.country, 32);
				if (objectType == ASN_OBJ_STATE) _ParseString((const char *)data, size, cert->subject.state, 32);
				if (objectType == ASN_OBJ_CITY) _ParseString((const char *)data, size, cert->subject.city, 32);
				if (objectType == ASN_OBJ_ORGANIZATION) _ParseString((const char *)data, size, cert->subject.organization, 32);
				if (objectType == ASN_OBJ_UNIT) _ParseString((const char *)data, size, cert->subject.unit, 32);
				if (objectType == ASN_OBJ_COMMON) _ParseString((const char *)data, size, cert->subject.common, 32);
				objectType = 0;
			}
			data += size;
		}
	}

	data = _ParseHeader(subjectSkip, last, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_SEQN + ASN_CONSTRUCT)
		return -13;
	data = _ParseHeader(data, last, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_SEQN + ASN_CONSTRUCT)
		return -14;
	keySkip = data + size;
	data = _ParseHeader(data, keySkip, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_OBJECT)
		return -15;
	cert->keyType = _ParseObject(data, size);
	data = _ParseHeader(keySkip, last, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_BITSTRING || size < 1 || (unsigned int)size > 256)
		return -16;
	cert->keyDataSize = size - 1;
	memcpy(cert->keyData, data + 1, size - 1);
	data += size;

	data = _ParseHeader(infoSkip, sigSkip, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_SEQN + ASN_CONSTRUCT)
		return -18;
	sigSkip = data + size;
	data = _ParseHeader(data, sigSkip, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_OBJECT)
		return -19;
	cert->sigType = _ParseObject(data, size);
	data = _ParseHeader(sigSkip, last, &iType, &size);
	if (data == 0 || iType != ASN_TYPE_BITSTRING || size - 1 < 0 || (unsigned int)(size - 1) > 128)
		return -20;
	cert->sigSize = size - 1;
	memcpy(cert->sigData, data + 1, size - 1);
	data += size;

	if (cert->keyType == ASN_OBJ_RSA_PKCS_KEY)
	{
		data = _ParseHeader(cert->keyData, cert->keyData + cert->keyDataSize, &iType, &size);
		if (data == 0 || iType != ASN_TYPE_SEQN + ASN_CONSTRUCT)
			return -21;
		data = _ParseHeader(data, cert->keyData + cert->keyDataSize, &iType, &size);
		if (data == 0 || iType != ASN_TYPE_INTEGER || size < 4 || (unsigned int)size > 129)
			return -22;
		if (*data == 0)
		{
			cert->keyModSize = size - 1;
			memcpy(cert->keyModData, data + 1, size - 1);
		}
		else
		{
			cert->keyModSize = size;
			memcpy(cert->keyModData, data, size);
		}
		data += size;
		data = _ParseHeader(data, cert->keyData + cert->keyDataSize, &iType, &size);
		if (data == 0 || iType != ASN_TYPE_INTEGER || size < 1 || (unsigned int)size > 129)
			return -23;
		if (*data == 0)
		{
			cert->keyExpSize = size - 1;
			memcpy(cert->keyExpData, data + 1, size - 1);
		}
		else
		{
			cert->keyExpSize = size;
			memcpy(cert->keyExpData, data, size);
		}
		data += size;
	}

	if (strcmp((const char *)state + 8, cert->subject.common) != 0)
	{
		NetPrintfCode("ProtoSSL: subject mismatch %s != %s\n",
			(const char *)state + 8, cert->subject.common);
		return -24;
	}

	for (ca = g_Rva0112CB48; ca->country != 0; ca++)
	{
		if (strcmp(ca->country, cert->issuer.country) == 0 &&
			strcmp(ca->state, cert->issuer.state) == 0 &&
			strcmp(ca->city, cert->issuer.city) == 0 &&
			strcmp(ca->organization, cert->issuer.organization) == 0 &&
			strcmp(ca->common, cert->issuer.common) == 0)
			break;
	}
	if (ca->country == 0)
		return -25;
	if (ca->keyModSize != cert->sigSize)
	{
		NetPrintfCode("ProtoSSL: modulus size mismatch\n");
		return -26;
	}

	switch (cert->sigType)
	{
	case ASN_OBJ_RSA_PKCS_MD5:
		Rva0080D590(infoData, infoSize, (char *)strHash);
		hashSize = 16;
		break;
	case ASN_OBJ_RSA_PKCS_SHA1:
		Rva0080D620(infoData, infoSize, strHash);
		hashSize = 20;
		break;
	default:
		NetPrintfCode("ProtoSSL: unknown signature algorithm, should never get here\n");
		hashSize = 0;
	}

	Rva0080D6C0(ca, cert->sigData, cert->sigSize, strSigHash, hashSize);
	if (memcmp(strHash, strSigHash, hashSize) != 0)
	{
		NetPrintfCode("ProtoSSL: signature hash mismatch\n");
		return -27;
	}
	return 0;
}

/* Address-derived aggregate views of the retail CA backing bytes.
 * These names do not claim the original vendor array identities. */
const uint8_t g_Rva0112C9C8[384] =
{ 
	0x9f, 0x50, 0x24, 0x61, 0xed, 0xbb, 0xc5, 0x6a, 0x2d, 0x17, 0x67, 0x34, 0x6c, 0x9b, 0x59, 0xa1,
	0x2a, 0x24, 0xb4, 0x71, 0x58, 0x54, 0xc0, 0x30, 0x57, 0x9d, 0x05, 0x78, 0x14, 0x83, 0x3b, 0xa8,
	0x9c, 0x6c, 0x7a, 0x06, 0x31, 0x79, 0x3e, 0xd4, 0x9f, 0xac, 0x77, 0x0e, 0x6a, 0x43, 0x98, 0x66,
	0x75, 0xdb, 0x75, 0xe4, 0x49, 0x86, 0x3e, 0xb1, 0x62, 0x53, 0x52, 0xe7, 0xd4, 0xaa, 0x8c, 0x8d,
	0x66, 0x76, 0xb9, 0x0b, 0x1b, 0x20, 0x11, 0x33, 0x04, 0x4b, 0xd0, 0xff, 0xf0, 0x62, 0x4b, 0x50,
	0x4d, 0x3e, 0xb6, 0x17, 0x49, 0x7c, 0xd8, 0xf3, 0x9f, 0x3d, 0x95, 0x30, 0xdd, 0x6d, 0x77, 0xb0,
	0x2d, 0x37, 0xf4, 0xe4, 0xfd, 0xcd, 0x5b, 0x76, 0x94, 0xf5, 0x04, 0xf7, 0x86, 0x2f, 0xbb, 0x03,
	0x7c, 0xcc, 0x2a, 0x09, 0xce, 0x23, 0xa7, 0x3f, 0x97, 0x00, 0x55, 0xd5, 0xa0, 0x1e, 0xc5, 0xc5,
	0x92, 0x75, 0xa1, 0x5b, 0x08, 0x02, 0x40, 0xb8, 0x9b, 0x40, 0x2f, 0xd5, 0x9c, 0x71, 0xc4, 0x51,
	0x58, 0x71, 0xd8, 0xf0, 0x2d, 0x93, 0x7f, 0xd3, 0x0c, 0x8b, 0x1c, 0x7d, 0xf9, 0x2a, 0x04, 0x86,
	0xf1, 0x90, 0xd1, 0x31, 0x0a, 0xcb, 0xd8, 0xd4, 0x14, 0x12, 0x90, 0x3b, 0x35, 0x6a, 0x06, 0x51,
	0x49, 0x4c, 0xc5, 0x75, 0xee, 0x0a, 0x46, 0x29, 0x80, 0xf0, 0xd5, 0x3a, 0x51, 0xba, 0x5d, 0x6a,
	0x19, 0x37, 0x33, 0x43, 0x68, 0x25, 0x2d, 0xfe, 0xdf, 0x95, 0x26, 0x36, 0x7c, 0x43, 0x64, 0xf1,
	0x56, 0x17, 0x0e, 0xf1, 0x67, 0xd5, 0x69, 0x54, 0x20, 0xfb, 0x3a, 0x55, 0x93, 0x5d, 0xd4, 0x97,
	0xbc, 0x3a, 0xd5, 0x8f, 0xd2, 0x44, 0xc5, 0x9a, 0xff, 0xcd, 0x0c, 0x31, 0xdb, 0x9d, 0x94, 0x7c,
	0xa6, 0x66, 0x66, 0xfb, 0x4b, 0xa7, 0x5e, 0xf8, 0x64, 0x4e, 0x28, 0xb1, 0xa6, 0xb8, 0x73, 0x95,
	0x92, 0xce, 0x7a, 0xc1, 0xae, 0x83, 0x3e, 0x5a, 0xaa, 0x89, 0x83, 0x57, 0xac, 0x25, 0x01, 0x76,
	0x0c, 0xad, 0xae, 0x8e, 0x2c, 0x37, 0xce, 0xeb, 0x35, 0x78, 0x64, 0x54, 0x03, 0xe5, 0x84, 0x40,
	0x51, 0xc9, 0xbf, 0x8f, 0x08, 0xe2, 0x8a, 0x82, 0x08, 0xd2, 0x16, 0x86, 0x37, 0x55, 0xe9, 0xb1,
	0x21, 0x02, 0xad, 0x76, 0x68, 0x81, 0x9a, 0x05, 0xa2, 0x4b, 0xc9, 0x4b, 0x25, 0x66, 0x22, 0x56,
	0x6c, 0x88, 0x07, 0x8f, 0xf7, 0x81, 0x59, 0x6d, 0x84, 0x07, 0x65, 0x70, 0x13, 0x71, 0x76, 0x3e,
	0x9b, 0x77, 0x4c, 0xe3, 0x50, 0x89, 0x56, 0x98, 0x48, 0xb9, 0x1d, 0xa7, 0x29, 0x1a, 0x13, 0x2e,
	0x4a, 0x11, 0x59, 0x9c, 0x1e, 0x15, 0xd5, 0x49, 0x54, 0x2c, 0x73, 0x3a, 0x69, 0x82, 0xb1, 0x97,
	0x39, 0x9c, 0x6d, 0x70, 0x67, 0x48, 0xe5, 0xdd, 0x2d, 0xd6, 0xc8, 0x1e, 0x7b, 0x00, 0x00, 0x00
};
const char g_Rva012C4414[282] =
{ 
	0x55, 0x53, 0x00, 0x00, 0x43, 0x61, 0x6c, 0x69, 0x66, 0x6f, 0x72, 0x6e, 0x69, 0x61, 0x00, 0x00,
	0x52, 0x65, 0x64, 0x77, 0x6f, 0x6f, 0x64, 0x20, 0x43, 0x69, 0x74, 0x79, 0x00, 0x00, 0x00, 0x00,
	0x45, 0x6c, 0x65, 0x63, 0x74, 0x72, 0x6f, 0x6e, 0x69, 0x63, 0x20, 0x41, 0x72, 0x74, 0x73, 0x2c,
	0x20, 0x49, 0x6e, 0x63, 0x2e, 0x00, 0x00, 0x00, 0x4f, 0x6e, 0x6c, 0x69, 0x6e, 0x65, 0x20, 0x54,
	0x65, 0x63, 0x68, 0x6e, 0x6f, 0x6c, 0x6f, 0x67, 0x79, 0x20, 0x47, 0x72, 0x6f, 0x75, 0x70, 0x00,
	0x4f, 0x54, 0x47, 0x33, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66, 0x69, 0x63, 0x61, 0x74, 0x65,
	0x20, 0x41, 0x75, 0x74, 0x68, 0x6f, 0x72, 0x69, 0x74, 0x79, 0x00, 0x00, 0x55, 0x53, 0x00, 0x00,
	0x52, 0x53, 0x41, 0x20, 0x44, 0x61, 0x74, 0x61, 0x20, 0x53, 0x65, 0x63, 0x75, 0x72, 0x69, 0x74,
	0x79, 0x2c, 0x20, 0x49, 0x6e, 0x63, 0x2e, 0x00, 0x53, 0x65, 0x63, 0x75, 0x72, 0x65, 0x20, 0x53,
	0x65, 0x72, 0x76, 0x65, 0x72, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66, 0x69, 0x63, 0x61, 0x74,
	0x69, 0x6f, 0x6e, 0x20, 0x41, 0x75, 0x74, 0x68, 0x6f, 0x72, 0x69, 0x74, 0x79, 0x00, 0x00, 0x00,
	0x55, 0x53, 0x00, 0x00, 0x43, 0x61, 0x6c, 0x69, 0x66, 0x6f, 0x72, 0x6e, 0x69, 0x61, 0x00, 0x00,
	0x52, 0x65, 0x64, 0x77, 0x6f, 0x6f, 0x64, 0x20, 0x43, 0x69, 0x74, 0x79, 0x00, 0x00, 0x00, 0x00,
	0x45, 0x6c, 0x65, 0x63, 0x74, 0x72, 0x6f, 0x6e, 0x69, 0x63, 0x20, 0x41, 0x72, 0x74, 0x73, 0x2c,
	0x20, 0x49, 0x6e, 0x63, 0x2e, 0x00, 0x00, 0x00, 0x4f, 0x6e, 0x6c, 0x69, 0x6e, 0x65, 0x20, 0x54,
	0x65, 0x63, 0x68, 0x6e, 0x6f, 0x6c, 0x6f, 0x67, 0x79, 0x20, 0x47, 0x72, 0x6f, 0x75, 0x70, 0x00,
	0x4f, 0x54, 0x47, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 0x66, 0x69, 0x63, 0x61, 0x74, 0x65, 0x20,
	0x41, 0x75, 0x74, 0x68, 0x6f, 0x72, 0x69, 0x74, 0x79, 0x00
};
const char g_Rva0130ACE4[3] =
{ 
	0x00, 0x00, 0x00
};

/* Three 36-byte records followed by the retail zero sentinel. */
struct ProtoSSLCACert g_Rva0112CB48[4] =
{
	{ g_Rva012C4414 + 0, g_Rva012C4414 + 4, g_Rva012C4414 + 16, g_Rva012C4414 + 32, g_Rva012C4414 + 56, g_Rva012C4414 + 80, g_Rva0112C9C8 + 128, 128, { 0x00, 0x00, 0x00, 0x03 } },
	{ g_Rva012C4414 + 108, g_Rva0130ACE4 + 0, g_Rva0130ACE4 + 1, g_Rva012C4414 + 112, g_Rva012C4414 + 136, g_Rva0130ACE4 + 2, g_Rva0112C9C8 + 256, 125, { 0x00, 0x01, 0x00, 0x01 } },
	{ g_Rva012C4414 + 176, g_Rva012C4414 + 180, g_Rva012C4414 + 192, g_Rva012C4414 + 208, g_Rva012C4414 + 232, g_Rva012C4414 + 256, g_Rva0112C9C8 + 0, 128, { 0x00, 0x01, 0x00, 0x01 } },
	{ 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 0, 0 } }
};

/* ---- 0x0080D590, 0x0080D620, 0x0080D6C0 one-shot digest and RSA helpers ---- */

/* EA DirtySock -- one-shot MD5 and SHA-1 wrappers.  Retail names the locals
 * MD5 and Sha1 (from the /GZ frame descriptors at 0x0080D590 and 0x0080D620).
 * Init/update/finish live in Y4CommDigest.c and Y4CommSha1.c; this TU only
 * stacks a context, feeds it, and writes the digest. */

struct CryptMD5T
{
	unsigned int m_count;
	unsigned int m_state[ 4 ];
	unsigned char m_block[ 0x40 ];
};

void CryptMD5Init( struct CryptMD5T *context );
void CryptMD5Update( struct CryptMD5T *context,
	const unsigned char *data, int length );
void CryptMD5Final( struct CryptMD5T *context, char *out, int outSize );

void Rva0080D590( const unsigned char *data, int length, char *digest )
{
	struct CryptMD5T MD5;

	CryptMD5Init( &MD5 );
	CryptMD5Update( &MD5, data, length );
	CryptMD5Final( &MD5, digest, 0x10 );
}

struct Rva008111D0Context
{
	unsigned int m_count;
	unsigned int m_fill;
	unsigned int m_state[ 5 ];
	unsigned char m_block[ 0x40 ];
};

void CryptSha1Init( struct Rva008111D0Context *context );
void CryptSha1Update( struct Rva008111D0Context *context,
	const unsigned char *data, int length );
void CryptSha1Final( struct Rva008111D0Context *context, unsigned char *out,
	unsigned int size );

void Rva0080D620( const unsigned char *data, int length, unsigned char *digest )
{
	struct Rva008111D0Context Sha1;

	CryptSha1Init( &Sha1 );
	CryptSha1Update( &Sha1, data, length );
	CryptSha1Final( &Sha1, digest, 0x14 );
}

void *memcpy( void *dest, const void *src, unsigned int count );

void CryptRSAInit( unsigned char *state, const void *first, int firstLength,
	const void *second, int secondLength );
void CryptRSAInitSignature( void *dest, const void *src, int length );
void CryptRSAEncrypt( unsigned char *state );

struct Rva0080D6C0Owner
{
	char m_gap[ 0x18 ];
	void *m_first;
	int m_firstLength;
	char m_second[ 4 ];
};

void Rva0080D6C0( struct Rva0080D6C0Owner *object, const void *data,
	int length, void *dest, int destLength )
{
	unsigned char RSA[ 0x518 ];
	int iOffset;

	iOffset = ( length & ~1 ) - destLength;
	CryptRSAInit( RSA, object->m_first, object->m_firstLength,
		object->m_second, 4 );
	CryptRSAInitSignature( RSA, data, length );
	CryptRSAEncrypt( RSA );
	memcpy( dest, RSA + iOffset, destLength );
}

/* ---- 0x0080D7A0 _ParseHeader, 0x0080D930 _ParseString ---- */

void _ParseString( const char *source, int sourceLength,
	char *destination, int destinationLength )
{
	for ( ; sourceLength > 0 && destinationLength > 1;
		sourceLength--, destinationLength-- )
	{
		*destination = *source;
		destination++;
		source++;
	}

	if ( destinationLength > 0 )
	{
		*destination = 0;
	}
}

const unsigned char *_ParseHeader( const unsigned char *cursor,
	const unsigned char *end, int *firstByte, int *valueOut )
{
	int byteCount;
	unsigned int value;

	if ( valueOut != 0 )
	{
		*valueOut = 0;
	}
	if ( firstByte != 0 )
	{
		*firstByte = 0;
	}
	if ( cursor == 0 )
	{
		return 0;
	}
	if ( cursor == end )
	{
		return 0;
	}

	if ( firstByte != 0 )
	{
		*firstByte = *cursor;
	}
	cursor++;
	if ( cursor == end )
	{
		return 0;
	}

	value = *cursor;
	cursor++;
	if ( value > 0x7F )
	{
		byteCount = value & 0x7F;
		value = 0;
		for ( ; byteCount > 0; byteCount-- )
		{
			if ( cursor == end )
			{
				return 0;
			}
			value = ( value << 8 ) | *cursor;
			cursor++;
		}
	}

	if ( valueOut != 0 )
	{
		*valueOut = value;
	}
	return cursor;
}

/* ---- 0x0080D890 _ParseObject ---- */

int memcmp( const void *first, const void *second, unsigned int count );

struct Rva0080D890Entry
{
	int m_value;
	int m_length;
	unsigned char m_bytes[ 0x10 ];
};

/* Retail 0x0112C8D0: nine {value, length, bytes} rows and a zero terminator.
   The byte prefixes are DER object identifiers (2.5.4.6/7/8/10/11/3 and
   1.2.840.113549.1.1.1/4/5); the reader above walks to the zero value. */
struct Rva0080D890Entry g_Rva0112C8D0[ 10 ] =
{
	{ 1, 3, { 0x55, 0x04, 0x06 } },
	{ 3, 3, { 0x55, 0x04, 0x07 } },
	{ 2, 3, { 0x55, 0x04, 0x08 } },
	{ 4, 3, { 0x55, 0x04, 0x0a } },
	{ 5, 3, { 0x55, 0x04, 0x0b } },
	{ 6, 3, { 0x55, 0x04, 0x03 } },
	{ 7, 9, { 0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x01, 0x01 } },
	{ 8, 9, { 0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x01, 0x04 } },
	{ 9, 9, { 0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x01, 0x05 } },
	{ 0, 0, { 0 } }
};

int _ParseObject( const void *bytes, int length )
{
	int result;
	int index;

	result = 0;
	index = 0;
	for ( ; g_Rva0112C8D0[ index ].m_value != 0; index++ )
	{
		if ( length >= g_Rva0112C8D0[ index ].m_length
			&& memcmp( bytes, g_Rva0112C8D0[ index ].m_bytes,
				g_Rva0112C8D0[ index ].m_length ) == 0 )
		{
			result = g_Rva0112C8D0[ index ].m_value;
			break;
		}
	}

	return result;
}

/* Retail 0x0112A110: 256-byte hex-digit value table read by Y4CivilTime.c's
   text-to-value reader (index = character; '0'-'9' -> 0-9, 'A'-'F' and
   'a'-'f' -> 10-15, everything else 0). Address-derived name. */
const unsigned char g_Rva0112A110Hex[ 256 ] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0,
	0, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 10, 11, 12, 13, 14, 15
};

/* Retail 0x0112A530: days per month, leap-year row first then common year;
   Y4CivilTime.c picks the row with ( yearDays & 1 ) * 12. Address-derived name. */
const int g_Rva0112A530MonthDays[ 24 ] =
{
	31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31,
	31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};

/* Retail VA 0x0112A010: byte-indexed lookup shared by the text readers. */
const unsigned char g_Rva0112A010HexHigh[ 256 ] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 16, 32, 48, 64, 80, 96, 112, 128, 144, 0, 0, 0, 0, 0, 0,
	0, 160, 176, 192, 208, 224, 240, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 160, 176, 192, 208, 224, 240, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

/* Retail VA 0x0112A210: byte-indexed lookup shared by the text readers. */
const char g_Rva0112A210Fold[ 256 ] =
{
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
	16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
	32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
	48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63,
	64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
	80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95,
	96, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
	80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 123, 124, 125, 126, 127,
	-128, -127, -126, -125, -124, -123, -122, -121, -120, -119, -118, -117, -116, -115, -114, -113,
	-112, -111, -110, -109, -108, -107, -106, -105, -104, -103, -102, -101, -100, -99, -98, -97,
	-96, -95, -94, -93, -92, -91, -90, -89, -88, -87, -86, -85, -84, -83, -82, -81,
	-80, -79, -78, -77, -76, -75, -74, -73, -72, -71, -70, -69, -68, -67, -66, -65,
	-64, -63, -62, -61, -60, -59, -58, -57, -56, -55, -54, -53, -52, -51, -50, -49,
	-48, -47, -46, -45, -44, -43, -42, -41, -40, -39, -38, -37, -36, -35, -34, -33,
	-32, -31, -30, -29, -28, -27, -26, -25, -24, -23, -22, -21, -20, -19, -18, -17,
	-16, -15, -14, -13, -12, -11, -10, -9, -8, -7, -6, -5, -4, -3, -2, -1
};

/* Retail VA 0x0112A310: byte-indexed lookup shared by the text readers. */
const unsigned char g_Rva0112A310Class[ 256 ] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 1, 0, 0, 1, 0, 0,
	0, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
	80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 0, 0, 0, 0, 95,
	0, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79,
	80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

/* Retail writable tag separator and suffix, read by Rva007EC4D0. */
char g_Rva012C391CSeparator = '\n';
char g_Rva012C392CSuffix[ 5 ] = "~~=\n";

/* Retail default key for Rva007EF5B0's byte decoder. */
unsigned char g_Rva012C3950DefaultKey[ 3 ] = { 'G', 'S', 0 };

/* Retail loader-zero empty text, used when the formatter receives null. */
char g_Rva0130A5ACEmpty[ 1 ] = { 0 };
