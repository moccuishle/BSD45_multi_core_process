# 1 ""

/* <<cfront 1.2.1 2/16/87>> */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

# 1 ""
struct _iobuf {	/* sizeof _iobuf == 16 */

# 2 ""
char *__iobuf__ptr ;
int __iobuf__cnt ;
char *__iobuf__base ;
char __iobuf__flag ;
char __iobuf__file ;
};
extern struct _iobuf _iob [20];
extern int _flsbuf ();
extern int _filbuf ();
extern struct _iobuf *fopen ();
extern struct _iobuf *fdopen ();
extern struct _iobuf *freopen ();
extern long ftell ();
extern char *fgets ();
extern char *gets ();
extern int puts ();
extern int fputs ();
extern int printf ();
extern int fprintf ();
extern int sprintf ();
extern int scanf ();
extern int fscanf ();
extern int sscanf ();
extern int fread ();
extern int fwrite ();
extern int fclose ();
extern int fflush ();
extern char clearerr ();
extern int fseek ();
extern char rewind ();
extern int getw ();
extern int fgetc ();
extern struct _iobuf *popen ();
extern int pclose ();
extern int putw ();
extern int fputc ();
extern char setbuf ();
extern int ungetc ();
extern char exit ();
extern int abort ();
extern int atoi ();
extern double atof ();
extern long atol ();
extern struct _iobuf *tmpfile ();
extern char *ctermid ();
extern char *cuserid ();
extern char *tempnam ();
extern char *tmpnam ();
extern char perror ();
extern int errno ;
extern char *sys_errlist [];
extern int sys_nerr ;
extern unsigned char *_bufendtab [];
struct mallinfo {	/* sizeof mallinfo == 40 */

# 55 ""
int _mallinfo_arena ;
int _mallinfo_ordblks ;
int _mallinfo_smblks ;
int _mallinfo_hblks ;
int _mallinfo_hblkhd ;
int _mallinfo_usmblks ;
int _mallinfo_fsmblks ;
int _mallinfo_uordblks ;
int _mallinfo_fordblks ;
int _mallinfo_keepcost ;
};

# 66 ""
extern char *malloc ();
extern char free ();
extern char *realloc ();
extern int mallopt ();
extern struct mallinfo mallinfo ();
extern char *calloc ();

# 73 ""
extern char *strcpy ();
extern char *strncpy ();
extern char *strcat ();
extern char *strncat ();
extern char *strchr ();
extern char *strrchr ();
extern char *strpbrk ();
extern char *strtok ();
extern char *strdup ();

# 83 ""
extern int strcmp ();
extern int strncmp ();
extern int strlen ();
extern int strspn ();
extern int strcspn ();

# 89 ""
extern char *memccpy ();
extern char *memchr ();
extern char *memcpy ();
extern char *memset ();
extern int memcmp ();
extern char lex_clear ();
extern char ktbl_init ();
extern char otbl_init ();
extern char *keys [256];
typedef unsigned char TOK ;
typedef unsigned char bit ;
typedef struct node *PP ;
typedef int (*PFI )();
typedef char (*PFV )();
typedef struct node *Pnode ;
typedef struct key *Pkey ;
typedef struct name *Pname ;
typedef struct basetype *Pbase ;
typedef struct basecl *Pbcl ;
typedef struct type *Ptype ;
typedef struct fct *Pfct ;
typedef struct field *Pfield ;
typedef struct expr *Pexpr ;
typedef struct qexpr *Pqexpr ;
typedef struct texpr *Ptexpr ;
typedef struct classdef *Pclass ;
typedef struct enumdef *Penum ;
typedef struct stmt *Pstmt ;
typedef struct estmt *Pestmt ;
typedef struct tstmt *Ptstmt ;
typedef struct vec *Pvec ;
typedef struct ptr *Pptr ;
typedef struct block *Pblock ;
typedef struct table *Ptable ;
typedef struct loc Loc ;
typedef struct call *Pcall ;
typedef struct gen *Pgen ;
typedef struct ref *Pref ;
typedef struct name_list *Plist ;
typedef struct iline *Pin ;
typedef struct nlist *Pnlist ;
typedef struct slist *Pslist ;
typedef struct elist *Pelist ;
typedef struct virt *Pvirt ;
typedef char *Pchar ;
extern char *prog_name ;
extern int inline_restr ;
extern Pname name_free ;
extern Pexpr expr_free ;
extern Pstmt stmt_free ;
extern int Nfile ;
extern TOK tlex ();
extern Pname syn ();
extern char init_print ();
extern char init_lex ();
extern char int_syn ();
extern char ext ();
extern char *make_name ();

# 148 ""
struct loc {	/* sizeof loc == 4 */

# 149 ""
short _loc_file ;
short _loc_line ;
};
char _loc_put ();
char _loc_putline ();

# 154 ""
extern Loc curloc ;
extern int curr_file ;
union _C1 {	/* sizeof _C1 == 4 */

# 158 ""
char *__C1_p ;
long __C1_i ;
};
struct ea {	/* sizeof ea == 4 */
union _C1 _ea__O1 ;
};
	/* overload _ctor: */

# 162 ""

# 163 ""

# 165 ""
extern struct ea *ea0 ;

# 167 ""
int error ();
int errorFPC_RCea__RCea__RCea__RCea___ ();
int errorFI_PC__ ();
int errorFI_PC_RCea__RCea__RCea__RCea___ ();
int errorFPCloc__PC_RCea__RCea__RCea__RCea___ ();
int errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ();
extern int error_count ;
extern int vtbl_opt ;
extern int debug_opt ;
extern int warning_opt ;
extern int ansi_opt ;
extern int strict_opt ;
extern struct _iobuf *out_file ;
extern struct _iobuf *in_file ;
extern char scan_started ;
extern int br_level ;
extern int bl_level ;
extern Ptable ktbl ;
extern Ptable gtbl ;
extern char *oper_name ();
extern Pclass ccl ;
extern Pbase defa_type ;
extern Pbase moe_type ;
extern Pstmt Cstmt ;
extern Pname Cdcl ;
extern char put_dcl_context ();
extern Ptable any_tbl ;
extern Pbase any_type ;
extern int largest_int ;
extern Pbase int_type ;
extern Pbase char_type ;
extern Pbase short_type ;
extern Pbase long_type ;
extern Pbase uint_type ;
extern Pbase float_type ;
extern Pbase double_type ;
extern Pbase ldouble_type ;
extern Pbase void_type ;
extern Pbase uchar_type ;
extern Pbase ushort_type ;
extern Pbase ulong_type ;
extern Ptype Pchar_type ;
extern Ptype Pint_type ;
extern Ptype Pfctvec_type ;
extern Ptype Pvoid_type ;
extern Pbase zero_type ;
extern Ptype size_t_type ;
extern int byte_offset ;
extern int bit_offset ;
extern int max_align ;
extern int const_save ;
extern bit const_problem ;
extern Pexpr dummy ;
extern Pexpr zero ;
extern Pexpr one ;
extern Pname sta_name ;
struct node {	/* sizeof node == 4 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;
};

# 228 ""
extern Pclass Ebase ;

# 228 ""
extern Pclass Epriv ;
struct table {	/* sizeof table == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 230 ""
bit _table_init_stat ;
short _table_size ;
short _table_hashsize ;
short _table_free_slot ;
Pname *_table_entries ;
short *_table_hashtbl ;
Pstmt _table_real_block ;
Ptable _table_next ;
Pname _table_t_name ;
};
struct table *_table__ctor ();
Pname _table_look ();
Pname _table_insert ();
char _table_grow ();

# 245 ""
Pname _table_get_mem ();

# 247 ""
char _table_dcl_print ();
char _table_del ();

# 250 ""
extern bit Nold ;
extern bit vec_const ;

# 251 ""
extern bit fct_const ;
extern char restore ();
extern char set_scope ();
extern Plist modified_tn ;
extern Plist local_tn ;
extern Plist local_class ;
extern Pbase start_cl ();
extern char end_cl ();
extern Pbase end_enum ();
extern bit new_type ;
extern Pname cl_obj_vec ;
extern Pname eobj ;
struct type {	/* sizeof type == 4 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;
};
char *_type_signature ();
bit _type_check ();
char _type_print ();
char _type_dcl_print ();
char _type_base_print ();
char _type_del ();
Pname _type_is_cl_obj ();
Pptr _type_is_ref ();
Pptr _type_is_ptr ();
Pptr _type_is_ptr_or_ref ();
bit _type_is_unsigned ();
char _type_dcl ();
int _type_tsizeof ();
bit _type_tconst ();
TOK _type_set_const ();
int _type_align ();
TOK _type_kind ();

# 285 ""
bit _type_vec_type ();
Ptype _type_deref ();

# 288 ""
Pfct _type_memptr ();

# 290 ""
struct enumdef {	/* sizeof enumdef == 24 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 291 ""
bit _enumdef_e_body ;
short _enumdef_no_of_enumerators ;
unsigned char _enumdef_strlen ;
char *_enumdef_string ;
Pname _enumdef_mem ;
Pbase _enumdef_e_type ;
};

# 298 ""
char _enumdef_print ();
char _enumdef_dcl_print ();
char _enumdef_dcl ();
char _enumdef_simpl ();

# 303 ""
struct velem {	/* sizeof velem == 8 */

# 304 ""
Pname _velem_n ;
int _velem_offset ;
};

# 307 ""
struct virt {	/* sizeof virt == 20 */

# 308 ""
Pvirt _virt_next ;
struct velem *_virt_virt_init ;
Pclass _virt_vclass ;
char *_virt_string ;
bit _virt_is_vbase ;
bit _virt_printed ;
};

# 316 ""
/* enum _E2 */

# 317 ""
struct classdef {	/* sizeof classdef == 92 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 318 ""
bit _classdef_c_body ;
TOK _classdef_csu ;
bit _classdef_obj_align ;
bit _classdef_c_xref ;
bit _classdef_virt_count ;
bit _classdef_virt_merge ;
bit _classdef_c_abstract ;
bit _classdef_has_vvtab ;
unsigned char _classdef_strlen ;
Pbcl _classdef_baselist ;
char *_classdef_string ;
Pname _classdef_mem_list ;
Ptable _classdef_memtbl ;
int _classdef_obj_size ;
int _classdef_real_size ;
Plist _classdef_friend_list ;
Pname _classdef_pubdef ;
Plist _classdef_tn_list ;
Pclass _classdef_in_class ;
Pname _classdef_in_fct ;
bit _classdef_lex_level ;
char *_classdef_lcl ;
Ptype _classdef_this_type ;
Pvirt _classdef_virt_list ;
Pname _classdef_c_ctor ;
Pname _classdef_c_dtor ;
Pname _classdef_c_itor ;
Pname _classdef_conv ;
};
struct classdef *_classdef__ctor ();

# 348 ""
char _classdef_print ();
char _classdef_dcl_print ();
char _classdef_simpl ();
char _classdef_print_members ();
char _classdef_dcl ();
	/* overload has_friend: */
bit _classdef_has_friendFPCclassdef___ ();
bit _classdef_has_friendFPCfct___ ();
bit _classdef_has_base ();
	/* overload baseof: */
bit _classdef_baseofFPCname___ ();
bit _classdef_baseofFPCclassdef___ ();
Pclass _classdef_is_base ();
Pname _classdef_has_oper ();

# 363 ""
Pname _classdef_has_ictor ();
Pname _classdef_make_itor ();
Pexpr _classdef_find_name ();
int _classdef_do_virtuals ();
int _classdef_all_virt ();
char _classdef_add_vtbl ();
char _classdef_print_all_vtbls ();
char _classdef_print_vtbl ();
char _classdef_really_print ();
int _classdef_check_dup ();
int _classdef_has_allocated_base ();
int _classdef_get_offset ();
Pbcl _classdef_get_base ();
Pexpr _classdef_get_vptr_exp ();
Pexpr _classdef_find_in_base ();

# 379 ""
struct clist {	/* sizeof clist == 8 */

# 380 ""
Pclass _clist_cl ;
struct clist *_clist_next ;
};

# 384 ""
int _clist_onlist ();
char _clist_clear ();

# 387 ""
extern struct clist *vcllist ;
struct vl {	/* sizeof vl == 12 */

# 389 ""
struct vl *_vl_next ;
Pvirt _vl_vt ;
struct classdef *_vl_cl ;
};

# 395 ""
extern struct vl *vlist ;
extern int Nvis ;
extern int Noffset ;
extern Pexpr Nptr ;
extern Pexpr rptr ();
extern Pexpr vbase_args ();
Pexpr find ();
Pexpr find_name ();

# 404 ""
union _C3 {	/* sizeof _C3 == 4 */

# 422 ""
Ptype __C3_b_fieldtype ;
char *__C3_b_linkage ;
};
struct basetype {	/* sizeof basetype == 36 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 405 ""
bit _basetype_b_unsigned ;
bit _basetype_b_signed ;
bit _basetype_b_volatile ;
bit _basetype_b_const ;
bit _basetype_b_typedef ;
bit _basetype_b_inline ;
bit _basetype_b_virtual ;
bit _basetype_b_short ;
bit _basetype_b_long ;
bit _basetype_b_bits ;
bit _basetype_b_offset ;
TOK _basetype_b_sto ;
Pname _basetype_b_name ;
Ptable _basetype_b_table ;
Pexpr _basetype_b_field ;
Pname _basetype_b_xname ;

# 424 ""
union _C3 _basetype__O3 ;
};
struct basetype *_basetype__ctor ();
Pbase _basetype_type_adj ();
Pbase _basetype_base_adj ();
Pbase _basetype_name_adj ();
Pname _basetype_aggr ();
char _basetype_normalize ();
Pbase _basetype_check ();
char _basetype_dcl_print ();
Pbase _basetype_arit_conv ();

# 436 ""
struct fct {	/* sizeof fct == 68 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 437 ""
TOK _fct_nargs ;
TOK _fct_nargs_known ;
bit _fct_f_vdef ;
bit _fct_f_inline ;
bit _fct_f_const ;
bit _fct_f_static ;
short _fct_f_virtual ;
short _fct_f_imeasure ;
Ptype _fct_returns ;
Pname _fct_argtype ;
Ptype _fct_s_returns ;
Pname _fct_f_this ;
Pclass _fct_memof ;
Pblock _fct_body ;
Pname _fct_f_init ;
Pexpr _fct_f_expr ;
Pexpr _fct_last_expanded ;
Pname _fct_f_result ;
Pname _fct_f_args ;
char *_fct_f_signature ;
Plist _fct_local_class ;
};
struct fct *_fct__ctor ();
char _fct_argdcl ();
Ptype _fct_normalize ();
char _fct_dcl_print ();
char _fct_dcl ();
Pexpr _fct_base_init ();
Pexpr _fct_mem_init ();
char _fct_init_bases ();

# 467 ""
char _fct_simpl ();
int _fct_ctor_simpl ();
Pstmt _fct_dtor_simpl ();
Pexpr _fct_expand ();
char _fct_sign ();

# 473 ""
struct name_list {	/* sizeof name_list == 8 */

# 474 ""
Pname _name_list_f ;
Plist _name_list_l ;
};

# 478 ""
struct gen {	/* sizeof gen == 8 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 479 ""
Plist _gen_fct_list ;
};

# 481 ""
Pname _gen_add ();
Pname _gen_find ();
Pname _gen_match ();

# 485 ""
struct pvtyp {	/* sizeof pvtyp == 8 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 486 ""
Ptype _pvtyp_typ ;
};

# 489 ""
struct vec {	/* sizeof vec == 16 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 486 ""
Ptype _pvtyp_typ ;

# 490 ""
Pexpr _vec_dim ;
int _vec_size ;
};

# 493 ""
Ptype _vec_normalize ();

# 496 ""
struct ptr {	/* sizeof ptr == 16 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 264 ""
bit _type_defined ;

# 486 ""
Ptype _pvtyp_typ ;

# 497 ""
Pclass _ptr_memof ;
bit _ptr_rdo ;
};

# 500 ""
Ptype _ptr_normalize ();

# 502 ""

# 503 ""
extern bit vrp_equiv ;
extern Pexpr next_elem ();
extern char new_list ();
extern char list_check ();
extern Pexpr ref_init ();
extern Pexpr class_init ();
extern Pexpr check_cond ();

# 511 ""
union _C4 {	/* sizeof _C4 == 4 */

# 513 ""
Ptype __C4_tp ;
int __C4_syn_class ;
};
union _C5 {	/* sizeof _C5 == 4 */

# 517 ""
Pexpr __C5_e1 ;
long __C5_i1 ;
char *__C5_string ;
};
union _C6 {	/* sizeof _C6 == 4 */

# 522 ""
Pexpr __C6_e2 ;
int __C6_i2 ;
char *__C6_string2 ;
Pexpr __C6_n_initializer ;
};
union _C7 {	/* sizeof _C7 == 4 */

# 528 ""
Ptype __C7_tp2 ;
Pname __C7_fct_name ;
Pexpr __C7_cond ;
Pexpr __C7_mem ;
Ptype __C7_as_type ;
Ptable __C7_n_table ;
Pin __C7_il ;
char *__C7_string3 ;
};
struct expr {	/* sizeof expr == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};
struct expr *_expr__ctor ();
char _expr__dtor ();
char _expr_del ();
char _expr_print ();
Pexpr _expr_typ ();
long _expr_eval ();
unsigned long _expr_ueval ();
int _expr_lval ();
Ptype _expr_call_fct ();
Pexpr _expr_address ();
Pexpr _expr_contents ();
char _expr_simpl ();
Pexpr _expr_expand ();
bit _expr_not_simple ();
Pexpr _expr_try_to_overload ();
Pexpr _expr_docast ();
Pexpr _expr_dovalue ();
Pexpr _expr_donew ();
char _expr_simpl_new ();
char _expr_simpl_delete ();

# 558 ""
struct texpr {	/* sizeof texpr == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 561 ""
struct cast {	/* sizeof cast == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 564 ""
struct ival {	/* sizeof ival == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 567 ""
struct call {	/* sizeof call == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 569 ""
char _call_simpl ();
Pexpr _call_expand ();

# 572 ""
struct qexpr {	/* sizeof qexpr == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 575 ""
struct ref {	/* sizeof ref == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 578 ""
struct mdot {	/* sizeof mdot == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 581 ""
struct text_expr {	/* sizeof text_expr == 20 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;
};

# 585 ""
char *vtbl_name ();
struct basecl {	/* sizeof basecl == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 587 ""
TOK _basecl_ppp ;
bit _basecl_allocated ;
bit _basecl_promoted ;
Pclass _basecl_bclass ;
Pexpr _basecl_init ;
int _basecl_ptr_offset ;
int _basecl_obj_offset ;
Pname *_basecl_virt_init ;
struct basecl *_basecl_next ;
};

# 598 ""
union _C8 {	/* sizeof _C8 == 4 */

# 618 ""
Pname __C8_n_qualifier ;
Ptable __C8_n_realscope ;
};
struct name {	/* sizeof name == 68 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 515 ""
union _C4 _expr__O4 ;

# 520 ""
union _C5 _expr__O5 ;

# 526 ""
union _C6 _expr__O6 ;

# 536 ""
union _C7 _expr__O7 ;

# 599 ""
TOK _name_n_oper ;
TOK _name_n_sto ;
TOK _name_n_stclass ;
TOK _name_n_scope ;
unsigned char _name_n_union ;
char *_name_n_anon ;
bit _name_n_evaluated ;
bit _name_n_xref ;
unsigned char _name_lex_level ;
TOK _name_n_protect ;
bit _name_n_dcl_printed ;
short _name_n_addr_taken ;
short _name_n_used ;
short _name_n_assigned_to ;
Loc _name_where ;
int _name_n_offset ;
Pname _name_n_list ;
Pname _name_n_tbl_list ;

# 620 ""
union _C8 _name__O8 ;
long _name_n_val ;
};
struct name *_name__ctor ();
char _name__dtor ();
Pname _name_normalize ();
Pname _name_tdef ();
Pname _name_tname ();
char _name_hide ();

# 629 ""
Pname _name_dcl ();
int _name_no_of_names ();

# 632 ""
char _name_assign ();

# 634 ""
char _name_check_oper ();
char _name_simpl ();
char _name_del ();
char _name_print ();
char _name_dcl_print ();
char _name_field_align ();
Pname _name_dofct ();

# 642 ""
extern int friend_in_class ;
union _C9 {	/* sizeof _C9 == 4 */

# 648 ""
Pname __C9_d ;
Pexpr __C9_e2 ;
Pstmt __C9_has_default ;
int __C9_case_value ;
Ptype __C9_ret_tp ;
};
union _C10 {	/* sizeof _C10 == 4 */

# 655 ""
Pexpr __C10_e ;
bit __C10_own_tbl ;
Pstmt __C10_s2 ;
};
union _C11 {	/* sizeof _C11 == 4 */

# 661 ""
Pstmt __C11_for_init ;
Pstmt __C11_else_stmt ;
Pstmt __C11_case_list ;
bit __C11_empty ;
};
struct stmt {	/* sizeof stmt == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};
struct stmt *_stmt__ctor ();
char _stmt__dtor ();
char _stmt_del ();
char _stmt_print ();
char _stmt_dcl ();
char _stmt_reached ();
Pstmt _stmt_simpl ();
Pstmt _stmt_expand ();
Pstmt _stmt_copy ();

# 676 ""
extern char *Neval ;
extern Ptable scope ;
extern Ptable expand_tbl ;
extern Pname expand_fn ;

# 681 ""
struct estmt {	/* sizeof estmt == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 685 ""
struct ifstmt {	/* sizeof ifstmt == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 690 ""
struct lstmt {	/* sizeof lstmt == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 693 ""
struct forstmt {	/* sizeof forstmt == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 697 ""
struct block {	/* sizeof block == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 699 ""
char _block_dcl ();
Pstmt _block_simpl ();

# 702 ""
struct pair {	/* sizeof pair == 32 */

# 224 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 644 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 653 ""
union _C9 _stmt__O9 ;

# 658 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 665 ""
union _C11 _stmt__O11 ;
};

# 705 ""
struct nlist {	/* sizeof nlist == 8 */

# 706 ""
Pname _nlist_head ;
Pname _nlist_tail ;
};
struct nlist *_nlist__ctor ();

# 710 ""
char _nlist_add_list ();

# 712 ""
extern Pname name_unlist ();
struct slist {	/* sizeof slist == 8 */

# 714 ""
Pstmt _slist_head ;
Pstmt _slist_tail ;
};

# 719 ""
extern Pstmt stmt_unlist ();
struct elist {	/* sizeof elist == 8 */

# 721 ""
Pexpr _elist_head ;
Pexpr _elist_tail ;
};

# 726 ""
extern Pexpr expr_unlist ();
extern struct dcl_context *cc ;
struct dcl_context {	/* sizeof dcl_context == 24 */

# 729 ""
Pname _dcl_context_c_this ;
Ptype _dcl_context_tot ;
Pname _dcl_context_not ;
Pclass _dcl_context_cot ;
Ptable _dcl_context_ftbl ;
Pname _dcl_context_nof ;
};

# 738 ""
extern struct dcl_context ccvec [20];
extern char yyerror ();
extern TOK back ;
extern char *line_format ;
extern Plist isf_list ;
extern Pstmt st_ilist ;
extern Pstmt st_dlist ;
extern Ptable sti_tbl ;
extern Ptable std_tbl ;
Pexpr try_to_coerce ();
extern bit can_coerce ();
extern Ptype np_promote ();
extern char new_key ();
extern int over_call ();
extern Pname Nover ;
extern Pname Ncoerce ;
extern int Nover_coerce ;
struct ia {	/* sizeof ia == 12 */

# 756 ""
Pname _ia_local ;
Pexpr _ia_arg ;
Ptype _ia_tp ;
};

# 760 ""
struct iline {	/* sizeof iline == 20 */

# 761 ""
Pname _iline_fct_name ;
Pin _iline_i_next ;
Ptable _iline_i_table ;
int _iline_i_slots ;
struct ia *_iline_i_args ;
};

# 767 ""
extern Pexpr curr_expr ;
extern Pin curr_icall ;
extern Pstmt curr_loop ;
extern Pblock curr_block ;
extern Pstmt curr_switch ;
extern bit arg_err_suppress ;
extern struct loc last_line ;
extern int no_of_undcl ;
extern int no_of_badcall ;
extern Pname undcl ;

# 776 ""
extern Pname badcall ;
extern long str_to_long ();
extern int c_strlen ();
extern Pname vec_new_fct ;
extern Pname vec_del_fct ;
extern int Nstd ;
extern int stcount ;
extern Pname find_hidden ();
Pexpr replace_temp ();
char make_res ();
extern int Pchecked ;
Pexpr ptr_init ();
Pexpr call_ctor ();
Pexpr call_dtor ();
char check_visibility ();
int make_assignment ();
extern Pname make_tmp ();
Pexpr init_tmp ();
extern int is_unique_base ();
extern Pexpr rptr ();
extern int read_align ();
extern char new_init ();
extern char Eprint ();
extern Pexpr cast_cptr ();
extern bit fake_sizeof ;
char set_linkage ();
extern TOK lalex ();
union _C12 {	/* sizeof _C12 == 4 */

# 804 ""
char *__C12_s ;
TOK __C12_t ;
int __C12_i ;
struct loc __C12_l ;
Pname __C12_pn ;
Ptype __C12_pt ;
Pexpr __C12_pe ;
Pstmt __C12_ps ;
Pbase __C12_pb ;
Pnlist __C12_nl ;
Pslist __C12_sl ;
Pelist __C12_el ;
Pbcl __C12_pbc ;
Pptr __C12_pp ;
PP __C12_p ;
};
typedef union _C12 YYSTYPE ;
extern union _C12 yylval ;
extern int queue_toks ;
struct toknode {	/* sizeof toknode == 16 */

# 823 ""
TOK _toknode_tok ;
union _C12 _toknode_retval ;
struct toknode *_toknode_next ;
struct toknode *_toknode_last ;
};
struct toknode *_toknode__ctor ();
char _toknode__dtor ();

# 830 ""
extern struct toknode *front ;
extern struct toknode *rear ;
extern char addtok ();
extern TOK deltok ();
extern TOK tlex ();
extern TOK lalex ();
extern union _C12 yylval ;
extern char la_backup ();
extern int la_decl ();
extern int la_cast ();
extern TOK lalex ();
extern TOK la_look ();
static int laexpr ();
static int latype ();
static int lasttk = 0 ;
static union _C12 lastval ;
int must_be_expr = 0 ;
int must_be_id = 0 ;
extern int in_mem_fct ;
extern int in_class_decl ;
extern int in_arg_list ;
extern int DECL_TYPE ;
struct toknode *latok = 0 ;
struct toknode *front = 0 ;
struct toknode *rear = 0 ;
static struct toknode *free_toks = 0 ;

# 857 ""
struct toknode *_toknode__ctor (_au0_this , _au0_t , _au0_r )
# 829 ""
struct toknode *_au0_this ;

# 857 ""
TOK _au0_t ;

# 857 ""
union _C12 _au0_r ;
{ 
# 859 ""
if (free_toks == 0 ){ 
# 860 ""
register struct toknode *_au2_q ;
int _au2_sz ;

# 861 ""
_au2_sz = (sizeof (struct toknode ));
free_toks = (_au2_q = (((struct toknode *)calloc ( (unsigned int )16, (unsigned int )_au2_sz ) )));
for(;_au2_q != (& (free_toks [15]));( (_au2_q -> _toknode_next = (_au2_q + 1 )), (++ _au2_q )) ) ;
}
_au0_this = free_toks ;

# 865 ""
free_toks = free_toks -> _toknode_next ;
_au0_this -> _toknode_tok = _au0_t ;
_au0_this -> _toknode_retval = _au0_r ;
_au0_this -> _toknode_next = (_au0_this -> _toknode_last = 0 );
return _au0_this ;
}
;

# 870 ""
char _toknode__dtor (_au0_this , _au0__free )
# 829 ""
struct toknode *_au0_this ;

# 875 ""
int _au0__free ;

# 871 ""
{ if (_au0_this ){ 
# 872 ""
_au0_this -> _toknode_next = free_toks ;
free_toks = _au0_this ;
_au0_this = 0 ;
if (_au0_this )if (_au0__free )_delete ( (char *)_au0_this ) ;
} }
;

# 876 ""
extern char addtok (_au0_t , _au0_r )TOK _au0_t ;

# 876 ""
union _C12 _au0_r ;
{ 
# 878 ""
struct toknode *_au1_T ;

# 878 ""
_au1_T = (struct toknode *)_toknode__ctor ( (struct toknode *)0 , _au0_t , _au0_r ) ;
if (front == 0 )
# 880 ""
front = (rear = _au1_T );
else { 
# 882 ""
rear -> _toknode_next = _au1_T ;
_au1_T -> _toknode_last = rear ;
rear = _au1_T ;
}
}
;
extern TOK deltok (_au0_noset )int _au0_noset ;
{ 
# 890 ""
register struct toknode *_au1_T ;
register TOK _au1_tk ;

# 890 ""
_au1_T = front ;
_au1_tk = _au1_T -> _toknode_tok ;
if (! _au0_noset )yylval = _au1_T -> _toknode_retval ;
if (front = front -> _toknode_next )
# 894 ""
front -> _toknode_last = 0 ;
else 
# 896 ""
latok = (rear = 0 );
_toknode__dtor ( _au1_T , 1) ;
return _au1_tk ;
}
;
static char add_tokens ()
# 902 ""
{ 
# 903 ""
TOK _au1_tk ;

# 903 ""
_au1_tk = tlex ( ) ;
if (_au1_tk != 80 )
# 905 ""
return ;
while (((_au1_tk == 80 )|| (_au1_tk == 160 ))|| (_au1_tk == 45 ))
# 907 ""
_au1_tk = tlex ( ) ;
}
;
extern TOK la_look ()
# 911 ""
{ 
# 912 ""
if (front == 0 )
# 913 ""
add_tokens ( ) ;
latok = front ;
return latok -> _toknode_tok ;
}
;
static int latype (_au0_t )TOK _au0_t ;
{ 
# 920 ""
switch (_au0_t ){ 
# 921 ""
default : 
# 922 ""
return (int )0 ;
case 5 : case 29 : case 21 : case 22 : 
# 924 ""
case 15 : case 11 : 
# 925 ""
case 37 :
# 925 ""

# 926 ""
return 1 ;
}
}
;
static int laexpr (_au0_t )TOK _au0_t ;
{ 
# 932 ""
switch (_au0_t ){ 
# 933 ""
default : 
# 934 ""
return (int )0 ;
case 28 : case 23 : case 52 : case 66 : case 65 : case 67 : 
# 936 ""
case 30 :
# 936 ""
case 46 : case 47 : case 50 : case 54 : case 55 : 
# 937 ""
case 64 : case 70 :
# 937 ""
case 90 : case 91 : case 92 : case 93 : 
# 938 ""
case 94 : case 95 : 
# 939 ""
return 1 ;
# 939 ""
}
}
;

# 943 ""
static TOK lookahead ()
# 944 ""
{ 
# 945 ""
TOK _au1_tk ;
TOK _au1_prev_tk ;
union _C12 _au1_lastval ;

# 946 ""
_au1_prev_tk = 0 ;

# 948 ""
if (latok == rear ){ 
# 949 ""
add_tokens ( ) ;
if (latok )
# 951 ""
latok = latok -> _toknode_next ;
else 
# 953 ""
latok = front ;
}
else 
# 956 ""
latok = latok -> _toknode_next ;
if (latok -> _toknode_last ){ 
# 958 ""
_au1_prev_tk = latok -> _toknode_last -> _toknode_tok ;
_au1_lastval = latok -> _toknode_last -> _toknode_retval ;
}
nexttok :
# 962 ""
_au1_tk = latok -> _toknode_tok ;
if ((_au1_tk == 80 )|| (_au1_tk == 123 ))
# 964 ""
{ 
# 965 ""
if (latok -> _toknode_next == 0 )add_tokens ( ) ;
{ TOK _au2_tk2 ;

# 966 ""
_au2_tk2 = latok -> _toknode_next -> _toknode_tok ;
if (_au1_tk == 123 ){ 
# 968 ""
if ((_au2_tk2 == 160 )|| (_au2_tk2 == 45 )){ 
# 969 ""
_au1_tk = 178 ;
latok = latok -> _toknode_next ;
if (latok -> _toknode_next == 0 )add_tokens ( ) ;
_au2_tk2 = latok -> _toknode_next -> _toknode_tok ;
if (_au2_tk2 == 50 )
# 974 ""
{ 
# 975 ""
_au1_tk = 173 ;
latok = latok -> _toknode_next ;
}
}
else if (((_au1_prev_tk == 50 )&& (_au2_tk2 != 41 ))|| (_au1_prev_tk == 52 ))
# 981 ""
{ 
# 982 ""
_au1_tk = 80 ;
_name_hide ( latok -> _toknode_retval . __C12_pn ) ;
latok -> _toknode_tok = 80 ;
latok -> _toknode_retval . __C12_s = latok -> _toknode_retval . __C12_pn -> _expr__O5.__C5_string ;
}
}
else if (_au2_tk2 == 160 ){ 
# 989 ""
latok = latok -> _toknode_next -> _toknode_next ;
goto nexttok ;
}
if ((_au1_tk == 80 )&& ((_au2_tk2 == 80 )|| ((_au1_prev_tk == 80 )&& ((_au2_tk2 == 69 )|| (_au2_tk2 == 73 )))))
# 994 ""
{ 
# 995 ""
latok = latok -> _toknode_next ;
# 995 ""

# 996 ""
goto nexttok ;
}
}
}

# 999 ""
return _au1_tk ;
}
;

# 1001 ""
extern Ptype in_typedef ;
extern Pname statStat ;
static Pname mem_sel = 0 ;

# 1005 ""
extern TOK lalex ()
# 1006 ""
{ 
# 1007 ""
register TOK _au1_tk ;
if (front == 0 )
# 1009 ""
add_tokens ( ) ;
gettok :
# 1011 ""
_au1_tk = deltok ( (int )0 ) ;
if ((_au1_tk == 80 )|| (_au1_tk == 123 ))
# 1013 ""
{ 
# 1014 ""
TOK _au2_tk2 ;
extern int bl_level ;
int _au2_lex_level ;

# 1014 ""
_au2_tk2 = la_look ( ) ;

# 1016 ""
_au2_lex_level = ((bl_level - in_class_decl )- (_au2_tk2 == 73 ));
if (_au1_tk == 123 )
# 1018 ""
{ 
# 1019 ""
if (((((_au2_tk2 == 40 )&& ((bl_level == 0 )|| in_class_decl ))&& (laexpr ( (unsigned char )lasttk ) ==
# 1019 ""
0 ))&& (must_be_expr == 0 ))&& (DECL_TYPE == 0 ))
# 1023 ""
{ 
# 1024 ""
if (la_decl ( ) ){ 
# 1025 ""
must_be_id = 0 ;
DECL_TYPE = _au1_tk ;
_au1_tk = 179 ;
goto ret ;
}
}
if ((lasttk == 156 )|| (lasttk == 13 )){ 
# 1032 ""
if (in_typedef == 0 ){ 
# 1033 ""
TOK _au5_type_tk ;

# 1033 ""
_au5_type_tk = ((yylval . __C12_pn -> _expr__O4.__C4_tp -> _node_base == 119 )? 156 : ((yylval . __C12_pn -> _expr__O4.__C4_tp -> _node_base == 121 )? 13 : 35 ));
# 1033 ""

# 1036 ""
if (lasttk != _au5_type_tk )
# 1037 ""
{ 
# 1239 ""
struct ea _au0__V13 ;

# 1239 ""
struct ea _au0__V14 ;

# 1239 ""
struct ea _au0__V15 ;

# 1037 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nredefined: %k and %k", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)yylval . __C12_pn )), ((((struct
# 1037 ""
ea *)(& _au0__V13 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_i = ((long )_au5_type_tk )), ((((struct
# 1037 ""
ea *)(& _au0__V14 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_i = ((long )lasttk )), ((((struct
# 1037 ""
ea *)(& _au0__V15 ))))) ) , (struct ea *)ea0 ) ;
} }
if ((_au2_lex_level && ((_au2_tk2 == 73 )|| (_au2_tk2 == 69 )))&& (lasttk != 13 ))
# 1040 ""
{ 
# 1041 ""
Pname _au5_bn ;
Pclass _au5_cl ;

# 1041 ""
_au5_bn = (((struct basetype *)yylval . __C12_pn -> _expr__O4.__C4_tp ))-> _basetype_b_name ;
_au5_cl = (((struct classdef *)_au5_bn -> _expr__O4.__C4_tp ));
if ((yylval . __C12_pn -> _name_lex_level != _au2_lex_level )|| _au5_cl -> _classdef_lcl ){ 
# 1044 ""
extern char local_hide ();
extern Plist local_blk ;
local_hide ( yylval . __C12_pn ) ;
{ Pname _au6_n ;

# 1048 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1047 ""
_au6_n = (struct name *)_name__ctor ( (struct name *)0 , yylval . __C12_pn -> _expr__O5.__C5_string ) ;
_au6_n -> _name_lex_level = ((_au2_lex_level >= 0 )? _au2_lex_level : 0);
_au6_n = _name_tname ( _au6_n , lastval . __C12_t ) ;
modified_tn = modified_tn -> _name_list_l ;
_au6_n -> _node_n_key = 183 ;
local_class = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
# 1052 ""
(_au0__Xthis__ctor_name_list -> _name_list_f = _au6_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = local_class ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
local_blk = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
# 1053 ""
(_au0__Xthis__ctor_name_list -> _name_list_f = _au6_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = local_blk ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
yylval . __C12_pn = _au6_n ;
}
}
else 
# 1056 ""
if ((_au2_lex_level == yylval . __C12_pn -> _name_lex_level )&& _au5_cl -> _type_defined )
# 1057 ""
{ 
# 1239 ""
struct ea _au0__V16 ;

# 1057 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"localC%nredefined", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char *)yylval . __C12_pn )), ((((struct
# 1057 ""
ea *)(& _au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
if ((_au2_tk2 == 160 )|| ((_au2_tk2 == 45 )&& (mem_sel == 0 ))){ 
# 1061 ""
if (_au2_tk2 == 45 )
# 1062 ""
errorFI_PC__ ( (int )'w' , (char
# 1062 ""
*)"``.'' used for qualification, please use ``::''") ;
_au1_tk = 178 ;
_au2_tk2 = deltok ( 1 ) ;
_au2_tk2 = la_look ( ) ;
if (_au2_tk2 == 50 ){ 
# 1067 ""
_au1_tk = 173 ;
_au2_tk2 = deltok ( 1 ) ;
}
}
else if (must_be_id ){ 
# 1072 ""
if (((in_class_decl && (lasttk == 97 ))&& (_au2_tk2 == 40 ))&& (strcmp ( (char *)yylval . __C12_pn -> _expr__O5.__C5_string ,
# 1072 ""
(char *)ccl -> _classdef_string ) == 0 ))
# 1076 ""
{ 
# 1239 ""
struct ea _au0__V17 ;

# 1076 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nK with returnT", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)yylval . __C12_pn )), ((((struct
# 1076 ""
ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (((lasttk == 97 )&& (lastval . __C12_t == 76 ))&& ((_au2_tk2 == 72 )|| (_au2_tk2 == 40 )))
# 1079 ""
{ 
# 1080 ""
_au1_tk = 80 ;
# 1080 ""

# 1081 ""
_name_hide ( yylval . __C12_pn ) ;
yylval . __C12_pn = (struct name *)_name__ctor ( (struct name *)0 , yylval . __C12_pn -> _expr__O5.__C5_string ) ;
yylval . __C12_pn -> _name_n_oper = 123 ;
}
else if (lasttk == 24 )
# 1086 ""
must_be_id = 0 ;
else 
# 1088 ""
if (((lasttk != 178 )|| (lastval . __C12_pn != yylval . __C12_pn ))|| (in_typedef && (_type_check ( in_typedef , yylval . __C12_pn -> _expr__O4.__C4_tp ,
# 1088 ""
(unsigned char )0 ) == 0 )))
# 1091 ""
{ 
# 1092 ""
_au1_tk = 80 ;
{ extern int defer_check ;
extern Pname in_tag ;
if (in_typedef && ((lasttk == 50 )|| (lasttk == 44 ))){ 
# 1096 ""
defer_check = 1 ;
in_tag = yylval . __C12_pn ;
}
if ((lasttk == 160 )&& yylval . __C12_pn -> _name_lex_level ){ 
# 1100 ""
Pname _au6_nn ;

# 1100 ""
_au6_nn = _table_look ( gtbl , yylval . __C12_pn -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au6_nn == 0 )
# 1102 ""
{ 
# 1239 ""
struct ea _au0__V18 ;

# 1239 ""
struct ea _au0__V19 ;

# 1102 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k%s undeclared", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_i = ((long )lasttk )), ((((struct ea *)(&
# 1102 ""
_au0__V18 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)yylval . __C12_pn -> _expr__O5.__C5_string )),
# 1102 ""
((((struct ea *)(& _au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1104 ""
yylval . __C12_pn = _au6_nn ;
}
else { 
# 1107 ""
if ((((lasttk != 45 )&& (lasttk != 44 ))&& (lasttk != 178 ))&& (lasttk != 19 ))_name_hide ( yylval . __C12_pn ) ;
# 1107 ""

# 1108 ""
yylval . __C12_pn = (struct name *)_name__ctor ( (struct name *)0 , yylval . __C12_pn -> _expr__O5.__C5_string ) ;
if ((((lasttk != 45 )&& (lasttk != 44 ))&& (lasttk != 178 ))&& (lasttk != 19 ))yylval . __C12_pn -> _name_n_oper = 123 ;
}
if (defer_check )defer_check = 0 ;
}
}
}

# 1114 ""
if ((((lasttk == 72 )|| (lasttk == 74 ))|| (lasttk == 73 ))&& (_au2_tk2 == 69 ))
# 1115 ""
{ 
# 1116 ""
_au1_tk = 80 ;
yylval . __C12_pn = (struct name *)_name__ctor ( (struct name *)0 , yylval . __C12_pn -> _expr__O5.__C5_string ) ;
}
if ((((in_class_decl && ccl -> _classdef_lex_level )&& (yylval . __C12_pn -> _name_lex_level != 0 ))&& yylval . __C12_pn -> _expr__O4.__C4_tp )&& ((yylval . __C12_pn -> _expr__O4.__C4_tp ->
# 1119 ""
_node_base != 119 )&& (yylval . __C12_pn -> _expr__O4.__C4_tp -> _node_base != 121 )))
# 1124 ""
{ 
# 1125 ""
Pname _au4_n ;

# 1125 ""
_au4_n = _table_look ( gtbl , yylval . __C12_pn -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (in_mem_fct ){ 
# 1127 ""
if (_au4_n && (_au4_n -> _node_base == 123 )){ 
# 1128 ""
{ 
# 1239 ""
struct ea _au0__V20 ;

# 1239 ""
struct ea _au0__V21 ;

# 1239 ""
struct ea _au0__V22 ;

# 1239 ""
struct ea _au0__V23 ;

# 1128 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"local typedef %n(%t) is not in scope of local class %s members; using global (%t)", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)yylval .
# 1128 ""
__C12_pn )), ((((struct ea *)(& _au0__V20 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char
# 1128 ""
*)yylval . __C12_pn -> _expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V21 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V22 ))->
# 1128 ""
_ea__O1.__C1_p = ((char *)ccl -> _classdef_string )), ((((struct ea *)(& _au0__V22 ))))) ) , (struct ea *)( ( (((struct ea *)(&
# 1128 ""
_au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au4_n -> _expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V23 ))))) ) ) ;
yylval . __C12_pn = _au4_n ;
} }
else 
# 1132 ""
{ 
# 1239 ""
struct ea _au0__V24 ;

# 1239 ""
struct ea _au0__V25 ;

# 1132 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"local typedef %sis not in scope of inline member function of local class %s", (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)yylval . __C12_pn -> _expr__O5.__C5_string )),
# 1132 ""
((((struct ea *)(& _au0__V24 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char *)ccl ->
# 1132 ""
_classdef_string )), ((((struct ea *)(& _au0__V25 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
else 
# 1137 ""
{ 
# 1138 ""
char *_au3_s ;
Pname _au3_n ;

# 1172 ""
extern Plist local_blk ;

# 1173 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1138 ""
_au3_s = yylval . __C12_s ;
_au3_n = _table_look ( ktbl , _au3_s , (unsigned char )159 ) ;
if (_au2_tk2 == 160 ){ 
# 1141 ""
if (_au3_n ){ 
# 1142 ""
_au1_tk = 178 ;
_au2_tk2 = deltok ( 1 ) ;
yylval . __C12_pn = _au3_n ;
_au2_tk2 = la_look ( ) ;
if (_au2_tk2 == 50 ){ 
# 1147 ""
_au1_tk = 173 ;
_au2_tk2 = deltok ( 1 ) ;
}
}
else { 
# 1152 ""
{ 
# 1239 ""
struct ea _au0__V26 ;

# 1239 ""
struct ea _au0__V27 ;

# 1152 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s:: %sis not aTN", (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char *)_au3_s )), ((((struct ea *)(&
# 1152 ""
_au0__V26 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char *)_au3_s )), ((((struct ea *)(&
# 1152 ""
_au0__V27 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au2_tk2 = deltok ( 1 ) ;
goto gettok ;
} }
}
else if ((lasttk == 13 )|| (lasttk == 156 )){ 
# 1158 ""
_au1_tk = 123 ;
if (_au3_n == 0 ){ 
# 1160 ""
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , _au3_s ) ;
_au3_n -> _name_lex_level = ((_au2_lex_level >= 0 )? _au2_lex_level : 0);
_au3_n = _name_tname ( _au3_n , lastval . __C12_t ) ;
modified_tn = modified_tn -> _name_list_l ;
if (_au2_lex_level == 0 ){ 
# 1165 ""
if (_table_look ( gtbl , _au3_n -> _expr__O5.__C5_string , (unsigned char )0 ) )
# 1166 ""
statStat = _au3_n ;
}
else if ((_au2_lex_level > 0 )&& (lasttk != 13 ))
# 1169 ""
{ 
# 1170 ""
_au3_n -> _node_n_key = 183 ;
local_class = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
# 1171 ""
(_au0__Xthis__ctor_name_list -> _name_list_f = _au3_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = local_class ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
;
local_blk = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ), (
# 1173 ""
(_au0__Xthis__ctor_name_list -> _name_list_f = _au3_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = local_blk ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
}
}
else { 
# 1177 ""
if ((_au3_n -> _expr__O4.__C4_tp -> _node_base != 119 )&& (_au3_n -> _expr__O4.__C4_tp -> _node_base != 121 )){ 
# 1178 ""
{ 
# 1239 ""
struct ea _au0__V28 ;
# 1239 ""
struct ea _au0__V29 ;

# 1178 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"hidden%n:%t", (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_p = ((char *)_au3_n )),
# 1178 ""
((((struct ea *)(& _au0__V28 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_p = ((char *)_au3_n ->
# 1178 ""
_expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V29 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto gettok ;
} }
if ((_au2_tk2 == 73 )|| (_au2_tk2 == 69 )){ 
# 1182 ""
statStat = _au3_n ;
_au3_n -> _node_n_key = 0 ;
}
}
yylval . __C12_pn = _au3_n ;
}
else { 
# 1189 ""
_au1_tk = 80 ;
yylval . __C12_pn = (struct name *)_name__ctor ( (struct name *)0 , _au3_s ) ;
}
if (_au1_tk == 80 )
# 1193 ""
{ 
# 1194 ""
if (_au2_tk2 == 80 ){ 
# 1195 ""
Pname _au5_n ;

# 1195 ""
_au5_n = _table_look ( ktbl , _au3_s , (unsigned char )159 ) ;
if (_au5_n ){ 
# 1197 ""
if (_au5_n -> _expr__O4.__C4_tp -> _node_base == 119 )
# 1198 ""
{ 
# 1239 ""
struct ea _au0__V30 ;

# 1239 ""
struct ea _au0__V31 ;

# 1239 ""
struct ea _au0__V32 ;

# 1198 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%sis hidden: use struct %s%s", (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_p = ((char *)_au3_s )), ((((struct ea *)(&
# 1198 ""
_au0__V30 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_p = ((char *)_au3_s )), ((((struct ea *)(&
# 1198 ""
_au0__V31 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)front -> _toknode_retval . __C12_s )),
# 1198 ""
((((struct ea *)(& _au0__V32 ))))) ) , (struct ea *)ea0 ) ;
} else if (_au5_n -> _expr__O4.__C4_tp -> _node_base == 121 )
# 1200 ""
{ 
# 1239 ""
struct ea _au0__V33 ;

# 1239 ""
struct ea _au0__V34 ;

# 1239 ""
struct ea _au0__V35 ;

# 1200 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%sis hidden: use enum %s%s", (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_p = ((char *)_au3_s )), ((((struct ea *)(&
# 1200 ""
_au0__V33 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V34 ))-> _ea__O1.__C1_p = ((char *)_au3_s )), ((((struct ea *)(&
# 1200 ""
_au0__V34 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_p = ((char *)front -> _toknode_retval . __C12_s )),
# 1200 ""
((((struct ea *)(& _au0__V35 ))))) ) , (struct ea *)ea0 ) ;
} else { 
# 1239 ""
struct ea _au0__V36 ;

# 1201 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"typedef %sis not visible in this scope", (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_p = ((char *)_au3_s )), ((((struct ea *)(&
# 1201 ""
_au0__V36 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else 
# 1204 ""
{ 
# 1239 ""
struct ea _au0__V37 ;

# 1239 ""
struct ea _au0__V38 ;

# 1239 ""
struct ea _au0__V39 ;

# 1204 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s%s: %sis not aTN", (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_p = ((char *)_au3_s )), ((((struct ea *)(&
# 1204 ""
_au0__V37 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V38 ))-> _ea__O1.__C1_p = ((char *)front -> _toknode_retval . __C12_s )),
# 1204 ""
((((struct ea *)(& _au0__V38 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_p = ((char *)_au3_s )),
# 1204 ""
((((struct ea *)(& _au0__V39 ))))) ) , (struct ea *)ea0 ) ;
} }
else 
# 1207 ""
if ((_au2_tk2 == 45 )|| (_au2_tk2 == 44 ))
# 1208 ""
mem_sel = yylval . __C12_pn ;
else 
# 1210 ""
if ((lasttk == 123 )&& (_au2_tk2 == 73 ))
# 1211 ""
{ 
# 1212 ""
{ 
# 1239 ""
struct ea _au0__V40 ;

# 1239 ""
struct ea _au0__V41 ;

# 1239 ""
struct ea _au0__V42 ;

# 1212 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"T%s %k: %s is unexpected", (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_p = ((char *)_au3_s )), ((((struct ea *)(&
# 1212 ""
_au0__V40 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_i = ((long )_au2_tk2 )), ((((struct ea *)(&
# 1212 ""
_au0__V41 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_p = ((char *)_au3_s )), ((((struct ea *)(&
# 1212 ""
_au0__V42 ))))) ) , (struct ea *)ea0 ) ;
goto gettok ;
} }
}
}
}
if ((((((((_au1_tk == 123 )|| ((_au1_tk == 97 )&& latype ( yylval . __C12_t ) ))|| (_au1_tk == 178 ))|| (_au1_tk == 160 ))||
# 1218 ""
(_au1_tk == 44 ))|| (_au1_tk == 45 ))|| (_au1_tk == 19 ))|| (_au1_tk == 173 ))
# 1222 ""
must_be_id = 1 ;
else 
# 1224 ""
must_be_id = 0 ;
switch (_au1_tk ){ 
# 1226 ""
case 72 : 
# 1227 ""
mem_sel = 0 ;
case 41 : case 74 : must_be_expr = 0 ;

# 1228 ""
break ;
case 69 : 
# 1230 ""
if ((lasttk == 41 )|| ((lasttk == 97 )&& (lastval . __C12_t == 26 )))
# 1232 ""
must_be_expr = 1 ;
break ;
}

# 1234 ""
;
ret :
# 1236 ""
lasttk = _au1_tk ;
lastval = yylval ;
return _au1_tk ;
}
;
extern char la_backup (_au0_t , _au0_r )TOK _au0_t ;

# 1241 ""
union _C12 _au0_r ;
{ 
# 1244 ""
register struct toknode *_au1_T ;

# 1243 ""
if (_au0_t == 80 )_au0_r . __C12_s = _au0_r . __C12_pn -> _expr__O5.__C5_string ;
_au1_T = (struct toknode *)_toknode__ctor ( (struct toknode *)0 , _au0_t , _au0_r ) ;
if (front ){ 
# 1246 ""
front -> _toknode_last = _au1_T ;
_au1_T -> _toknode_next = front ;
_au1_T -> _toknode_last = 0 ;
front = _au1_T ;
}
else front = (rear = _au1_T );
}
;
extern int la_sctype (_au0_t )TOK _au0_t ;

# 1254 ""
{ 
# 1255 ""
if ((_au0_t != latok -> _toknode_tok )&& (_au0_t != 178 ))errorFI_PC__ ( (int )'i' , (char *)"la_sctype, lalex.c") ;
switch (latok -> _toknode_retval . __C12_t ){ 
# 1257 ""
case 35 : 
# 1258 ""
case 14 : 
# 1259 ""
case 31 : 
# 1260 ""
case 2 : 
# 1261 ""
case 27 :
# 1261 ""

# 1262 ""
case 76 : 
# 1263 ""
case 75 : 
# 1264 ""
case 18 : 
# 1265 ""
case 26 : 
# 1266 ""
case 170 : 
# 1267 ""
return 1 ;
default : 
# 1269 ""
return (int )0 ;
}
}
;
extern int la_cast ()
# 1274 ""
{ 
# 1275 ""
int _au1_tk ;

# 1275 ""
int _au1_tk2 ;

# 1275 ""
_au1_tk2 = latok -> _toknode_tok ;
for(;;) { 
# 1277 ""
_au1_tk = _au1_tk2 ;
_au1_tk2 = lookahead ( ) ;
switch (_au1_tk ){ 
# 1280 ""
case 40 : 
# 1281 ""
if ((((_au1_tk2 == 50 )|| (_au1_tk2 == 52 ))|| (_au1_tk2 == 178 ))|| (_au1_tk2 == 173 ))
# 1283 ""
continue ;
# 1283 ""
else 
# 1285 ""
return (int )0 ;
case 50 : case 52 : 
# 1287 ""
if (la_sctype ( (unsigned char )_au1_tk2 ) )
# 1288 ""
_au1_tk2 = lookahead ( ) ;
continue ;
case 178 : 
# 1291 ""
if (_au1_tk2 == 50 )
# 1292 ""
continue ;
else 
# 1294 ""
return (int )0 ;
case 41 : case 42 : 
# 1296 ""
return 1 ;
case 173 : 
# 1298 ""
if (_au1_tk2 == 41 )
# 1299 ""
continue ;
}
return (int )0 ;
}
}
;
extern int la_decl ()
# 1306 ""
{ 
# 1307 ""
int _au1_tk ;

# 1307 ""
int _au1_tk2 ;
int _au1_paren ;
int _au1_ptr ;

# 1389 ""
int _au1_allow_lp ;
int _au1_allow_rp ;

# 1307 ""
_au1_tk2 = latok -> _toknode_tok ;
_au1_paren = 0 ;
_au1_ptr = 0 ;
for(;;) { 
# 1311 ""
_au1_tk = _au1_tk2 ;
_au1_tk2 = lookahead ( ) ;
switch (_au1_tk ){ 
# 1314 ""
case 40 : 
# 1315 ""
if (((_au1_tk2 == 50 )|| (_au1_tk2 == 52 ))|| (_au1_tk2 == 178 )){ 
# 1316 ""
++ _au1_paren ;
_au1_ptr = 1 ;
continue ;
}
else if (_au1_tk2 == 173 ){ 
# 1321 ""
return 1 ;
}
else if ((_au1_tk2 == 80 )&& (lookahead ( ) == 41 )){ 
# 1324 ""
TOK _au4_tp ;

# 1324 ""
_au4_tp = lookahead ( ) ;
if (((_au4_tp == 72 )|| (_au4_tp == 71 ))|| (_au4_tp == 70 ))
# 1326 ""
{ 
# 1327 ""
if ((_au4_tp != 72 )&& (in_arg_list == 0 ))return 1 ;
}
else 
# 1330 ""
if ((_au4_tp == 41 )&& ((bl_level - in_class_decl )== 0 ))
# 1331 ""
return 1 ;
if (_au4_tp != 40 )
# 1333 ""
return (int )0 ;
latok = latok -> _toknode_last ;
++ _au1_paren ;
continue ;
}
else 
# 1339 ""
return (int )0 ;
case 50 : case 52 : 
# 1341 ""
if (la_sctype ( (unsigned char )_au1_tk2 ) )
# 1342 ""
return 1 ;
else { 
# 1344 ""
_au1_ptr = 0 ;
continue ;
}
case 178 : 
# 1348 ""
if (_au1_tk2 == 50 )
# 1349 ""
return 1 ;
else if (_au1_ptr )
# 1351 ""
return (int )0 ;
else if ((_au1_tk2 == 80 )|| (_au1_tk2 == 24 ))
# 1353 ""
continue ;
else 
# 1355 ""
return (int )0 ;
}
break ;
}
if ((_au1_tk == 41 )|| (_au1_tk == 42 ))
# 1360 ""
return 1 ;
if ((_au1_tk != 80 )&& (_au1_tk != 24 ))
# 1362 ""
return (int )0 ;
if (_au1_tk == 24 )
# 1364 ""
switch (_au1_tk2 ){ 
# 1365 ""
case 54 : case 55 : case 50 : case 180 : 
# 1366 ""
case 52 :
# 1366 ""
case 65 : case 64 : case 94 : case 92 : 
# 1367 ""
case 93 : case 91 : case 66 :
# 1367 ""
case 67 : 
# 1368 ""
case 46 : case 47 : case 95 : case 70 : 
# 1369 ""
case 90 : case 23 :
# 1369 ""
case 184 : case 9 : 
# 1370 ""
_au1_tk2 = lookahead ( ) ;
break ;
case 40 : 
# 1373 ""
_au1_tk2 = lookahead ( ) ;
if (_au1_tk2 == 41 ){ 
# 1375 ""
_au1_tk2 = lookahead ( ) ;
break ;
}
else return (int )0 ;
case 42 : 
# 1380 ""
_au1_tk2 = lookahead ( ) ;
if (_au1_tk2 == 42 ){ 
# 1382 ""
_au1_tk2 = lookahead ( ) ;
break ;
}
else return (int )0 ;
default : 
# 1387 ""
return (int )0 ;
}
_au1_allow_lp = 1 ;

# 1389 ""
_au1_allow_rp = 1 ;

# 1391 ""
for(;;) { 
# 1392 ""
_au1_tk = _au1_tk2 ;
_au1_tk2 = lookahead ( ) ;
switch (_au1_tk ){ 
# 1395 ""
case 40 : 
# 1396 ""
if (! _au1_allow_lp )
# 1397 ""
return (int )0 ;
if (((((_au1_tk2 == 41 )|| (_au1_tk2 == 13 ))|| (_au1_tk2 == 156 ))|| (_au1_tk2 == 155 ))|| la_sctype ( (unsigned char )_au1_tk2 ) )
# 1400 ""
return
# 1400 ""
1 ;
if ((_au1_tk2 == 97 )|| (_au1_tk2 == 123 )){ 
# 1402 ""
if ((lookahead ( ) == 40 )&& (! la_decl ( ) ))
# 1403 ""
return
# 1403 ""
(int )0 ;
return 1 ;
}
return (int )0 ;
case 42 : 
# 1408 ""
if ((_au1_tk2 == 43 )|| (lookahead ( ) == 43 ))
# 1409 ""
return 1 ;
else { 
# 1411 ""
_au1_allow_lp = 0 ;
_au1_allow_rp = 1 ;
while (lookahead ( ) != 43 );
_au1_tk2 = lookahead ( ) ;
continue ;
}
case 41 : 
# 1418 ""
if ((! _au1_allow_rp )|| (! _au1_paren ))
# 1419 ""
return (int )0 ;
else 
# 1421 ""
if (((_au1_tk2 == 72 )|| (_au1_tk2 == 71 ))|| (_au1_tk2 == 70 ))
# 1422 ""
return 1 ;
else 
# 1424 ""
if ((_au1_tk2 == 41 )&& ((bl_level - in_class_decl )== 0 ))
# 1425 ""
return 1 ;
else 
# 1427 ""
{ 
# 1428 ""
_au1_allow_lp = 1 ;
_au1_allow_rp = 0 ;
-- _au1_paren ;
continue ;
}
default : 
# 1434 ""
return (int )0 ;
}
}
}
;

/* the end */
