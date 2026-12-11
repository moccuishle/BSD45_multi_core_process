/* Generated automatically by the program `genrecog'
from the machine description file `md'.  */

#include "config.h"
#include "rtl.h"
#include "insn-config.h"
#include "recog.h"
#include "real.h"
#include "output.h"
#include "flags.h"


/* `recog' contains a decision tree
   that recognizes whether the rtx X0 is a valid instruction.

   recog returns -1 if the rtx is not valid.
   If the rtx is valid, recog returns a nonnegative number
   which is the insn code number for the pattern that matched.
   This is the same as the order in the machine description of
   the entry that matched.  This number can be used as an index into
   entry that matched.  This number can be used as an index into various
   insn_* tables, such as insn_templates, insn_outfun, and insn_n_operands
   (found in insn-output.c).

   The third argument to recog is an optional pointer to an int.
   If present, recog will accept a pattern if it matches except for
   missing CLOBBER expressions at the end.  In that case, the value
   pointed to by the optional pointer will be set to the number of
   CLOBBERs that need to be added (it should be initialized to zero by
   the caller).  If it is set nonzero, the caller should allocate a
   PARALLEL of the appropriate size, copy the initial entries, and call
   add_clobbers (found in insn-emit.c) to fill in the CLOBBERs.*/

rtx recog_operand[MAX_RECOG_OPERANDS];

rtx *recog_operand_loc[MAX_RECOG_OPERANDS];

rtx *recog_dup_loc[MAX_DUP_OPERANDS];

char recog_dup_num[MAX_DUP_OPERANDS];

#define operands recog_operand

int
recog_1 (x0, insn, pnum_clobbers)
     register rtx x0;
     rtx insn;
     int *pnum_clobbers;
{
  register rtx *ro = &recog_operand[0];
  register rtx x1, x2, x3, x4, x5, x6;
  int tem;

  x1 = XEXP (x0, 1);
  x2 = XEXP (x1, 0);
  switch (GET_CODE (x2))
    {
    case EQ:
      goto L772;
    case NE:
      goto L781;
    case GT:
      goto L790;
    case GTU:
      goto L799;
    case LT:
      goto L808;
    case LTU:
      goto L817;
    case GE:
      goto L826;
    case GEU:
      goto L835;
    case LE:
      goto L844;
    case LEU:
      goto L853;
    }
  goto ret0;

  L772:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CC0 && 1)
    goto L773;
  goto ret0;

  L773:
  x3 = XEXP (x2, 1);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 0 && 1)
    goto L774;
  goto ret0;

  L774:
  x2 = XEXP (x1, 1);
  switch (GET_CODE (x2))
    {
    case LABEL_REF:
      goto L775;
    case PC:
      goto L865;
    }
  goto ret0;

  L775:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  goto L776;

  L776:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == PC && 1)
    return 181;
  goto ret0;

  L865:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L866;
  goto ret0;

  L866:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  return 200;

  L781:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CC0 && 1)
    goto L782;
  goto ret0;

  L782:
  x3 = XEXP (x2, 1);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 0 && 1)
    goto L783;
  goto ret0;

  L783:
  x2 = XEXP (x1, 1);
  switch (GET_CODE (x2))
    {
    case LABEL_REF:
      goto L784;
    case PC:
      goto L874;
    }
  goto ret0;

  L784:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  goto L785;

  L785:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == PC && 1)
    return 183;
  goto ret0;

  L874:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L875;
  goto ret0;

  L875:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  return 201;

  L790:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CC0 && 1)
    goto L791;
  goto ret0;

  L791:
  x3 = XEXP (x2, 1);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 0 && 1)
    goto L792;
  goto ret0;

  L792:
  x2 = XEXP (x1, 1);
  switch (GET_CODE (x2))
    {
    case LABEL_REF:
      goto L793;
    case PC:
      goto L883;
    }
  goto ret0;

  L793:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  goto L794;

  L794:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == PC && 1)
    return 185;
  goto ret0;

  L883:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L884;
  goto ret0;

  L884:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  return 202;

  L799:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CC0 && 1)
    goto L800;
  goto ret0;

  L800:
  x3 = XEXP (x2, 1);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 0 && 1)
    goto L801;
  goto ret0;

  L801:
  x2 = XEXP (x1, 1);
  switch (GET_CODE (x2))
    {
    case LABEL_REF:
      goto L802;
    case PC:
      goto L892;
    }
  goto ret0;

  L802:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  goto L803;

  L803:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == PC && 1)
    return 187;
  goto ret0;

  L892:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L893;
  goto ret0;

  L893:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  return 203;

  L808:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CC0 && 1)
    goto L809;
  goto ret0;

  L809:
  x3 = XEXP (x2, 1);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 0 && 1)
    goto L810;
  goto ret0;

  L810:
  x2 = XEXP (x1, 1);
  switch (GET_CODE (x2))
    {
    case LABEL_REF:
      goto L811;
    case PC:
      goto L901;
    }
  goto ret0;

  L811:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  goto L812;

  L812:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == PC && 1)
    return 189;
  goto ret0;

  L901:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L902;
  goto ret0;

  L902:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  return 204;

  L817:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CC0 && 1)
    goto L818;
  goto ret0;

  L818:
  x3 = XEXP (x2, 1);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 0 && 1)
    goto L819;
  goto ret0;

  L819:
  x2 = XEXP (x1, 1);
  switch (GET_CODE (x2))
    {
    case LABEL_REF:
      goto L820;
    case PC:
      goto L910;
    }
  goto ret0;

  L820:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  goto L821;

  L821:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == PC && 1)
    return 191;
  goto ret0;

  L910:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L911;
  goto ret0;

  L911:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  return 205;

  L826:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CC0 && 1)
    goto L827;
  goto ret0;

  L827:
  x3 = XEXP (x2, 1);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 0 && 1)
    goto L828;
  goto ret0;

  L828:
  x2 = XEXP (x1, 1);
  switch (GET_CODE (x2))
    {
    case LABEL_REF:
      goto L829;
    case PC:
      goto L919;
    }
  goto ret0;

  L829:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  goto L830;

  L830:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == PC && 1)
    return 193;
  goto ret0;

  L919:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L920;
  goto ret0;

  L920:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  return 206;

  L835:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CC0 && 1)
    goto L836;
  goto ret0;

  L836:
  x3 = XEXP (x2, 1);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 0 && 1)
    goto L837;
  goto ret0;

  L837:
  x2 = XEXP (x1, 1);
  switch (GET_CODE (x2))
    {
    case LABEL_REF:
      goto L838;
    case PC:
      goto L928;
    }
  goto ret0;

  L838:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  goto L839;

  L839:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == PC && 1)
    return 195;
  goto ret0;

  L928:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L929;
  goto ret0;

  L929:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  return 207;

  L844:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CC0 && 1)
    goto L845;
  goto ret0;

  L845:
  x3 = XEXP (x2, 1);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 0 && 1)
    goto L846;
  goto ret0;

  L846:
  x2 = XEXP (x1, 1);
  switch (GET_CODE (x2))
    {
    case LABEL_REF:
      goto L847;
    case PC:
      goto L937;
    }
  goto ret0;

  L847:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  goto L848;

  L848:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == PC && 1)
    return 197;
  goto ret0;

  L937:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L938;
  goto ret0;

  L938:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  return 208;

  L853:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CC0 && 1)
    goto L854;
  goto ret0;

  L854:
  x3 = XEXP (x2, 1);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 0 && 1)
    goto L855;
  goto ret0;

  L855:
  x2 = XEXP (x1, 1);
  switch (GET_CODE (x2))
    {
    case LABEL_REF:
      goto L856;
    case PC:
      goto L946;
    }
  goto ret0;

  L856:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  goto L857;

  L857:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == PC && 1)
    return 199;
  goto ret0;

  L946:
  x2 = XEXP (x1, 2);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L947;
  goto ret0;

  L947:
  x3 = XEXP (x2, 0);
  ro[0] = x3;
  return 209;
 ret0: return -1;
}

int
recog_2 (x0, insn, pnum_clobbers)
     register rtx x0;
     rtx insn;
     int *pnum_clobbers;
{
  register rtx *ro = &recog_operand[0];
  register rtx x1, x2, x3, x4, x5, x6;
  int tem;

  x1 = XEXP (x0, 0);
  switch (GET_MODE (x1))
    {
    case SImode:
      switch (GET_CODE (x1))
	{
	case MEM:
	  if (push_operand (x1, SImode))
	    {
	      ro[0] = x1;
	      goto L171;
	    }
	  break;
	case ZERO_EXTRACT:
	  goto L701;
	}
    L178:
      if (general_operand (x1, SImode))
	{
	  ro[0] = x1;
	  goto L227;
	}
    L340:
      if (register_operand (x1, SImode))
	{
	  ro[0] = x1;
	  goto L341;
	}
    L348:
      if (general_operand (x1, SImode))
	{
	  ro[0] = x1;
	  goto L349;
	}
      break;
    case HImode:
      if (GET_CODE (x1) == MEM && push_operand (x1, HImode))
	{
	  ro[0] = x1;
	  goto L182;
	}
    L184:
      if (general_operand (x1, HImode))
	{
	  ro[0] = x1;
	  goto L231;
	}
      break;
    case QImode:
      if (GET_CODE (x1) == MEM && push_operand (x1, QImode))
	{
	  ro[0] = x1;
	  goto L192;
	}
    L194:
      if (general_operand (x1, QImode))
	{
	  ro[0] = x1;
	  goto L336;
	}
    L719:
      if (register_operand (x1, QImode))
	{
	  ro[0] = x1;
	  goto L720;
	}
      break;
    case SFmode:
      if (GET_CODE (x1) == MEM && push_operand (x1, SFmode))
	{
	  ro[0] = x1;
	  goto L202;
	}
    L204:
      if (general_operand (x1, SFmode))
	{
	  ro[0] = x1;
	  goto L255;
	}
    L308:
      if (register_operand (x1, SFmode))
	{
	  ro[0] = x1;
	  goto L309;
	}
      break;
    case DFmode:
      if (GET_CODE (x1) == MEM && push_operand (x1, DFmode))
	{
	  ro[0] = x1;
	  goto L208;
	}
    L217:
      if (general_operand (x1, DFmode))
	{
	  ro[0] = x1;
	  goto L251;
	}
    L304:
      if (register_operand (x1, DFmode))
	{
	  ro[0] = x1;
	  goto L305;
	}
      break;
    case DImode:
      if (GET_CODE (x1) == MEM && push_operand (x1, DImode))
	{
	  ro[0] = x1;
	  goto L221;
	}
    L223:
      if (general_operand (x1, DImode))
	{
	  ro[0] = x1;
	  goto L321;
	}
    L586:
      if (register_operand (x1, DImode))
	{
	  ro[0] = x1;
	  goto L587;
	}
    }
  switch (GET_CODE (x1))
    {
    case CC0:
      goto L2;
    case STRICT_LOW_PART:
      goto L188;
    case PC:
      goto L971;
    }
  L1037:
  ro[0] = x1;
  goto L1038;
  L1102:
  switch (GET_MODE (x1))
    {
    case SImode:
      if (general_operand (x1, SImode))
	{
	  ro[0] = x1;
	  goto L1103;
	}
      break;
    case HImode:
      if (general_operand (x1, HImode))
	{
	  ro[0] = x1;
	  goto L1109;
	}
      break;
    case DFmode:
      if (register_operand (x1, DFmode))
	{
	  ro[0] = x1;
	  goto L1115;
	}
      break;
    case SFmode:
      if (register_operand (x1, SFmode))
	{
	  ro[0] = x1;
	  goto L1144;
	}
    }
  goto ret0;

  L171:
  x1 = XEXP (x0, 1);
  if (general_operand (x1, SImode))
    goto L175;
  x1 = XEXP (x0, 0);
  goto L178;

  L175:
  ro[1] = x1;
  if (! TARGET_486)
    return 31;
  L176:
  ro[1] = x1;
  if (TARGET_486)
    return 32;
  x1 = XEXP (x0, 0);
  goto L178;

  L701:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == SImode && general_operand (x2, SImode))
    {
      ro[0] = x2;
      goto L702;
    }
  goto L1037;

  L702:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 1 && 1)
    goto L703;
  goto L1037;

  L703:
  x2 = XEXP (x1, 2);
  if (general_operand (x2, SImode))
    {
      ro[2] = x2;
      goto L704;
    }
  goto L1037;

  L704:
  x1 = XEXP (x0, 1);
  if (GET_CODE (x1) == CONST_INT && 1)
    {
      ro[3] = x1;
      if (! TARGET_486 && GET_CODE (operands[2]) != CONST_INT)
	return 157;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L227:
  x1 = XEXP (x0, 1);
  switch (GET_MODE (x1))
    {
    case SImode:
      switch (GET_CODE (x1))
	{
	case ZERO_EXTEND:
	  goto L228;
	case SIGN_EXTEND:
	  goto L240;
	case FIX:
	  goto L288;
	case PLUS:
	  goto L327;
	}
    }
  if (general_operand (x1, SImode))
    {
      ro[1] = x1;
      return 34;
    }
  x1 = XEXP (x0, 0);
  goto L340;

  L228:
  x2 = XEXP (x1, 0);
  switch (GET_MODE (x2))
    {
    case HImode:
      if (nonimmediate_operand (x2, HImode))
	{
	  ro[1] = x2;
	  return 48;
	}
      break;
    case QImode:
      if (nonimmediate_operand (x2, QImode))
	{
	  ro[1] = x2;
	  return 50;
	}
    }
  x1 = XEXP (x0, 0);
  goto L340;

  L240:
  x2 = XEXP (x1, 0);
  switch (GET_MODE (x2))
    {
    case HImode:
      if (nonimmediate_operand (x2, HImode))
	{
	  ro[1] = x2;
	  return 51;
	}
      break;
    case QImode:
      if (nonimmediate_operand (x2, QImode))
	{
	  ro[1] = x2;
	  return 53;
	}
    }
  x1 = XEXP (x0, 0);
  goto L340;

  L288:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) != FIX)
    {
      x1 = XEXP (x0, 0);
    goto L340;
    }
  switch (GET_MODE (x2))
    {
    case DFmode:
      goto L289;
    case SFmode:
      goto L302;
    }
  x1 = XEXP (x0, 0);
  goto L340;

  L289:
  x3 = XEXP (x2, 0);
  if (pnum_clobbers != 0 && register_operand (x3, DFmode))
    {
      ro[1] = x3;
      if (TARGET_80387)
	{
	  *pnum_clobbers = 1;
	  return 64;
	}
      }
  x1 = XEXP (x0, 0);
  goto L340;

  L302:
  x3 = XEXP (x2, 0);
  if (pnum_clobbers != 0 && register_operand (x3, SFmode))
    {
      ro[1] = x3;
      if (TARGET_80387)
	{
	  *pnum_clobbers = 1;
	  return 65;
	}
      }
  x1 = XEXP (x0, 0);
  goto L340;

  L327:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L328;
    }
  x1 = XEXP (x0, 0);
  goto L340;

  L328:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[2] = x2;
      return 75;
    }
  x1 = XEXP (x0, 0);
  goto L340;

  L341:
  x1 = XEXP (x0, 1);
  if (address_operand (x1, QImode))
    {
      ro[1] = x1;
      return 78;
    }
  x1 = XEXP (x0, 0);
  goto L348;

  L349:
  x1 = XEXP (x0, 1);
  if (GET_MODE (x1) != SImode)
    {
      x1 = XEXP (x0, 0);
      goto L1037;
    }
  switch (GET_CODE (x1))
    {
    case MINUS:
      goto L350;
    case MULT:
      goto L377;
    case AND:
      goto L450;
    case IOR:
      goto L465;
    case XOR:
      goto L708;
    case NEG:
      goto L499;
    case NOT:
      goto L576;
    case ASHIFT:
      goto L601;
    case ASHIFTRT:
      goto L629;
    case LSHIFTRT:
      goto L657;
    case ROTATE:
      goto L672;
    case ROTATERT:
      goto L687;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L350:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L351;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L351:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[2] = x2;
      return 82;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L377:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L378;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L378:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    goto L384;
  x1 = XEXP (x0, 0);
  goto L1037;

  L384:
  ro[2] = x2;
  if (GET_CODE (operands[2]) == CONST_INT && INTVAL (operands[2]) == 0x80)
    return 89;
  L385:
  ro[2] = x2;
  return 90;

  L450:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L451;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L451:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[2] = x2;
      return 102;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L465:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L466;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L466:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[2] = x2;
      return 105;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L708:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == ASHIFT && 1)
    goto L709;
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L481;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L709:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) == CONST_INT && XWINT (x3, 0) == 1 && 1)
    goto L710;
  x1 = XEXP (x0, 0);
  goto L1037;

  L710:
  x3 = XEXP (x2, 1);
  if (general_operand (x3, SImode))
    {
      ro[1] = x3;
      goto L711;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L711:
  x2 = XEXP (x1, 1);
  if (rtx_equal_p (x2, ro[0]) && 1)
    if (! TARGET_486 && GET_CODE (operands[1]) != CONST_INT)
      return 158;
  x1 = XEXP (x0, 0);
  goto L1037;

  L481:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[2] = x2;
      return 108;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L499:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      return 112;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L576:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      return 130;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L601:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L602;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L602:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, SImode))
    {
      ro[2] = x2;
      return 136;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L629:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L630;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L630:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, SImode))
    {
      ro[2] = x2;
      return 142;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L657:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L658;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L658:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, SImode))
    {
      ro[2] = x2;
      return 148;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L672:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L673;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L673:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, SImode))
    {
      ro[2] = x2;
      return 151;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L687:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L688;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L688:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, SImode))
    {
      ro[2] = x2;
      return 154;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L182:
  x1 = XEXP (x0, 1);
  if (general_operand (x1, HImode))
    {
      ro[1] = x1;
      return 35;
    }
  x1 = XEXP (x0, 0);
  goto L184;

  L231:
  x1 = XEXP (x0, 1);
  switch (GET_MODE (x1))
    {
    case HImode:
      switch (GET_CODE (x1))
	{
	case ZERO_EXTEND:
	  goto L232;
	case SIGN_EXTEND:
	  goto L244;
	case PLUS:
	  goto L332;
	case MINUS:
	  goto L355;
	case AND:
	  goto L455;
	case IOR:
	  goto L470;
	case XOR:
	  goto L485;
	case NEG:
	  goto L503;
	case NOT:
	  goto L580;
	case ASHIFT:
	  goto L606;
	case ASHIFTRT:
	  goto L634;
	case LSHIFTRT:
	  goto L662;
	case ROTATE:
	  goto L677;
	case ROTATERT:
	  goto L692;
	}
      break;
    case SImode:
      if (GET_CODE (x1) == MULT && 1)
	goto L389;
    }
  if (general_operand (x1, HImode))
    {
      ro[1] = x1;
      return 36;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L232:
  x2 = XEXP (x1, 0);
  if (nonimmediate_operand (x2, QImode))
    {
      ro[1] = x2;
      return 49;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L244:
  x2 = XEXP (x1, 0);
  if (nonimmediate_operand (x2, QImode))
    {
      ro[1] = x2;
      return 52;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L332:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L333;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L333:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, HImode))
    {
      ro[2] = x2;
      return 76;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L355:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L356;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L356:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, HImode))
    {
      ro[2] = x2;
      return 83;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L455:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L456;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L456:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, HImode))
    {
      ro[2] = x2;
      return 103;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L470:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L471;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L471:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, HImode))
    {
      ro[2] = x2;
      return 106;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L485:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L486;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L486:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, HImode))
    {
      ro[2] = x2;
      return 109;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L503:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      return 113;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L580:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      return 131;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L606:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L607;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L607:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, HImode))
    {
      ro[2] = x2;
      return 137;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L634:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L635;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L635:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, HImode))
    {
      ro[2] = x2;
      return 143;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L662:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L663;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L663:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, HImode))
    {
      ro[2] = x2;
      return 149;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L677:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L678;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L678:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, HImode))
    {
      ro[2] = x2;
      return 152;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L692:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L693;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L693:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, HImode))
    {
      ro[2] = x2;
      return 155;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L389:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == HImode && GET_CODE (x2) == ZERO_EXTEND && 1)
    goto L390;
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L366;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L390:
  x3 = XEXP (x2, 0);
  if (nonimmediate_operand (x3, QImode))
    {
      ro[1] = x3;
      goto L391;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L391:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == HImode && GET_CODE (x2) == ZERO_EXTEND && 1)
    goto L392;
  x1 = XEXP (x0, 0);
  goto L1037;

  L392:
  x3 = XEXP (x2, 0);
  if (nonimmediate_operand (x3, QImode))
    {
      ro[2] = x3;
      return 91;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L366:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, HImode))
    goto L372;
  x1 = XEXP (x0, 0);
  goto L1037;

  L372:
  ro[2] = x2;
  if (GET_CODE (operands[2]) == CONST_INT && INTVAL (operands[2]) == 0x80)
    return 87;
  L373:
  ro[2] = x2;
  return 88;

  L192:
  x1 = XEXP (x0, 1);
  if (general_operand (x1, QImode))
    {
      ro[1] = x1;
      return 38;
    }
  x1 = XEXP (x0, 0);
  goto L194;

  L336:
  x1 = XEXP (x0, 1);
  switch (GET_MODE (x1))
    {
    case QImode:
      switch (GET_CODE (x1))
	{
	case PLUS:
	  goto L337;
	case MINUS:
	  goto L360;
	case DIV:
	  goto L396;
	case UDIV:
	  goto L401;
	case AND:
	  goto L460;
	case IOR:
	  goto L475;
	case XOR:
	  goto L490;
	case NEG:
	  goto L507;
	case NOT:
	  goto L584;
	case ASHIFT:
	  goto L611;
	case ASHIFTRT:
	  goto L639;
	case LSHIFTRT:
	  goto L667;
	case ROTATE:
	  goto L682;
	case ROTATERT:
	  goto L697;
	}
    }
  if (general_operand (x1, QImode))
    {
      ro[1] = x1;
      return 39;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L337:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L338;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L338:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, QImode))
    {
      ro[2] = x2;
      return 77;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L360:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L361;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L361:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, QImode))
    {
      ro[2] = x2;
      return 84;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L396:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L397;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L397:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, QImode))
    {
      ro[2] = x2;
      return 94;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L401:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      goto L402;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L402:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, QImode))
    {
      ro[2] = x2;
      return 95;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L460:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L461;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L461:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, QImode))
    {
      ro[2] = x2;
      return 104;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L475:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L476;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L476:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, QImode))
    {
      ro[2] = x2;
      return 107;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L490:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L491;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L491:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, QImode))
    {
      ro[2] = x2;
      return 110;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L507:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      return 114;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L584:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      return 132;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L611:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L612;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L612:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, QImode))
    {
      ro[2] = x2;
      return 138;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L639:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L640;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L640:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, QImode))
    {
      ro[2] = x2;
      return 144;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L667:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L668;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L668:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, QImode))
    {
      ro[2] = x2;
      return 150;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L682:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L683;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L683:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, QImode))
    {
      ro[2] = x2;
      return 153;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L697:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L698;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L698:
  x2 = XEXP (x1, 1);
  if (nonmemory_operand (x2, QImode))
    {
      ro[2] = x2;
      return 156;
    }
  x1 = XEXP (x0, 0);
  goto L719;

  L720:
  x1 = XEXP (x0, 1);
  if (GET_MODE (x1) != QImode)
    {
      x1 = XEXP (x0, 0);
      goto L1037;
    }
  switch (GET_CODE (x1))
    {
    case EQ:
      goto L721;
    case NE:
      goto L726;
    case GT:
      goto L731;
    case GTU:
      goto L736;
    case LT:
      goto L741;
    case LTU:
      goto L746;
    case GE:
      goto L751;
    case GEU:
      goto L756;
    case LE:
      goto L761;
    case LEU:
      goto L766;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L721:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CC0 && 1)
    goto L722;
  x1 = XEXP (x0, 0);
  goto L1037;

  L722:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 0 && 1)
    return 161;
  x1 = XEXP (x0, 0);
  goto L1037;

  L726:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CC0 && 1)
    goto L727;
  x1 = XEXP (x0, 0);
  goto L1037;

  L727:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 0 && 1)
    return 163;
  x1 = XEXP (x0, 0);
  goto L1037;

  L731:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CC0 && 1)
    goto L732;
  x1 = XEXP (x0, 0);
  goto L1037;

  L732:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 0 && 1)
    return 165;
  x1 = XEXP (x0, 0);
  goto L1037;

  L736:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CC0 && 1)
    goto L737;
  x1 = XEXP (x0, 0);
  goto L1037;

  L737:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 0 && 1)
    return 167;
  x1 = XEXP (x0, 0);
  goto L1037;

  L741:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CC0 && 1)
    goto L742;
  x1 = XEXP (x0, 0);
  goto L1037;

  L742:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 0 && 1)
    return 169;
  x1 = XEXP (x0, 0);
  goto L1037;

  L746:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CC0 && 1)
    goto L747;
  x1 = XEXP (x0, 0);
  goto L1037;

  L747:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 0 && 1)
    return 171;
  x1 = XEXP (x0, 0);
  goto L1037;

  L751:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CC0 && 1)
    goto L752;
  x1 = XEXP (x0, 0);
  goto L1037;

  L752:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 0 && 1)
    return 173;
  x1 = XEXP (x0, 0);
  goto L1037;

  L756:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CC0 && 1)
    goto L757;
  x1 = XEXP (x0, 0);
  goto L1037;

  L757:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 0 && 1)
    return 175;
  x1 = XEXP (x0, 0);
  goto L1037;

  L761:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CC0 && 1)
    goto L762;
  x1 = XEXP (x0, 0);
  goto L1037;

  L762:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 0 && 1)
    return 177;
  x1 = XEXP (x0, 0);
  goto L1037;

  L766:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CC0 && 1)
    goto L767;
  x1 = XEXP (x0, 0);
  goto L1037;

  L767:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 0 && 1)
    return 179;
  x1 = XEXP (x0, 0);
  goto L1037;

  L202:
  x1 = XEXP (x0, 1);
  if (general_operand (x1, SFmode))
    {
      ro[1] = x1;
      return 41;
    }
  x1 = XEXP (x0, 0);
  goto L204;

  L255:
  x1 = XEXP (x0, 1);
  if (GET_MODE (x1) == SFmode && GET_CODE (x1) == FLOAT_TRUNCATE && 1)
    goto L256;
  if (general_operand (x1, SFmode))
    {
      ro[1] = x1;
      return 42;
    }
  x1 = XEXP (x0, 0);
  goto L308;

  L256:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, DFmode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	return 55;
      }
  x1 = XEXP (x0, 0);
  goto L308;

  L309:
  x1 = XEXP (x0, 1);
  if (GET_MODE (x1) != SFmode)
    {
      x1 = XEXP (x0, 0);
      goto L1037;
    }
  switch (GET_CODE (x1))
    {
    case FLOAT:
      goto L310;
    case NEG:
      goto L511;
    case ABS:
      goto L524;
    case SQRT:
      goto L537;
    case UNSPEC:
      if (XINT (x1, 1) == 1 && XVECLEN (x1, 0) == 1 && 1)
	goto L554;
      if (XINT (x1, 1) == 2 && XVECLEN (x1, 0) == 1 && 1)
	goto L567;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L310:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, DImode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	return 71;
      }
  L318:
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	return 73;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L511:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SFmode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	return 115;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L524:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SFmode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	return 118;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L537:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SFmode))
    {
      ro[1] = x2;
      if (TARGET_80387 && (TARGET_IEEE_FP || flag_fast_math))
	return 121;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L554:
  x2 = XVECEXP (x1, 0, 0);
  if (register_operand (x2, SFmode))
    {
      ro[1] = x2;
      if (TARGET_80387 && (TARGET_IEEE_FP || flag_fast_math))
	return 125;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L567:
  x2 = XVECEXP (x1, 0, 0);
  if (register_operand (x2, SFmode))
    {
      ro[1] = x2;
      if (TARGET_80387 && (TARGET_IEEE_FP || flag_fast_math))
	return 128;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L208:
  x1 = XEXP (x0, 1);
  if (general_operand (x1, DFmode))
    {
      ro[1] = x1;
      return 43;
    }
  x1 = XEXP (x0, 0);
  goto L217;

  L251:
  x1 = XEXP (x0, 1);
  if (GET_MODE (x1) == DFmode && GET_CODE (x1) == FLOAT_EXTEND && 1)
    goto L252;
  if (general_operand (x1, DFmode))
    {
      ro[1] = x1;
      return 45;
    }
  x1 = XEXP (x0, 0);
  goto L304;

  L252:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SFmode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	return 54;
      }
  x1 = XEXP (x0, 0);
  goto L304;

  L305:
  x1 = XEXP (x0, 1);
  if (GET_MODE (x1) != DFmode)
    {
      x1 = XEXP (x0, 0);
      goto L1037;
    }
  switch (GET_CODE (x1))
    {
    case FLOAT:
      goto L306;
    case NEG:
      goto L519;
    case ABS:
      goto L532;
    case SQRT:
      goto L545;
    case UNSPEC:
      if (XINT (x1, 1) == 1 && XVECLEN (x1, 0) == 1 && 1)
	goto L558;
      if (XINT (x1, 1) == 2 && XVECLEN (x1, 0) == 1 && 1)
	goto L571;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L306:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, DImode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	return 70;
      }
  L314:
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	return 72;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L519:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == DFmode && GET_CODE (x2) == FLOAT_EXTEND && 1)
    goto L520;
  if (general_operand (x2, DFmode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	return 116;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L520:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SFmode))
    {
      ro[1] = x3;
      if (TARGET_80387)
	return 117;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L532:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == DFmode && GET_CODE (x2) == FLOAT_EXTEND && 1)
    goto L533;
  if (general_operand (x2, DFmode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	return 119;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L533:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SFmode))
    {
      ro[1] = x3;
      if (TARGET_80387)
	return 120;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L545:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == DFmode && GET_CODE (x2) == FLOAT_EXTEND && 1)
    goto L546;
  if (general_operand (x2, DFmode))
    {
      ro[1] = x2;
      if (TARGET_80387 && (TARGET_IEEE_FP || flag_fast_math))
	return 122;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L546:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SFmode))
    {
      ro[1] = x3;
      if (TARGET_80387 && (TARGET_IEEE_FP || flag_fast_math))
	return 123;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L558:
  x2 = XVECEXP (x1, 0, 0);
  if (GET_MODE (x2) != DFmode)
    {
      x1 = XEXP (x0, 0);
      goto L1037;
    }
  if (GET_CODE (x2) == FLOAT_EXTEND && 1)
    goto L559;
  if (register_operand (x2, DFmode))
    {
      ro[1] = x2;
      if (TARGET_80387 && (TARGET_IEEE_FP || flag_fast_math))
	return 124;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L559:
  x3 = XEXP (x2, 0);
  if (register_operand (x3, SFmode))
    {
      ro[1] = x3;
      if (TARGET_80387 && (TARGET_IEEE_FP || flag_fast_math))
	return 126;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L571:
  x2 = XVECEXP (x1, 0, 0);
  if (GET_MODE (x2) != DFmode)
    {
      x1 = XEXP (x0, 0);
      goto L1037;
    }
  if (GET_CODE (x2) == FLOAT_EXTEND && 1)
    goto L572;
  if (register_operand (x2, DFmode))
    {
      ro[1] = x2;
      if (TARGET_80387 && (TARGET_IEEE_FP || flag_fast_math))
	return 127;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L572:
  x3 = XEXP (x2, 0);
  if (register_operand (x3, SFmode))
    {
      ro[1] = x3;
      if (TARGET_80387 && (TARGET_IEEE_FP || flag_fast_math))
	return 129;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L221:
  x1 = XEXP (x0, 1);
  if (general_operand (x1, DImode))
    {
      ro[1] = x1;
      return 46;
    }
  x1 = XEXP (x0, 0);
  goto L223;

  L321:
  x1 = XEXP (x0, 1);
  switch (GET_MODE (x1))
    {
    case DImode:
      switch (GET_CODE (x1))
	{
	case PLUS:
	  goto L322;
	case MINUS:
	  goto L345;
	case NEG:
	  goto L495;
	}
    }
  if (general_operand (x1, DImode))
    {
      ro[1] = x1;
      return 47;
    }
  x1 = XEXP (x0, 0);
  goto L586;

  L322:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, DImode))
    {
      ro[1] = x2;
      goto L323;
    }
  x1 = XEXP (x0, 0);
  goto L586;

  L323:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, DImode))
    {
      ro[2] = x2;
      return 74;
    }
  x1 = XEXP (x0, 0);
  goto L586;

  L345:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, DImode))
    {
      ro[1] = x2;
      goto L346;
    }
  x1 = XEXP (x0, 0);
  goto L586;

  L346:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, DImode))
    {
      ro[2] = x2;
      return 81;
    }
  x1 = XEXP (x0, 0);
  goto L586;

  L495:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, DImode))
    {
      ro[1] = x2;
      return 111;
    }
  x1 = XEXP (x0, 0);
  goto L586;

  L587:
  x1 = XEXP (x0, 1);
  if (GET_MODE (x1) != DImode)
    {
      x1 = XEXP (x0, 0);
      goto L1037;
    }
  switch (GET_CODE (x1))
    {
    case ASHIFT:
      goto L588;
    case ASHIFTRT:
      goto L616;
    case LSHIFTRT:
      goto L644;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L588:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, DImode))
    {
      ro[1] = x2;
      goto L589;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L589:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && 1)
    {
      ro[2] = x2;
      return 134;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L616:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, DImode))
    {
      ro[1] = x2;
      goto L617;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L617:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && 1)
    {
      ro[2] = x2;
      return 140;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L644:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, DImode))
    {
      ro[1] = x2;
      goto L645;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L645:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && 1)
    {
      ro[2] = x2;
      return 146;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L2:
  x1 = XEXP (x0, 1);
  switch (GET_MODE (x1))
    {
    case SImode:
      if (nonimmediate_operand (x1, SImode))
	{
	  ro[0] = x1;
	  return 0;
	}
      break;
    case HImode:
      if (GET_CODE (x1) == AND && 1)
	goto L162;
      if (nonimmediate_operand (x1, HImode))
	{
	  ro[0] = x1;
	  return 2;
	}
      break;
    case QImode:
      if (GET_CODE (x1) == AND && 1)
	goto L167;
      if (nonimmediate_operand (x1, QImode))
	{
	  ro[0] = x1;
	  return 4;
	}
      break;
    case SFmode:
      if (pnum_clobbers != 0 && register_operand (x1, SFmode))
	{
	  ro[0] = x1;
	  if (TARGET_80387 && ! TARGET_IEEE_FP)
	    {
	      *pnum_clobbers = 1;
	      return 6;
	    }
	  }
      break;
    case DFmode:
      if (pnum_clobbers != 0 && register_operand (x1, DFmode))
	{
	  ro[0] = x1;
	  if (TARGET_80387 && ! TARGET_IEEE_FP)
	    {
	      *pnum_clobbers = 1;
	      return 8;
	    }
	  }
      break;
    case CCmode:
      switch (GET_CODE (x1))
	{
	case COMPARE:
	  goto L30;
	}
      break;
    case CCFPEQmode:
      switch (GET_CODE (x1))
	{
	case COMPARE:
	  goto L96;
	}
    }
  switch (GET_CODE (x1))
    {
    case AND:
      if (GET_MODE (x1) == SImode && 1)
	goto L157;
      break;
    case ZERO_EXTRACT:
      goto L715;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L162:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, HImode))
    {
      ro[0] = x2;
      goto L163;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L163:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      return 29;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L167:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, QImode))
    {
      ro[0] = x2;
      goto L168;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L168:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      return 30;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L30:
  x2 = XEXP (x1, 0);
  switch (GET_MODE (x2))
    {
    case SImode:
      if (nonimmediate_operand (x2, SImode))
	{
	  ro[0] = x2;
	  goto L31;
	}
      break;
    case HImode:
      if (nonimmediate_operand (x2, HImode))
	{
	  ro[0] = x2;
	  goto L36;
	}
      break;
    case QImode:
      if (nonimmediate_operand (x2, QImode))
	{
	  ro[0] = x2;
	  goto L41;
	}
      break;
    case DFmode:
      if (register_operand (x2, DFmode))
	{
	  ro[0] = x2;
	  goto L68;
	}
      break;
    case SFmode:
      if (register_operand (x2, SFmode))
	{
	  ro[0] = x2;
	  goto L139;
	}
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L31:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      return 10;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L36:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, HImode))
    {
      ro[1] = x2;
      return 12;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L41:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, QImode))
    {
      ro[1] = x2;
      return 14;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L68:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) != DFmode)
    {
      x1 = XEXP (x0, 0);
      goto L1037;
    }
  switch (GET_CODE (x2))
    {
    case FLOAT:
      goto L69;
    case FLOAT_EXTEND:
      goto L84;
    case SUBREG:
    case REG:
    case MEM:
      if (pnum_clobbers != 0 && nonimmediate_operand (x2, DFmode))
	{
	  ro[1] = x2;
	  if (TARGET_80387)
	    {
	      *pnum_clobbers = 1;
	      return 16;
	    }
	  }
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L69:
  x3 = XEXP (x2, 0);
  if (pnum_clobbers != 0 && nonimmediate_operand (x3, SImode))
    {
      ro[1] = x3;
      if (TARGET_80387)
	{
	  *pnum_clobbers = 1;
	  return 17;
	}
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L84:
  x3 = XEXP (x2, 0);
  if (pnum_clobbers != 0 && nonimmediate_operand (x3, SFmode))
    {
      ro[1] = x3;
      if (TARGET_80387)
	{
	  *pnum_clobbers = 1;
	  return 18;
	}
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L139:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) != SFmode)
    {
      x1 = XEXP (x0, 0);
      goto L1037;
    }
  if (GET_CODE (x2) == FLOAT && 1)
    goto L140;
  if (pnum_clobbers != 0 && nonimmediate_operand (x2, SFmode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	{
	  *pnum_clobbers = 1;
	  return 21;
	}
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L140:
  x3 = XEXP (x2, 0);
  if (pnum_clobbers != 0 && nonimmediate_operand (x3, SImode))
    {
      ro[1] = x3;
      if (TARGET_80387)
	{
	  *pnum_clobbers = 1;
	  return 22;
	}
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L96:
  x2 = XEXP (x1, 0);
  switch (GET_MODE (x2))
    {
    case DFmode:
      if (register_operand (x2, DFmode))
	{
	  ro[0] = x2;
	  goto L111;
	}
      break;
    case SFmode:
      if (register_operand (x2, SFmode))
	{
	  ro[0] = x2;
	  goto L153;
	}
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L111:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) != DFmode)
    {
      x1 = XEXP (x0, 0);
      goto L1037;
    }
  if (GET_CODE (x2) == FLOAT_EXTEND && 1)
    goto L112;
  if (pnum_clobbers != 0 && register_operand (x2, DFmode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	{
	  *pnum_clobbers = 1;
	  return 19;
	}
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L112:
  x3 = XEXP (x2, 0);
  if (pnum_clobbers != 0 && register_operand (x3, SFmode))
    {
      ro[1] = x3;
      if (TARGET_80387)
	{
	  *pnum_clobbers = 1;
	  return 20;
	}
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L153:
  x2 = XEXP (x1, 1);
  if (pnum_clobbers != 0 && register_operand (x2, SFmode))
    {
      ro[1] = x2;
      if (TARGET_80387)
	{
	  *pnum_clobbers = 1;
	  return 23;
	}
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L157:
  x2 = XEXP (x1, 0);
  if (general_operand (x2, SImode))
    {
      ro[0] = x2;
      goto L158;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L158:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      return 28;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L715:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, SImode))
    {
      ro[0] = x2;
      goto L716;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L716:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == 1 && 1)
    goto L717;
  x1 = XEXP (x0, 0);
  goto L1037;

  L717:
  x2 = XEXP (x1, 2);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      if (GET_CODE (operands[1]) != CONST_INT)
	return 159;
      }
  x1 = XEXP (x0, 0);
  goto L1037;

  L188:
  x2 = XEXP (x1, 0);
  switch (GET_MODE (x2))
    {
    case HImode:
      if (general_operand (x2, HImode))
	{
	  ro[0] = x2;
	  goto L189;
	}
      break;
    case QImode:
      if (general_operand (x2, QImode))
	{
	  ro[0] = x2;
	  goto L199;
	}
    }
  goto L1037;

  L189:
  x1 = XEXP (x0, 1);
  if (general_operand (x1, HImode))
    {
      ro[1] = x1;
      return 37;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L199:
  x1 = XEXP (x0, 1);
  if (general_operand (x1, QImode))
    {
      ro[1] = x1;
      return 40;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L971:
  x1 = XEXP (x0, 1);
  switch (GET_CODE (x1))
    {
    case MINUS:
      if (GET_MODE (x1) == SImode && 1)
	goto L972;
      break;
    case IF_THEN_ELSE:
      goto L771;
    case LABEL_REF:
      goto L951;
    }
  L954:
  if (general_operand (x1, SImode))
    {
      ro[0] = x1;
      return 211;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L972:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == REG && XINT (x2, 0) == 3 && 1)
    goto L973;
  x1 = XEXP (x0, 0);
  goto L1037;

  L973:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == MEM && 1)
    goto L974;
  x1 = XEXP (x0, 0);
  goto L1037;

  L974:
  x3 = XEXP (x2, 0);
  if (GET_MODE (x3) == SImode && GET_CODE (x3) == PLUS && 1)
    goto L975;
  x1 = XEXP (x0, 0);
  goto L1037;

  L975:
  x4 = XEXP (x3, 0);
  if (GET_MODE (x4) == SImode && GET_CODE (x4) == MULT && 1)
    goto L976;
  x1 = XEXP (x0, 0);
  goto L1037;

  L976:
  x5 = XEXP (x4, 0);
  if (register_operand (x5, SImode))
    {
      ro[0] = x5;
      goto L977;
    }
  x1 = XEXP (x0, 0);
  goto L1037;

  L977:
  x5 = XEXP (x4, 1);
  if (GET_CODE (x5) == CONST_INT && XWINT (x5, 0) == 4 && 1)
    goto L978;
  x1 = XEXP (x0, 0);
  goto L1037;

  L978:
  x4 = XEXP (x3, 1);
  if (GET_CODE (x4) == LABEL_REF && 1)
    goto L979;
  x1 = XEXP (x0, 0);
  goto L1037;

  L979:
  x5 = XEXP (x4, 0);
  if (pnum_clobbers != 0 && 1)
    {
      ro[1] = x5;
      *pnum_clobbers = 1;
      return 213;
    }
  x1 = XEXP (x0, 0);
  goto L1037;
 L771:
  tem = recog_1 (x0, insn, pnum_clobbers);
  if (tem >= 0) return tem;
  x1 = XEXP (x0, 0);
  goto L1037;

  L951:
  x2 = XEXP (x1, 0);
  ro[0] = x2;
  return 210;

  L1038:
  x1 = XEXP (x0, 1);
  if (GET_CODE (x1) == CALL && 1)
    goto L1039;
  x1 = XEXP (x0, 0);
  goto L1102;

  L1039:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) != QImode)
    {
      x1 = XEXP (x0, 0);
      goto L1102;
    }
  if (indirect_operand (x2, QImode))
    {
      ro[1] = x2;
      goto L1040;
    }
  L1044:
  if (GET_CODE (x2) == MEM && 1)
    goto L1045;
  x1 = XEXP (x0, 0);
  goto L1102;

  L1040:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[2] = x2;
      return 225;
    }
  x2 = XEXP (x1, 0);
  goto L1044;

  L1045:
  x3 = XEXP (x2, 0);
  if (symbolic_operand (x3, SImode))
    {
      ro[1] = x3;
      goto L1046;
    }
  x1 = XEXP (x0, 0);
  goto L1102;

  L1046:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[2] = x2;
      if (!HALF_PIC_P ())
	return 226;
      }
  x1 = XEXP (x0, 0);
  goto L1102;

  L1103:
  x1 = XEXP (x0, 1);
  if (GET_MODE (x1) == SImode && GET_CODE (x1) == PLUS && 1)
    goto L1104;
  goto ret0;

  L1104:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == FFS && 1)
    goto L1105;
  goto ret0;

  L1105:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SImode))
    {
      ro[1] = x3;
      goto L1106;
    }
  goto ret0;

  L1106:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == -1 && 1)
    return 235;
  goto ret0;

  L1109:
  x1 = XEXP (x0, 1);
  if (GET_MODE (x1) == HImode && GET_CODE (x1) == PLUS && 1)
    goto L1110;
  goto ret0;

  L1110:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == HImode && GET_CODE (x2) == FFS && 1)
    goto L1111;
  goto ret0;

  L1111:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SImode))
    {
      ro[1] = x3;
      goto L1112;
    }
  goto ret0;

  L1112:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CONST_INT && XWINT (x2, 0) == -1 && 1)
    return 237;
  goto ret0;

  L1115:
  x1 = XEXP (x0, 1);
  if (binary_387_op (x1, DFmode))
    {
      ro[3] = x1;
      goto L1121;
    }
  goto ret0;

  L1121:
  x2 = XEXP (x1, 0);
  switch (GET_MODE (x2))
    {
    case DFmode:
      switch (GET_CODE (x2))
	{
	case FLOAT:
	  goto L1122;
	case FLOAT_EXTEND:
	  goto L1128;
	}
    }
  if (general_operand (x2, DFmode))
    {
      ro[1] = x2;
      goto L1134;
    }
  goto ret0;

  L1122:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SImode))
    {
      ro[1] = x3;
      goto L1123;
    }
  goto ret0;

  L1123:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, DFmode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 239;
      }
  goto ret0;

  L1128:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SFmode))
    {
      ro[1] = x3;
      goto L1129;
    }
  goto ret0;

  L1129:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, DFmode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 240;
      }
  goto ret0;

  L1134:
  x2 = XEXP (x1, 1);
  switch (GET_MODE (x2))
    {
    case DFmode:
      switch (GET_CODE (x2))
	{
	case FLOAT:
	  goto L1135;
	case FLOAT_EXTEND:
	  goto L1141;
	}
    }
  if (general_operand (x2, DFmode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 238;
      }
  goto ret0;

  L1135:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SImode))
    {
      ro[2] = x3;
      if (TARGET_80387)
	return 241;
      }
  goto ret0;

  L1141:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SFmode))
    {
      ro[2] = x3;
      if (TARGET_80387)
	return 242;
      }
  goto ret0;

  L1144:
  x1 = XEXP (x0, 1);
  if (binary_387_op (x1, SFmode))
    {
      ro[3] = x1;
      goto L1150;
    }
  goto ret0;

  L1150:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == SFmode && GET_CODE (x2) == FLOAT && 1)
    goto L1151;
  if (general_operand (x2, SFmode))
    {
      ro[1] = x2;
      goto L1157;
    }
  goto ret0;

  L1151:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SImode))
    {
      ro[1] = x3;
      goto L1152;
    }
  goto ret0;

  L1152:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SFmode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 244;
      }
  goto ret0;

  L1157:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SFmode && GET_CODE (x2) == FLOAT && 1)
    goto L1158;
  if (general_operand (x2, SFmode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 243;
      }
  goto ret0;

  L1158:
  x3 = XEXP (x2, 0);
  if (general_operand (x3, SImode))
    {
      ro[2] = x3;
      if (TARGET_80387)
	return 245;
      }
  goto ret0;
 ret0: return -1;
}

int
recog_3 (x0, insn, pnum_clobbers)
     register rtx x0;
     rtx insn;
     int *pnum_clobbers;
{
  register rtx *ro = &recog_operand[0];
  register rtx x1, x2, x3, x4, x5, x6;
  int tem;

  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  switch (GET_MODE (x2))
    {
    case DFmode:
      if (register_operand (x2, DFmode))
	{
	  ro[0] = x2;
	  goto L212;
	}
      break;
    case SImode:
      if (general_operand (x2, SImode))
	{
	  ro[0] = x2;
	  goto L280;
	}
    L405:
      if (register_operand (x2, SImode))
	{
	  ro[0] = x2;
	  goto L406;
	}
      break;
    case HImode:
      if (register_operand (x2, HImode))
	{
	  ro[0] = x2;
	  goto L417;
	}
      break;
    case DImode:
      if (register_operand (x2, DImode))
	{
	  ro[0] = x2;
	  goto L593;
	}
    }
  switch (GET_CODE (x2))
    {
    case CC0:
      goto L12;
    case PC:
      goto L958;
    }
  L1015:
  ro[0] = x2;
  goto L1016;
  L1161:
  if (register_operand (x2, SImode))
    {
      ro[0] = x2;
      goto L1162;
    }
  goto ret0;

  L212:
  x2 = XEXP (x1, 1);
  if (register_operand (x2, DFmode))
    {
      ro[1] = x2;
      goto L213;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L213:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == SET && 1)
    goto L214;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L214:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[1]) && 1)
    goto L215;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L215:
  x2 = XEXP (x1, 1);
  if (rtx_equal_p (x2, ro[0]) && 1)
    return 44;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L280:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == FIX && 1)
    goto L281;
  x2 = XEXP (x1, 0);
  goto L405;

  L281:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) != FIX)
    {
      x2 = XEXP (x1, 0);
    goto L405;
    }
  switch (GET_MODE (x3))
    {
    case DFmode:
      goto L282;
    case SFmode:
      goto L295;
    }
  x2 = XEXP (x1, 0);
  goto L405;

  L282:
  x4 = XEXP (x3, 0);
  if (register_operand (x4, DFmode))
    {
      ro[1] = x4;
      goto L283;
    }
  x2 = XEXP (x1, 0);
  goto L405;

  L283:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L284;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L405;

  L284:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 64;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L405;

  L295:
  x4 = XEXP (x3, 0);
  if (register_operand (x4, SFmode))
    {
      ro[1] = x4;
      goto L296;
    }
  x2 = XEXP (x1, 0);
  goto L405;

  L296:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L297;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L405;

  L297:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 65;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L405;

  L406:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) != SImode)
    {
      x2 = XEXP (x1, 0);
      goto L1015;
    }
  switch (GET_CODE (x2))
    {
    case DIV:
      goto L407;
    case UDIV:
      goto L429;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L407:
  x3 = XEXP (x2, 0);
  if (register_operand (x3, SImode))
    {
      ro[1] = x3;
      goto L408;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L408:
  x3 = XEXP (x2, 1);
  if (general_operand (x3, SImode))
    {
      ro[2] = x3;
      goto L409;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L409:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == SET && 1)
    goto L410;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L410:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, SImode))
    {
      ro[3] = x2;
      goto L411;
    }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L411:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == MOD && 1)
    goto L412;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L412:
  x3 = XEXP (x2, 0);
  if (rtx_equal_p (x3, ro[1]) && 1)
    goto L413;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L413:
  x3 = XEXP (x2, 1);
  if (rtx_equal_p (x3, ro[2]) && 1)
    return 98;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L429:
  x3 = XEXP (x2, 0);
  if (register_operand (x3, SImode))
    {
      ro[1] = x3;
      goto L430;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L430:
  x3 = XEXP (x2, 1);
  if (general_operand (x3, SImode))
    {
      ro[2] = x3;
      goto L431;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L431:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == SET && 1)
    goto L432;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L432:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, SImode))
    {
      ro[3] = x2;
      goto L433;
    }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L433:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == UMOD && 1)
    goto L434;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L434:
  x3 = XEXP (x2, 0);
  if (rtx_equal_p (x3, ro[1]) && 1)
    goto L435;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L435:
  x3 = XEXP (x2, 1);
  if (rtx_equal_p (x3, ro[2]) && 1)
    return 100;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L417:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) != HImode)
    {
      x2 = XEXP (x1, 0);
      goto L1015;
    }
  switch (GET_CODE (x2))
    {
    case DIV:
      goto L418;
    case UDIV:
      goto L440;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L418:
  x3 = XEXP (x2, 0);
  if (register_operand (x3, HImode))
    {
      ro[1] = x3;
      goto L419;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L419:
  x3 = XEXP (x2, 1);
  if (general_operand (x3, HImode))
    {
      ro[2] = x3;
      goto L420;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L420:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == SET && 1)
    goto L421;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L421:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, HImode))
    {
      ro[3] = x2;
      goto L422;
    }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L422:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == HImode && GET_CODE (x2) == MOD && 1)
    goto L423;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L423:
  x3 = XEXP (x2, 0);
  if (rtx_equal_p (x3, ro[1]) && 1)
    goto L424;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L424:
  x3 = XEXP (x2, 1);
  if (rtx_equal_p (x3, ro[2]) && 1)
    return 99;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L440:
  x3 = XEXP (x2, 0);
  if (register_operand (x3, HImode))
    {
      ro[1] = x3;
      goto L441;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L441:
  x3 = XEXP (x2, 1);
  if (general_operand (x3, HImode))
    {
      ro[2] = x3;
      goto L442;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L442:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == SET && 1)
    goto L443;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L443:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, HImode))
    {
      ro[3] = x2;
      goto L444;
    }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L444:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == HImode && GET_CODE (x2) == UMOD && 1)
    goto L445;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L445:
  x3 = XEXP (x2, 0);
  if (rtx_equal_p (x3, ro[1]) && 1)
    goto L446;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L446:
  x3 = XEXP (x2, 1);
  if (rtx_equal_p (x3, ro[2]) && 1)
    return 101;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L593:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) != DImode)
    {
      x2 = XEXP (x1, 0);
      goto L1015;
    }
  switch (GET_CODE (x2))
    {
    case ASHIFT:
      goto L594;
    case ASHIFTRT:
      goto L622;
    case LSHIFTRT:
      goto L650;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L594:
  x3 = XEXP (x2, 0);
  if (register_operand (x3, DImode))
    {
      ro[1] = x3;
      goto L595;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L595:
  x3 = XEXP (x2, 1);
  if (register_operand (x3, QImode))
    {
      ro[2] = x3;
      goto L596;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L596:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L597;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L597:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[2]) && 1)
    return 135;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L622:
  x3 = XEXP (x2, 0);
  if (register_operand (x3, DImode))
    {
      ro[1] = x3;
      goto L623;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L623:
  x3 = XEXP (x2, 1);
  if (register_operand (x3, QImode))
    {
      ro[2] = x3;
      goto L624;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L624:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L625;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L625:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[2]) && 1)
    return 141;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L650:
  x3 = XEXP (x2, 0);
  if (register_operand (x3, DImode))
    {
      ro[1] = x3;
      goto L651;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L651:
  x3 = XEXP (x2, 1);
  if (register_operand (x3, QImode))
    {
      ro[2] = x3;
      goto L652;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L652:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L653;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L653:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[2]) && 1)
    return 147;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L12:
  x2 = XEXP (x1, 1);
  switch (GET_MODE (x2))
    {
    case SFmode:
      if (register_operand (x2, SFmode))
	{
	  ro[0] = x2;
	  goto L13;
	}
      break;
    case DFmode:
      if (register_operand (x2, DFmode))
	{
	  ro[0] = x2;
	  goto L22;
	}
      break;
    case CCmode:
      switch (GET_CODE (x2))
	{
	case COMPARE:
	  goto L46;
	}
      break;
    case CCFPEQmode:
      if (GET_CODE (x2) == COMPARE && 1)
	goto L89;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L13:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L14;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L14:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[1] = x2;
      if (TARGET_80387 && ! TARGET_IEEE_FP)
	return 6;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L22:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L23;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L23:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[1] = x2;
      if (TARGET_80387 && ! TARGET_IEEE_FP)
	return 8;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L46:
  x3 = XEXP (x2, 0);
  switch (GET_MODE (x3))
    {
    case DFmode:
      if (register_operand (x3, DFmode))
	{
	  ro[0] = x3;
	  goto L60;
	}
      break;
    case SFmode:
      if (register_operand (x3, SFmode))
	{
	  ro[0] = x3;
	  goto L131;
	}
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L60:
  x3 = XEXP (x2, 1);
  if (GET_MODE (x3) != DFmode)
    {
      x2 = XEXP (x1, 0);
      goto L1015;
    }
  switch (GET_CODE (x3))
    {
    case FLOAT:
      goto L61;
    case FLOAT_EXTEND:
      goto L76;
    case SUBREG:
    case REG:
    case MEM:
      if (nonimmediate_operand (x3, DFmode))
	{
	  ro[1] = x3;
	  goto L48;
	}
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L61:
  x4 = XEXP (x3, 0);
  if (nonimmediate_operand (x4, SImode))
    {
      ro[1] = x4;
      goto L62;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L62:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L63;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L63:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 17;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L76:
  x4 = XEXP (x3, 0);
  if (nonimmediate_operand (x4, SFmode))
    {
      ro[1] = x4;
      goto L77;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L77:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L78;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L78:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 18;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L48:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L49;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L49:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 16;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L131:
  x3 = XEXP (x2, 1);
  if (GET_MODE (x3) != SFmode)
    {
      x2 = XEXP (x1, 0);
      goto L1015;
    }
  if (GET_CODE (x3) == FLOAT && 1)
    goto L132;
  if (nonimmediate_operand (x3, SFmode))
    {
      ro[1] = x3;
      goto L119;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L132:
  x4 = XEXP (x3, 0);
  if (nonimmediate_operand (x4, SImode))
    {
      ro[1] = x4;
      goto L133;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L133:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L134;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L134:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 22;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L119:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L120;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L120:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 21;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L89:
  x3 = XEXP (x2, 0);
  switch (GET_MODE (x3))
    {
    case DFmode:
      if (register_operand (x3, DFmode))
	{
	  ro[0] = x3;
	  goto L103;
	}
      break;
    case SFmode:
      if (register_operand (x3, SFmode))
	{
	  ro[0] = x3;
	  goto L146;
	}
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L103:
  x3 = XEXP (x2, 1);
  if (GET_MODE (x3) != DFmode)
    {
      x2 = XEXP (x1, 0);
      goto L1015;
    }
  if (GET_CODE (x3) == FLOAT_EXTEND && 1)
    goto L104;
  if (register_operand (x3, DFmode))
    {
      ro[1] = x3;
      goto L91;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L104:
  x4 = XEXP (x3, 0);
  if (register_operand (x4, SFmode))
    {
      ro[1] = x4;
      goto L105;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L105:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L106;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L106:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 20;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L91:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L92;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L92:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 19;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L146:
  x3 = XEXP (x2, 1);
  if (register_operand (x3, SFmode))
    {
      ro[1] = x3;
      goto L147;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L147:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L148;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L148:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      if (TARGET_80387)
	return 23;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L958:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == MINUS && 1)
    goto L959;
  if (general_operand (x2, SImode))
    {
      ro[0] = x2;
      goto L984;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L959:
  x3 = XEXP (x2, 0);
  if (GET_MODE (x3) == SImode && GET_CODE (x3) == REG && XINT (x3, 0) == 3 && 1)
    goto L960;
  x2 = XEXP (x1, 0);
  goto L1015;

  L960:
  x3 = XEXP (x2, 1);
  if (GET_MODE (x3) == SImode && GET_CODE (x3) == MEM && 1)
    goto L961;
  x2 = XEXP (x1, 0);
  goto L1015;

  L961:
  x4 = XEXP (x3, 0);
  if (GET_MODE (x4) == SImode && GET_CODE (x4) == PLUS && 1)
    goto L962;
  x2 = XEXP (x1, 0);
  goto L1015;

  L962:
  x5 = XEXP (x4, 0);
  if (GET_MODE (x5) == SImode && GET_CODE (x5) == MULT && 1)
    goto L963;
  x2 = XEXP (x1, 0);
  goto L1015;

  L963:
  x6 = XEXP (x5, 0);
  if (register_operand (x6, SImode))
    {
      ro[0] = x6;
      goto L964;
    }
  x2 = XEXP (x1, 0);
  goto L1015;

  L964:
  x6 = XEXP (x5, 1);
  if (GET_CODE (x6) == CONST_INT && XWINT (x6, 0) == 4 && 1)
    goto L965;
  x2 = XEXP (x1, 0);
  goto L1015;

  L965:
  x5 = XEXP (x4, 1);
  if (GET_CODE (x5) == LABEL_REF && 1)
    goto L966;
  x2 = XEXP (x1, 0);
  goto L1015;

  L966:
  x6 = XEXP (x5, 0);
  ro[1] = x6;
  goto L967;

  L967:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L968;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L968:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, SImode))
    {
      ro[2] = x2;
      return 213;
    }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L984:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == USE && 1)
    goto L985;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L985:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == LABEL_REF && 1)
    goto L986;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1015;

  L986:
  x3 = XEXP (x2, 0);
  ro[1] = x3;
  return 214;

  L1016:
  x2 = XEXP (x1, 1);
  if (GET_CODE (x2) == CALL && 1)
    goto L1028;
  x2 = XEXP (x1, 0);
  goto L1161;

  L1028:
  x3 = XEXP (x2, 0);
  if (GET_MODE (x3) != QImode)
    {
      x2 = XEXP (x1, 0);
      goto L1161;
    }
  if (GET_CODE (x3) == MEM && 1)
    goto L1029;
  L1017:
  if (indirect_operand (x3, QImode))
    {
      ro[1] = x3;
      goto L1018;
    }
  x2 = XEXP (x1, 0);
  goto L1161;

  L1029:
  x4 = XEXP (x3, 0);
  if (symbolic_operand (x4, SImode))
    {
      ro[1] = x4;
      goto L1030;
    }
  goto L1017;

  L1030:
  x3 = XEXP (x2, 1);
  if (general_operand (x3, SImode))
    {
      ro[2] = x3;
      goto L1031;
    }
  x3 = XEXP (x2, 0);
  goto L1017;

  L1031:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == SET && 1)
    goto L1032;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 1);
  x3 = XEXP (x2, 0);
  goto L1017;

  L1032:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == REG && XINT (x2, 0) == 7 && 1)
    goto L1033;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 1);
  x3 = XEXP (x2, 0);
  goto L1017;

  L1033:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == PLUS && 1)
    goto L1034;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 1);
  x3 = XEXP (x2, 0);
  goto L1017;

  L1034:
  x3 = XEXP (x2, 0);
  if (GET_MODE (x3) == SImode && GET_CODE (x3) == REG && XINT (x3, 0) == 7 && 1)
    goto L1035;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 1);
  x3 = XEXP (x2, 0);
  goto L1017;

  L1035:
  x3 = XEXP (x2, 1);
  if (immediate_operand (x3, SImode))
    {
      ro[4] = x3;
      if (!HALF_PIC_P ())
	return 223;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 1);
  x3 = XEXP (x2, 0);
  goto L1017;

  L1018:
  x3 = XEXP (x2, 1);
  if (general_operand (x3, SImode))
    {
      ro[2] = x3;
      goto L1019;
    }
  x2 = XEXP (x1, 0);
  goto L1161;

  L1019:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == SET && 1)
    goto L1020;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1161;

  L1020:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == REG && XINT (x2, 0) == 7 && 1)
    goto L1021;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1161;

  L1021:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == PLUS && 1)
    goto L1022;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1161;

  L1022:
  x3 = XEXP (x2, 0);
  if (GET_MODE (x3) == SImode && GET_CODE (x3) == REG && XINT (x3, 0) == 7 && 1)
    goto L1023;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1161;

  L1023:
  x3 = XEXP (x2, 1);
  if (immediate_operand (x3, SImode))
    {
      ro[4] = x3;
      return 222;
    }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L1161;

  L1162:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == UNSPEC && XINT (x2, 1) == 0 && XVECLEN (x2, 0) == 3 && 1)
    goto L1163;
  goto ret0;

  L1163:
  x3 = XVECEXP (x2, 0, 0);
  if (GET_MODE (x3) == BLKmode && GET_CODE (x3) == MEM && 1)
    goto L1164;
  goto ret0;

  L1164:
  x4 = XEXP (x3, 0);
  if (address_operand (x4, SImode))
    {
      ro[1] = x4;
      goto L1165;
    }
  goto ret0;

  L1165:
  x3 = XVECEXP (x2, 0, 1);
  if (register_operand (x3, QImode))
    {
      ro[2] = x3;
      goto L1166;
    }
  goto ret0;

  L1166:
  x3 = XVECEXP (x2, 0, 2);
  if (immediate_operand (x3, SImode))
    {
      ro[3] = x3;
      goto L1167;
    }
  goto ret0;

  L1167:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L1168;
  goto ret0;

  L1168:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[1]) && 1)
    return 247;
  goto ret0;
 ret0: return -1;
}

int
recog (x0, insn, pnum_clobbers)
     register rtx x0;
     rtx insn;
     int *pnum_clobbers;
{
  register rtx *ro = &recog_operand[0];
  register rtx x1, x2, x3, x4, x5, x6;
  int tem;

  L0:
  switch (GET_CODE (x0))
    {
    case SET:
      goto L170;
    case PARALLEL:
      if (XVECLEN (x0, 0) == 2 && 1)
	goto L10;
      if (XVECLEN (x0, 0) == 3 && 1)
	goto L258;
      if (XVECLEN (x0, 0) == 6 && 1)
	goto L1050;
      break;
    case CALL:
      goto L1007;
    case RETURN:
      if (simple_386_epilogue ())
	return 227;
      break;
    case CONST_INT:
      if (XWINT (x0, 0) == 0 && 1)
	return 228;
    }
  goto ret0;
 L170:
  return recog_2 (x0, insn, pnum_clobbers);

  L10:
  x1 = XVECEXP (x0, 0, 0);
  switch (GET_CODE (x1))
    {
    case SET:
      goto L211;
    case CALL:
      goto L998;
    }
  goto ret0;
 L211:
  return recog_3 (x0, insn, pnum_clobbers);

  L998:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) != QImode)
    goto ret0;
  if (GET_CODE (x2) == MEM && 1)
    goto L999;
  L989:
  if (indirect_operand (x2, QImode))
    {
      ro[0] = x2;
      goto L990;
    }
  goto ret0;

  L999:
  x3 = XEXP (x2, 0);
  if (symbolic_operand (x3, SImode))
    {
      ro[0] = x3;
      goto L1000;
    }
  goto L989;

  L1000:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L1001;
    }
  x2 = XEXP (x1, 0);
  goto L989;

  L1001:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == SET && 1)
    goto L1002;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L989;

  L1002:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == REG && XINT (x2, 0) == 7 && 1)
    goto L1003;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L989;

  L1003:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == PLUS && 1)
    goto L1004;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L989;

  L1004:
  x3 = XEXP (x2, 0);
  if (GET_MODE (x3) == SImode && GET_CODE (x3) == REG && XINT (x3, 0) == 7 && 1)
    goto L1005;
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L989;

  L1005:
  x3 = XEXP (x2, 1);
  if (immediate_operand (x3, SImode))
    {
      ro[3] = x3;
      if (!HALF_PIC_P ())
	return 217;
      }
  x1 = XVECEXP (x0, 0, 0);
  x2 = XEXP (x1, 0);
  goto L989;

  L990:
  x2 = XEXP (x1, 1);
  if (general_operand (x2, SImode))
    {
      ro[1] = x2;
      goto L991;
    }
  goto ret0;

  L991:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == SET && 1)
    goto L992;
  goto ret0;

  L992:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == REG && XINT (x2, 0) == 7 && 1)
    goto L993;
  goto ret0;

  L993:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == SImode && GET_CODE (x2) == PLUS && 1)
    goto L994;
  goto ret0;

  L994:
  x3 = XEXP (x2, 0);
  if (GET_MODE (x3) == SImode && GET_CODE (x3) == REG && XINT (x3, 0) == 7 && 1)
    goto L995;
  goto ret0;

  L995:
  x3 = XEXP (x2, 1);
  if (immediate_operand (x3, SImode))
    {
      ro[3] = x3;
      return 216;
    }
  goto ret0;

  L258:
  x1 = XVECEXP (x0, 0, 0);
  if (GET_CODE (x1) == SET && 1)
    goto L259;
  goto ret0;

  L259:
  x2 = XEXP (x1, 0);
  if (GET_MODE (x2) == DImode && general_operand (x2, DImode))
    {
      ro[0] = x2;
      goto L260;
    }
  goto ret0;

  L260:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == DImode && GET_CODE (x2) == FIX && 1)
    goto L261;
  goto ret0;

  L261:
  x3 = XEXP (x2, 0);
  if (GET_CODE (x3) != FIX)
    goto ret0;
  switch (GET_MODE (x3))
    {
    case DFmode:
      goto L262;
    case SFmode:
      goto L272;
    }
  goto ret0;

  L262:
  x4 = XEXP (x3, 0);
  if (register_operand (x4, DFmode))
    {
      ro[1] = x4;
      goto L263;
    }
  goto ret0;

  L263:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L264;
  goto ret0;

  L264:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      goto L265;
    }
  goto ret0;

  L265:
  x1 = XVECEXP (x0, 0, 2);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L266;
  goto ret0;

  L266:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[1]) && 1)
    if (TARGET_80387)
      return 60;
  goto ret0;

  L272:
  x4 = XEXP (x3, 0);
  if (register_operand (x4, SFmode))
    {
      ro[1] = x4;
      goto L273;
    }
  goto ret0;

  L273:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L274;
  goto ret0;

  L274:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, HImode))
    {
      ro[2] = x2;
      goto L275;
    }
  goto ret0;

  L275:
  x1 = XVECEXP (x0, 0, 2);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L276;
  goto ret0;

  L276:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[1]) && 1)
    if (TARGET_80387)
      return 61;
  goto ret0;

  L1050:
  x1 = XVECEXP (x0, 0, 0);
  if (GET_CODE (x1) == SET && 1)
    goto L1051;
  goto ret0;

  L1051:
  x2 = XEXP (x1, 0);
  switch (GET_MODE (x2))
    {
    case BLKmode:
      if (GET_CODE (x2) == MEM && 1)
	goto L1052;
      break;
    case SImode:
      if (general_operand (x2, SImode))
	{
	  ro[0] = x2;
	  goto L1068;
	}
    }
  if (GET_CODE (x2) == CC0 && 1)
    goto L1086;
  goto ret0;

  L1052:
  x3 = XEXP (x2, 0);
  if (address_operand (x3, SImode))
    {
      ro[0] = x3;
      goto L1053;
    }
  goto ret0;

  L1053:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == BLKmode && GET_CODE (x2) == MEM && 1)
    goto L1054;
  goto ret0;

  L1054:
  x3 = XEXP (x2, 0);
  if (address_operand (x3, SImode))
    {
      ro[1] = x3;
      goto L1055;
    }
  goto ret0;

  L1055:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == USE && 1)
    goto L1056;
  goto ret0;

  L1056:
  x2 = XEXP (x1, 0);
  if (GET_CODE (x2) == CONST_INT && 1)
    {
      ro[2] = x2;
      goto L1057;
    }
  goto ret0;

  L1057:
  x1 = XVECEXP (x0, 0, 2);
  if (GET_CODE (x1) == USE && 1)
    goto L1058;
  goto ret0;

  L1058:
  x2 = XEXP (x1, 0);
  if (immediate_operand (x2, SImode))
    {
      ro[3] = x2;
      goto L1059;
    }
  goto ret0;

  L1059:
  x1 = XVECEXP (x0, 0, 3);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L1060;
  goto ret0;

  L1060:
  x2 = XEXP (x1, 0);
  if (scratch_operand (x2, SImode))
    {
      ro[4] = x2;
      goto L1061;
    }
  goto ret0;

  L1061:
  x1 = XVECEXP (x0, 0, 4);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L1062;
  goto ret0;

  L1062:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[0]) && 1)
    goto L1063;
  goto ret0;

  L1063:
  x1 = XVECEXP (x0, 0, 5);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L1064;
  goto ret0;

  L1064:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[1]) && 1)
    return 230;
  goto ret0;

  L1068:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == CCmode && GET_CODE (x2) == COMPARE && 1)
    goto L1069;
  goto ret0;

  L1069:
  x3 = XEXP (x2, 0);
  if (GET_MODE (x3) == BLKmode && GET_CODE (x3) == MEM && 1)
    goto L1070;
  goto ret0;

  L1070:
  x4 = XEXP (x3, 0);
  if (address_operand (x4, SImode))
    {
      ro[1] = x4;
      goto L1071;
    }
  goto ret0;

  L1071:
  x3 = XEXP (x2, 1);
  if (GET_MODE (x3) == BLKmode && GET_CODE (x3) == MEM && 1)
    goto L1072;
  goto ret0;

  L1072:
  x4 = XEXP (x3, 0);
  if (address_operand (x4, SImode))
    {
      ro[2] = x4;
      goto L1073;
    }
  goto ret0;

  L1073:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == USE && 1)
    goto L1074;
  goto ret0;

  L1074:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, SImode))
    {
      ro[3] = x2;
      goto L1075;
    }
  goto ret0;

  L1075:
  x1 = XVECEXP (x0, 0, 2);
  if (GET_CODE (x1) == USE && 1)
    goto L1076;
  goto ret0;

  L1076:
  x2 = XEXP (x1, 0);
  if (immediate_operand (x2, SImode))
    {
      ro[4] = x2;
      goto L1077;
    }
  goto ret0;

  L1077:
  x1 = XVECEXP (x0, 0, 3);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L1078;
  goto ret0;

  L1078:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[1]) && 1)
    goto L1079;
  goto ret0;

  L1079:
  x1 = XVECEXP (x0, 0, 4);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L1080;
  goto ret0;

  L1080:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[2]) && 1)
    goto L1081;
  goto ret0;

  L1081:
  x1 = XVECEXP (x0, 0, 5);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L1082;
  goto ret0;

  L1082:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[3]) && 1)
    return 232;
  goto ret0;

  L1086:
  x2 = XEXP (x1, 1);
  if (GET_MODE (x2) == CCmode && GET_CODE (x2) == COMPARE && 1)
    goto L1087;
  goto ret0;

  L1087:
  x3 = XEXP (x2, 0);
  if (GET_MODE (x3) == BLKmode && GET_CODE (x3) == MEM && 1)
    goto L1088;
  goto ret0;

  L1088:
  x4 = XEXP (x3, 0);
  if (address_operand (x4, SImode))
    {
      ro[0] = x4;
      goto L1089;
    }
  goto ret0;

  L1089:
  x3 = XEXP (x2, 1);
  if (GET_MODE (x3) == BLKmode && GET_CODE (x3) == MEM && 1)
    goto L1090;
  goto ret0;

  L1090:
  x4 = XEXP (x3, 0);
  if (address_operand (x4, SImode))
    {
      ro[1] = x4;
      goto L1091;
    }
  goto ret0;

  L1091:
  x1 = XVECEXP (x0, 0, 1);
  if (GET_CODE (x1) == USE && 1)
    goto L1092;
  goto ret0;

  L1092:
  x2 = XEXP (x1, 0);
  if (register_operand (x2, SImode))
    {
      ro[2] = x2;
      goto L1093;
    }
  goto ret0;

  L1093:
  x1 = XVECEXP (x0, 0, 2);
  if (GET_CODE (x1) == USE && 1)
    goto L1094;
  goto ret0;

  L1094:
  x2 = XEXP (x1, 0);
  if (immediate_operand (x2, SImode))
    {
      ro[3] = x2;
      goto L1095;
    }
  goto ret0;

  L1095:
  x1 = XVECEXP (x0, 0, 3);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L1096;
  goto ret0;

  L1096:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[0]) && 1)
    goto L1097;
  goto ret0;

  L1097:
  x1 = XVECEXP (x0, 0, 4);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L1098;
  goto ret0;

  L1098:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[1]) && 1)
    goto L1099;
  goto ret0;

  L1099:
  x1 = XVECEXP (x0, 0, 5);
  if (GET_CODE (x1) == CLOBBER && 1)
    goto L1100;
  goto ret0;

  L1100:
  x2 = XEXP (x1, 0);
  if (rtx_equal_p (x2, ro[2]) && 1)
    return 233;
  goto ret0;

  L1007:
  x1 = XEXP (x0, 0);
  if (GET_MODE (x1) != QImode)
    goto ret0;
  if (indirect_operand (x1, QImode))
    {
      ro[0] = x1;
      goto L1008;
    }
  L1010:
  if (GET_CODE (x1) == MEM && 1)
    goto L1011;
  goto ret0;

  L1008:
  x1 = XEXP (x0, 1);
  if (general_operand (x1, SImode))
    {
      ro[1] = x1;
      return 219;
    }
  x1 = XEXP (x0, 0);
  goto L1010;

  L1011:
  x2 = XEXP (x1, 0);
  if (symbolic_operand (x2, SImode))
    {
      ro[0] = x2;
      goto L1012;
    }
  goto ret0;

  L1012:
  x1 = XEXP (x0, 1);
  if (general_operand (x1, SImode))
    {
      ro[1] = x1;
      if (!HALF_PIC_P ())
	return 220;
      }
  goto ret0;
 ret0: return -1;
}

rtx
split_insns (x0, insn)
     register rtx x0;
     rtx insn;
{
  register rtx *ro = &recog_operand[0];
  register rtx x1, x2, x3, x4, x5, x6;
  rtx tem;

  goto ret0;
 ret0: return 0;
}

