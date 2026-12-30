// cl: /DNDEBUG /MD /EHs-c-

extern "C" __declspec(dllimport) char * __cdecl strncpy(char *, const char *, unsigned int);

class Rva00884E10Class
{
public:
	char m_pad0[0x384];
	char m_str[1]; // or something

	int d_00884e10( char *dst, unsigned int maxLen );
};

int Rva00884E10Class::d_00884e10( char *dst, unsigned int maxLen )
{
	if ( !dst )
	{
		return 0x80004005;
	}

	strncpy( dst, m_str, maxLen );
	dst[maxLen - 1] = 0;
	return 0;
}

// CDownload's table holds the body above and the matched DownloadFile.
extern "C" void __identifier( "?DownloadFile@CDownload@@QAEJPBD00000_N@Z" )() throw( ... );

class __declspec( novtable ) CDownload
{
public:
	virtual long DownloadFile( const char *server, const char *username, const char *password,
		const char *file, const char *localfile, const char *regkey, bool tryresume );
	virtual long GetLastLocalFile( char *local_file, int maxlen );
};

// ?DownloadFile@CDownload@@UAEJPBD00000_N@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
long CDownload::DownloadFile( const char *server, const char *username, const char *password,
	const char *file, const char *localfile, const char *regkey, bool tryresume )
{
	union { void ( *symbol )(); long ( CDownload::*member )( const char *, const char *, const char *,
		const char *, const char *, const char *, bool ); } call;
	call.symbol = &__identifier( "?DownloadFile@CDownload@@QAEJPBD00000_N@Z" );
	return ( this->*call.member )( server, username, password, file, localfile, regkey, tryresume );
}

// ?GetLastLocalFile@CDownload@@UAEJPADH@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
long CDownload::GetLastLocalFile( char *local_file, int maxlen )
{
	union { int ( Rva00884E10Class::*body )( char *, unsigned int ); long ( CDownload::*member )( char *, int ); } call;
	call.body = &Rva00884E10Class::d_00884e10;
	return ( this->*call.member )( local_file, maxlen );
}
