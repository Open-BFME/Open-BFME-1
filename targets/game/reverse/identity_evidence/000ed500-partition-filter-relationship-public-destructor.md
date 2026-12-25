# 0x000ED500: PartitionFilterRelationship's deleting destructor is public

- Old name: `??_GPartitionFilterRelationship@@MAEPAXI@Z` (protected)
- New name: `??_GPartitionFilterRelationship@@UAEPAXI@Z` (public)

The class is unchanged. Vtable 0x00C85DC0 names it, and slot 0 reaches this
30-byte body through ILT 0x000080B7. Only the access letter was wrong.

Retail's incremental-link thunk table orders slots by decorated name.
`tools/ilt_oracle.py check NAME RVA` gives:

```
??_GPartitionFilterRelationship@@MAEPAXI@Z 0x000ED500
  CONTRADICTED  p_false=1.44e-03  (outside every window of the target's slots 5770:5893-5898,28210:17912-17916)
??_GPartitionFilterRelationship@@UAEPAXI@Z 0x000ED500
  CONFIRMED  p_false=1.44e-03  (exact)
??1PartitionFilterRelationship@@MAE@XZ 0x000EC7A0
  CONTRADICTED  p_false=5.22e-04  (outside every window of the target's slots 3098:3251-3258)
??1PartitionFilterRelationship@@UAE@XZ 0x000EC7A0
  CONFIRMED  p_false=5.22e-04  (exact)
```

The two bodies sit in different thunk slots and each confirms the public
spelling on its own.

A second witness: `ReplenishUnitsBehavior::update` (0x00204B50) destroys a
temporary of this class. Unwind state 3 (funclet 0x00C0BC40) calls
0x000EC7A0 through ILT 0x00004C87. That fits a public destructor; it does not
prove it alone, since a friend could make the same call.
