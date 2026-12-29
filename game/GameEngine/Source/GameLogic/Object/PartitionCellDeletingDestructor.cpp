// cl: /DNDEBUG /MD /EHsc

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h
// MSVC 7.1 folds `delete []` onto the scalar ??3@YAXPAX@Z unless the array
// form is declared where it can see it; retail calls ??_V@YAXPAX@Z here.
void operator delete[]( void *block );

class PartitionCellBodyView {};
extern "C" void __identifier( "??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ" )() throw( ... );

class PartitionCell
{
    unsigned char data[0x98];

public:
    __declspec( noinline ) ~PartitionCell()
    {
        // The matched body this call reaches, still filed under another name.
        union { void ( *symbol )(); void ( PartitionCellBodyView::*member )(); } call;
        call.symbol = &__identifier( "??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ" );
        ( ( ( PartitionCellBodyView * )( void * )this )->*call.member )();
    }
};

void deletePartitionCellArray(PartitionCell *cells)
{
    delete[] cells;
}
