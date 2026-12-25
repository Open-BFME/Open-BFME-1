// Open-BFME5 conversions: a span helper.

class Bfme5Span
{
public:
	virtual void bfmeDV0();
	virtual void bfmeDV1();
	virtual void bfmeDV2();
	virtual void bfmeDV3();
	virtual void bfmeDV4();
	virtual void bfmeDV5();
	virtual void bfmeDV6();
	virtual void bfmeDV7();
	virtual void bfmeDV8();
	virtual void bfmeDV9();
	virtual void bfmeDV10();
	virtual void bfmeDV11();
	virtual void bfmeDV12();
	virtual void bfmeDV13();
	virtual void bfmeDV14();
	virtual void bfmeDV15();
	virtual void bfmeDV16();
	virtual void bfmeDV17();
	virtual void bfmeDV18();
	virtual void bfmeDV19();
	virtual void bfmeDV20();
	virtual void bfmeDV21();
	virtual void bfmeDV22();
	virtual void bfmeDV23();
	virtual void bfmeDV24();
	virtual void bfmeDV25();
	virtual void bfmeDV26();
	virtual void bfmeDV27();
	virtual void bfmeDV28();
	virtual void bfmeDV29();
	virtual void bfmeDV30();
	virtual void bfmeDV31();
	virtual void bfmeDV32();
	virtual void bfmeDV33();
	virtual void bfmeDV34();
	virtual void bfmeDV35();
	virtual void bfmeDV36();
	virtual void bfmeDV37();
	virtual void bfmeDV38();
	virtual void bfmeDV39();
	virtual void bfmeDV40();
	virtual void bfmeDV41();
	virtual void bfmeDV42();
	virtual void bfmeDV43();
	virtual void bfmeDV44();
	virtual void bfmeDV45();
	virtual void bfmeDV46();
	virtual void bfmeDV47();
	virtual void bfmeDV48();
	virtual void bfmeDV49();
	virtual void bfmeDV50();
	virtual void bfmeDV51();
	virtual void bfmeDV52();
	virtual void bfmeDV53();
	virtual void bfmeDV54();
	virtual void bfmeDV55();
	virtual void bfmeDV56();
	virtual void bfmeDV57();
	virtual void bfmeDV58();
	virtual void bfmeDV59();
	virtual void bfmeDV60();
	virtual void bfmeDV61();
	virtual void bfmeDV62();
	virtual void bfmeDV63();
	virtual void bfmeDV64();
	virtual void bfmeDV65();
	virtual void bfmeDV66();
	virtual void bfmeDV67();
	virtual void bfmeDV68();
	virtual void bfmeDV69();
	virtual void bfmeDV70();
	virtual void bfmeDV71();
	virtual void bfmeDV72();
	virtual void bfmeDV73();
	virtual void bfmeDV74();
	virtual void bfmeDV75();
	virtual void bfmeDV76();
	virtual void bfmeDV77();
	virtual void bfmeDV78();
	virtual void bfmeDV79();
	virtual void bfmeDV80();
	virtual void bfmeDV81();
	virtual void bfmeDV82();
	virtual void bfmeDV83();
	virtual int bfmeHead(int a);
	virtual int bfmeTail();

	int bfmeLength(void);
};

int Bfme5Span::bfmeLength(void)
{
	return bfmeHead(0) - bfmeTail();
}

