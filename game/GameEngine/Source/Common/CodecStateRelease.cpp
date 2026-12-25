struct CodecState
{
	unsigned char m_unmodelled00[ 0x13c ];
	void *m_buffer;
	unsigned char m_unmodelled140[ 0x158 ];
	void *m_callback;
};

void releaseCodecMembers( CodecState *state );
void releaseCodecBuffer( void **buffer );
void releaseCodecCallback( void **callback );
void freeCodecMemory( void *memory );

// ?releaseCodecState@@YAXPAPAUCodecState@@@Z
void releaseCodecState( CodecState **state )
{
	if( *state )
	{
		releaseCodecMembers( *state );
		releaseCodecBuffer( &(*state)->m_buffer );
		releaseCodecCallback( &(*state)->m_callback );
	}
	freeCodecMemory( *state );
	*state = 0;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?freeCodecMemory@@YAXPAX@Z=?Rva009A5980@@YAXPAX@Z")
#pragma comment(linker, "/alternatename:?releaseCodecBuffer@@YAXPAPAX@Z=?Rva009A6EC0Release@@YAXPAPAX@Z")
#pragma comment(linker, "/alternatename:?releaseCodecCallback@@YAXPAPAX@Z=?bfmeGoBZB@@YAXPAUBfmeHolderBZB@@@Z")
#pragma comment(linker, "/alternatename:?releaseCodecMembers@@YAXPAUCodecState@@@Z=?bfmeFreeJT@@YAXPAVBfmeThingJT@@@Z")
