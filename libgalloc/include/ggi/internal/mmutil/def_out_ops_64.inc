
/* This code processes any output operations before a value is
   unspliced for transfer to an output batchparm.

   This version is intended for machines with all access operations from
        8 to 64 bits.

   You should supply the following as macros/variables:

   bB is a pointer to an 8-byte buffer, aligned on a 64-bit boundary,
	containing either a uint64 or sint64
   bP is a pointer to the output batchparm being processed, and 
        must be of type (batchparm *)
*/

  if (bP->parmtype & BO_PT_INVERT) *((uint64 *)bB) = ~*((uint64 *)bB);
  if (bP->parmtype & BO_PT_SINT) {
    switch (bP->parmtype & BO_PT_OUT_ARG_MASK) {
    case 0:
      break;
    case BO_PT_OUT_CMP_EQ:
      *((sint64 *)bB) = (*((sint64 *)bB) == bP->arg.s64);
      break;
    case BO_PT_OUT_CMP_LT:
      *((sint64 *)bB) = (*((sint64 *)bB) < bP->arg.s64);
      break;
    case BO_PT_OUT_CMP_LTE:
      *((sint64 *)bB) = (*((sint64 *)bB) <= bP->arg.s64);
      break;
    case BO_PT_OUT_CMP_GT:
      *((sint64 *)bB) = (*((sint64 *)bB) > bP->arg.s64);
      break;
    case BO_PT_OUT_CMP_GTE:
      *((sint64 *)bB) = (*((sint64 *)bB) >= bP->arg.s64);
      break;
    case BO_PT_OUT_CMP_NE:
      *((sint64 *)bB) = (*((sint64 *)bB) != bP->arg.s64);
      break;
    case BO_PT_OUT_ADD:
      *((sint64 *)bB) += bP->arg.s64;
      break;
    }
  }
  else {
    switch (bP->parmtype & BO_PT_OUT_ARG_MASK) {
    case 0:
      break;
    case BO_PT_OUT_CMP_EQ:
      *((uint64 *)bB) = (*((uint64 *)bB) == bP->arg.u64);
      break;
    case BO_PT_OUT_CMP_LT:
      *((uint64 *)bB) = (*((uint64 *)bB) < bP->arg.u64);
      break;
    case BO_PT_OUT_CMP_LTE:
      *((uint64 *)bB) = (*((uint64 *)bB) <= bP->arg.u64);
      break;
    case BO_PT_OUT_CMP_GT:
      *((uint64 *)bB) = (*((uint64 *)bB) > bP->arg.u64);
      break;
    case BO_PT_OUT_CMP_GTE:
      *((uint64 *)bB) = (*((uint64 *)bB) >= bP->arg.u64);
      break;
    case BO_PT_OUT_CMP_NE:
      *((uint64 *)bB) = (*((uint64 *)bB) != bP->arg.u64);
      break;
    case BO_PT_OUT_ADD:
      *((uint64 *)bB) += bP->arg.u64;
      break;
    }
  }



