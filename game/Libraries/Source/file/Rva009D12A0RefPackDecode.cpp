// cl: /DNDEBUG /MD /EHsc

// The file library's own RefPack decoder, retail 0x009D12A0 and 0x009D12E0, between ArchiveFile and
// Win32BIGFile. worldbuilder.exe has both at the same place (0x007B2160, 0x007B21A0), far from the
// Compression library's REF_size and REF_decode, but names no file for them.
//
// BFME's archive path carries the two-argument RefPack decoder directly in
// the library.  The shipped EAC REF_decode API has a different ABI (stdcall,
// three arguments, and a returned unpacked length), so this remains a
// helper of its own rather than changing that vendor implementation.

#include "../../../GameEngine/Include/Common/ScalarTypes.h"

// The unpacked size, from the header.
unsigned int bfmeReadYU(const unsigned char *data)
{
	unsigned int tag = ((unsigned int)data[0] << 8) | data[1];

	if (tag == 0x15FB)
	{
		unsigned int value = ((unsigned int)data[2] << 8) | data[3];

		value = (value << 8) | data[4];
		value = (value << 8) | data[5];

		return value;
	}

	return 0;
}

int refPackDecode(const UnsignedByte *compressedData,
                      UnsignedByte *destination)
{
    UnsignedByte *s;
    UnsignedByte *dest;
    UnsignedByte *ref;
    UnsignedByte first;
    UnsignedByte second;
    UnsignedByte third;
    UnsignedByte forth;
    unsigned int run;
    unsigned int type;
    int ulen;

    s = (UnsignedByte *)compressedData;
    dest = destination;
    ulen = 0L;

    if (s)
    {
        type = *s++;
        type = (type << 8) + *s++;

        if (type == 0x11fb)
        {
            s += 3;
        }

        ulen = *s++;
        ulen = (ulen << 8) + *s++;
        ulen = (ulen << 8) + *s++;

        if ((type == 0x15fb) || (type == 0x16fb))
        {
            ulen = (ulen << 8) + *s++;
        }

        for (;;)
        {
            first = *s++;
            if (!(first & 0x80))
            {
                second = *s++;
                run = first & 3;
                while (run--)
                {
                    *dest++ = *s++;
                }

                ref = dest - 1 - (((first & 0x60) << 3) + second);
                run = ((first & 0x1c) >> 2) + 3 - 1;
                do
                {
                    *dest++ = *ref++;
                } while (run--);
                continue;
            }

            if (!(first & 0x40))
            {
                second = *s++;
                third = *s++;
                run = second >> 6;
                while (run--)
                {
                    *dest++ = *s++;
                }

                ref = dest - 1 - (((second & 0x3f) << 8) + third);
                run = (first & 0x3f) + 4 - 1;
                do
                {
                    *dest++ = *ref++;
                } while (run--);
                continue;
            }

            if (!(first & 0x20))
            {
                second = *s++;
                third = *s++;
                forth = *s++;
                run = first & 3;
                while (run--)
                {
                    *dest++ = *s++;
                }

                ref = dest - 1 - (((first & 0x10) >> 4 << 16)
                               + (second << 8) + third);
                run = ((first & 0x0c) >> 2 << 8) + forth + 5 - 1;
                do
                {
                    *dest++ = *ref++;
                } while (run--);
                continue;
            }

            run = ((first & 0x1f) << 2) + 4;
            if (run <= 112)
            {
                while (run--)
                {
                    *dest++ = *s++;
                }
                continue;
            }

            run = first & 3;
            while (run--)
            {
                *dest++ = *s++;
            }
            break;
        }
    }

    return ulen;
}
