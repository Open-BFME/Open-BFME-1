#ifndef BFME_MONEY_H
#define BFME_MONEY_H

// Include ahead of PreRTS.h, which pulls in the reference Common/Money.h.
//
// The class is the reference one with the vftable retail has at 0x01083D18:
// deleting destructor, loadPostProcess, name getter, DoXfer. The reference
// Snapshot starts with crc and has no virtual destructor, so its three slots
// are filled here under the names it declares; loadPostProcess is public only
// to keep that slot apart from the matched ?loadPostProcess@Money@@MAEXXZ.

#ifdef _MONEY_H_
#error "bfme_money.h must come before Common/Money.h"
#endif
#define _MONEY_H_

#include "Lib/BaseType.h"
#include "Common/Debug.h"
#include "Common/Snapshot.h"
#include "bfme_table_slot.h"

class INI;
class Xfer;

extern "C" void __identifier("??_GMoney@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@Money@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva000CBAD0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@Money@@MAEXAAVXfer@@@Z")() throw(...);

// A slot the reference class declares with an Xfer argument.
#define BFME_TABLE_SLOT_XFER( METHOD, BASE, SYMBOL )                          \
	virtual void METHOD( Xfer *xfer )                                         \
	{                                                                         \
		struct __single_inheritance Body {};                                  \
		union { void (*symbol)(); void (Body::*member)( Xfer * ); } call;     \
		call.symbol = &__identifier( SYMBOL );                                \
		(reinterpret_cast<Body *>(BASE::tableSelf())->*call.member)( xfer );  \
	}

class Money : public Snapshot
{

public:

	inline Money() : m_money(0), m_playerIndex(0)
	{
	}

	void init()
	{
		m_money = 0;
	}

	inline UnsignedInt countMoney() const 
	{ 
		return m_money; 
	}

	/// returns the actual amount withdrawn, which may be less than you want. (sorry, can't go into debt...)
	UnsignedInt withdraw(UnsignedInt amountToWithdraw, Bool playSound = TRUE);
	void deposit(UnsignedInt amountToDeposit, Bool playSound = TRUE);

	void setPlayerIndex(Int ndx) { m_playerIndex = ndx; }
	
  static void parseMoneyAmount( INI *ini, void *instance, void *store, const void* userData );

  // Does the amount of this == the amount of that (compare everything except m_playerIndex)
  Bool amountEqual( const Money & that ) const
  {
    return m_money == that.m_money;
  }

protected:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT_XFER( crc, Money, "??_GMoney@@MAEPAXI@Z" )
	BFME_TABLE_SLOT_XFER( xfer, Money, "?loadPostProcess@Money@@MAEXXZ" )
public:
	BFME_TABLE_SLOT( loadPostProcess, Money, "?name@Rva000CBAD0Named@@QBEPBDXZ" )
protected:
	BFME_TABLE_SLOT( tableSlot03, Money, "?DoXfer@Money@@MAEXAAVXfer@@@Z" )

private:

	UnsignedInt m_money;	///< amount of money
	Int m_playerIndex;	///< what is my player index?
};

#endif
