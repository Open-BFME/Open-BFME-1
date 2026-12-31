#pragma once

extern "C" __declspec(dllimport) double __cdecl floor( double value );
extern "C" __declspec(dllimport) double __cdecl ceil( double value );

__forceinline int roundToInt( float value )
{
	long result;
	__asm
	{
		fld [value]
		fistp [result]
	}
	return result;
}
__forceinline float floorToFloat( float value ) { return (float)floor( (double)value ); }
__forceinline float ceilToFloat( float value ) { return (float)ceil( (double)value ); }
#define FLOOR_TO_INT( x ) roundToInt( floorToFloat( x ) )
#define CEIL_TO_INT( x ) roundToInt( ceilToFloat( x ) )

template <class T> bool FillCircle( int centerX, int centerY, int radius, T helper )
{
	int x = 0;
	int y = radius;
	int error = 2 - 2 * radius;
	int left = centerX;
	int right = centerX;
	for( ;; )
	{
		if( error + y > 0 )
		{
			if( y == 0 && radius == 1 )
			{
				++x;
				++right;
				--left;
			}
			if( !helper.HLine( left, right, centerY + y ) )
				return false;
			if( y == 0 )
				return true;
			if( !helper.HLine( left, right, centerY - y ) )
				return false;
			--y;
			error += 1 - 2 * y;
		}
		if( x > error )
		{
			++x;
			++right;
			--left;
			error += 2 * x + 1;
		}
	}
}
