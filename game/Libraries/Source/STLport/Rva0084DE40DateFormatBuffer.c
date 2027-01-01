// cl: /O2 /MD
// Static output buffer of Rva0084DE40Tail (STLport 4.5.3 Win32 date picture to
// strftime converter, 0x0084DE40), which loads it at VA 0x0130C248.
char locale_buffer_0084DE40[260];

// Win32 locale queries build their time and date formats in separate buffers.
// Only the first zero byte of each buffer has an established data extent.
// See identity_evidence/0130c128-locale-format.md and 0130c548-locale-format.md.
char locale_format_0084EF30[1];
char locale_format_0084ED20[1];
