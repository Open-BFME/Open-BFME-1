# The payload of a range query is not SimpleObjectIterator

`PartitionManager`'s range queries return `BfmeWideResult`, one pointer to a
counted payload. Several units had local names for that payload; fourteen called it
`SimpleObjectIterator`. Four of them are corrected with this file, ten still use
that name. Retail's own bytes separate the two types.

| RVA | what retail does |
| --- | --- |
| 0x001DDF90 | `SimpleObjectIterator` constructor: stores vtable 0x0109FB9C at +0x00, zeroes +0x04, +0x08 and +0x0C |
| 0x001DDFD0 | `SimpleObjectIterator` destructor: stores the same vtable at +0x00 |
| 0x000C5FC0 | `BfmeWideResult` destructor: decrements the payload's count at +0x10; at zero calls ILT 0x00030841 on the payload, then frees it |
| 0x000C4CF0 | target of ILT 0x00030841: frees the vector whose begin is at +0x00 and end of storage at +0x08, eight bytes per element; no vtable store |

So the payload is a vector at +0x00, a cursor, and a count at +0x10. A class with
a vtable at +0x00 cannot be it. The units below inline the same release (count at
+0x10, then the vector at +0x00): 0x000FF290, 0x002B82D0, 0x00205AC0, 0x0025ED50,
0x0028A5A0, 0x00297930, 0x002BB170, 0x002FFDB0, 0x00303670, 0x0032CFC0 and
0x0032D300.

`BfmeObjectIterator` and `BfmeWideResult` are stand-ins: retail does not give
EA's names. They are used because the bodies 0x000C4CF0 and 0x000C5FC0 are
already pinned under them, and one body takes one name.
