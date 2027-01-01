# Coord2D and Coord3D

Established from BFME 1:

- exports.csv: Coord2D and Coord3D are classes (V), Coord2DBase and Coord3DBase structs (U). The constructors,
  copy constructors and destructors of both classes are exported, and so are the assignments.
- WorldBuilder names Libraries/Source/math/MathCoord2D.h and MathCoord3D.h. That the classes stand there is
  inferred from the names and from MathCoord2D.cpp and MathCoord3D.cpp.
- Coord3D::operator=(const Coord3D &) (0x007E5990) and Coord3DBase's (0x007E5960) are 29 bytes with the push
  of esi that the compiler's own assignment has. Written out member by member it is 25 bytes.
- The editor copies Coord3D in both assignments as one block, again the compiler's own assignment.

Trial, 2027-01-01: eight headers, with the copy constructor, the assignment and the destructor each either
written inline or left to the compiler, over the 109 sources that open the full class. A written copy
constructor and destructor with a generated assignment left 91 unchanged, the next best 87. The sources that
differed had their own copies of these members or copied a coordinate field by field.

In the editor the default constructors fill in a marker, so its sources define MATH_COORD2D_WRITTEN_OUT or
MATH_COORD3D_WRITTEN_OUT and write these members out.

Pointers and references to these types: tools/ilt_oracle.py confirms 59 of 59 exported names and contradicts all
59 with class and base struct exchanged. Of 730 matched rows that name `struct Coord2D` or `struct Coord3D`, it
confirms none under that spelling and 221 with `class`.

## Names that change

A row or pin changes from `struct` to `class` only together with every source that uses the name. The new
spelling is read from the compiled object, back-references included. Retail's exports prove the class key. The
thunk table confirms some of these names and contradicts others under both spellings, which leaves another part
of those names open.

Left alone so far:

- clearNear@TerrainLogicP48ClearNear, setStoredPosition@SupplyTruckAIUpdate and @WorkerAIUpdate: the thunk table
  contradicts the class spelling too, so more than the class key is wrong.
- BfmeCoord2DConstruct, Rva001E21F0CopyConstruct and _M_insert_overflow@Rva003BADA0Vector: their bodies already
  carry another name.
- Constructors local to four postRender functions: dir32_addresses.csv records them and cannot retire them.
