# 0x0039FBA0: retire two ILT-contradicted setPolicies pins (2026-12-23)

Both descriptive pins at ILT 0x0000D3E1 are contradicted by
`tools/ilt_oracle.py` (p_false=3.26e-04): each name falls outside every window
of the slot. They are replaced by address-qualified descriptive aliases, as in
20261220-issue-210-pin-retirement.md, and the seven matched sources that call
the ILT use the new spelling. No caller byte changes. This lets the exact C++
body of 0x0039FBA0 land under an address-qualified name.

pin-identity-override: ?setPoliciesRva0039FBA0@RespawnPolicyMember@@QAEXURespawnPolicy@@0@Z 0x0000D3E1 caller=0x002149D0 matched hand-written RespawnBodyModuleData constructor calls ILT 0x0000D3E1 with the address-qualified name; old setPolicies pin retired as ILT-contradicted
pin-identity-override: ?setPoliciesRva0039FBA0@EmotionTrackerUpdateName@@QAEXVKindOfMask@@0@Z 0x0000D3E1 caller=0x0028F910 matched hand-written EmotionTrackerUpdateModuleData constructor calls ILT 0x0000D3E1 with the address-qualified name; old setPolicies pin retired as ILT-contradicted
