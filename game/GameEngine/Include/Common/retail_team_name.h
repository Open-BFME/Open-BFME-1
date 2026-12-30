#ifndef RETAIL_TEAM_NAME_H
#define RETAIL_TEAM_NAME_H

// Include after Common/Team.h.
//
// The reference Team::getName reads the prototype at +0x08 and its name at
// +0x14. Retail 0x000EC5E0 reads them at +0x04 and +0x10, so calls go to the
// matched body instead of the reference inline.

extern "C" void __identifier( "?getName@Team@@QBEPAHXZ" )() throw( ... );

__forceinline const AsciiString &retailTeamName( const Team *team )
{
	union
	{
		void (*entry)();
		const AsciiString &(Team::*method)() const;
	} call;
	call.entry = &__identifier( "?getName@Team@@QBEPAHXZ" );
	return (team->*call.method)();
}

// The AI build queues and the sequential scripts read another string of the
// prototype, at +0x14.
__forceinline const AsciiString &retailTeamRva14Name( const Team *team )
{
	const char *proto = *(const char *const *)((const char *)team + 0x04);
	return proto ? *(const AsciiString *)(proto + 0x14) : AsciiString::TheEmptyString;
}

#endif
