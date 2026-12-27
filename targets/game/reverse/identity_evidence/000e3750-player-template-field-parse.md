# PlayerTemplate::getFieldParse at 0x000E3750

The six bytes return the address of the table `0x010847E0`. `ilt_oracle`
confirms `?getFieldParse@PlayerTemplate@@SAPBUFieldParse@@XZ` there exactly.
The table is the PlayerTemplate field list (Side, PlayableSide, DisplayName,
StartMoney, ...), and four of its parsers are PlayerTemplate members.
PlayerTemplate.cpp already defines this function with the retail list.
