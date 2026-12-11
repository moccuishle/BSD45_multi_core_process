# 1 ""

/* <<cfront 1.2.1 2/16/87>> */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

# 1 ""
struct mallinfo {	/* sizeof mallinfo == 40 */

# 2 ""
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

# 13 ""
extern char *malloc ();
extern char free ();
extern char *realloc ();
extern int mallopt ();
extern struct mallinfo mallinfo ();
extern char *calloc ();

# 20 ""
extern char *strcpy ();
extern char *strncpy ();
extern char *strcat ();
extern char *strncat ();
extern char *strchr ();
extern char *strrchr ();
extern char *strpbrk ();
extern char *strtok ();
extern char *strdup ();

# 30 ""
extern int strcmp ();
extern int strncmp ();
extern int strlen ();
extern int strspn ();
extern int strcspn ();

# 36 ""
extern char *memccpy ();
extern char *memchr ();
extern char *memcpy ();
extern char *memset ();
extern int memcmp ();
struct _iobuf {	/* sizeof _iobuf == 16 */

# 42 ""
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
extern struct _iobuf *out_file ;
bit Cast ;
int last_ll = 1 ;
Pin curr_icall ;
char emode = 0 ;
int ntok = 0 ;
static int MAIN ;
char puttok (_au0_t )TOK _au0_t ;
{ 
# 812 ""
fputs ( (char *)(keys [_au0_t ]), out_file ) ;
if (12 < (ntok ++ )){ 
# 814 ""
ntok = 0 ;
_loc_putline ( & last_line ) ;
}
else if (_au0_t == 72 ){ 
# 818 ""
ntok = 0 ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'\n' ))))): _flsbuf ( ((unsigned int
# 819 ""
)'\n' ), out_file ) ;
if (last_ll )last_line . _loc_line ++ ;
}
else 
# 823 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned
# 823 ""
int )' ' ), out_file ) ;
}
;

# 825 ""
struct dcl_buf {	/* sizeof dcl_buf == 216 */

# 826 ""
Pbase _dcl_buf_b ;
Pname _dcl_buf_n ;
TOK _dcl_buf_left [20];

# 828 ""
TOK _dcl_buf_right [20];
Pnode _dcl_buf_rnode [20];
Pclass _dcl_buf_lnode [20];
int _dcl_buf_li ;

# 831 ""
int _dcl_buf_ri ;
};

# 835 ""
	/* overload front: */

# 836 ""

# 839 ""
char _dcl_buf_put ();
struct dcl_buf *tbufvec [10]= { 0 } ;

# 840 ""
struct dcl_buf *tbuf = 0 ;
int freetbuf = 0 ;
char _dcl_buf_put (_au0_this )
# 840 ""
struct dcl_buf *_au0_this ;

# 843 ""
{ 
# 844 ""
int _au1_i ;
Pfct _au1_ff ;

# 917 ""
extern char print_body ();

# 845 ""
_au1_ff = 0 ;
if ((20 <= _au0_this -> _dcl_buf_li )|| (20 <= _au0_this -> _dcl_buf_ri ))errorFI_PC__ ( (int )'i' , (char *)"T buffer overflow") ;
if (_au0_this -> _dcl_buf_b == 0 ){ 
# 919 ""
struct ea _au0__V12 ;

# 847 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"noBT%s", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)(Cast ?
# 847 ""
" in cast": ""))), ((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
# 847 ""
} 
# 848 ""
if ((_au0_this -> _dcl_buf_n && _au0_this -> _dcl_buf_n -> _name_n_sto )&& (_au0_this -> _dcl_buf_n -> _name_n_sto != 27 ))puttok ( _au0_this -> _dcl_buf_n -> _name_n_sto )
# 848 ""
;
_basetype_dcl_print ( _au0_this -> _dcl_buf_b ) ;
for(;_au0_this -> _dcl_buf_li ;_au0_this -> _dcl_buf_li -- ) { 
# 851 ""
switch (_au0_this -> _dcl_buf_left [_au0_this -> _dcl_buf_li ]){ 
# 852 ""
case 40 : 
# 853 ""
((-- out_file -> __iobuf__cnt )>=
# 853 ""
0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int )'(' ), out_file ) ;
# 853 ""

# 854 ""
break ;
case 125 : 
# 856 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf (
# 856 ""
((unsigned int )'*' ), out_file ) ;
break ;
case 158 : 
# 859 ""
if (emode )
# 860 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'&' ))))):
# 860 ""
_flsbuf ( ((unsigned int )'&' ), out_file ) ;
else 
# 862 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf ( ((unsigned
# 862 ""
int )'*' ), out_file ) ;
break ;
case 163 : 
# 865 ""
if (emode )
# 866 ""
fputs ( (char *)"*const ", out_file ) ;
else 
# 868 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf ( ((unsigned
# 868 ""
int )'*' ), out_file ) ;
break ;
case 164 : 
# 871 ""
if (emode )
# 872 ""
fputs ( (char *)"&const ", out_file ) ;
else 
# 874 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf ( ((unsigned
# 874 ""
int )'*' ), out_file ) ;
break ;
case 173 : 
# 877 ""
if (_au0_this -> _dcl_buf_lnode [_au0_this -> _dcl_buf_li ])fprintf ( out_file , (char *)"%s::", (_au0_this -> _dcl_buf_lnode [_au0_this -> _dcl_buf_li ])-> _classdef_string ) ;
# 877 ""
}
}

# 880 ""
if (_au0_this -> _dcl_buf_n )_name_print ( _au0_this -> _dcl_buf_n ) ;
for(_au1_i = 1 ;_au1_i <= _au0_this -> _dcl_buf_ri ;_au1_i ++ ) { 
# 882 ""
switch (_au0_this -> _dcl_buf_right [_au1_i ]){ 
# 883 ""
case 41 : 
# 884 ""
((-- out_file -> __iobuf__cnt )>=
# 884 ""
0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int )')' ), out_file ) ;
# 884 ""

# 885 ""
break ;
case 110 : 
# 887 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'[' ))))): _flsbuf (
# 887 ""
((unsigned int )'[' ), out_file ) ;
{ Pvec _au4_v ;
Pexpr _au4_d ;
int _au4_s ;

# 888 ""
_au4_v = (((struct vec *)(_au0_this -> _dcl_buf_rnode [_au1_i ])));
_au4_d = _au4_v -> _vec_dim ;
_au4_s = _au4_v -> _vec_size ;
if (_au4_d )_expr_print ( _au4_d ) ;
if (_au4_s )fprintf ( out_file , (char *)"%d", _au4_s ) ;
}
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )']' ))))): _flsbuf ( ((unsigned int
# 894 ""
)']' ), out_file ) ;
break ;
case 108 : 
# 897 ""
{ Pfct _au4_f ;

# 897 ""
_au4_f = (((struct fct *)(_au0_this -> _dcl_buf_rnode [_au1_i ])));
if (_au4_f -> _fct_body )_au1_ff = _au4_f ;
_fct_dcl_print ( _au4_f ) ;
break ;
}
case 114 : 
# 903 ""
{ Pbase _au4_f ;
Pexpr _au4_d ;
int _au4_s ;

# 903 ""
_au4_f = (((struct basetype *)(_au0_this -> _dcl_buf_rnode [_au1_i ])));
_au4_d = (((struct expr *)_au4_f -> _basetype_b_name ));
_au4_s = _au4_f -> _basetype_b_bits ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )':' ))))): _flsbuf ( ((unsigned int
# 906 ""
)':' ), out_file ) ;
if (_au4_d )
# 908 ""
_expr_print ( _au4_d ) ;
else if (_au4_s )
# 910 ""
fprintf ( out_file , (char *)"%d", _au4_s ) ;
else 
# 912 ""
puttok ( (unsigned char )86 ) ;
break ;
}
}
}
;
if (_au1_ff && (emode == 0 ))print_body ( _au1_ff ) ;
}
;

# 920 ""
char _name_dcl_print (_au0_this , _au0_list )
# 641 ""
struct name *_au0_this ;

# 920 ""
TOK _au0_list ;
{ 
# 923 ""
Pname _au1_n ;

# 922 ""
if (error_count )return ;
for(_au1_n = _au0_this ;_au1_n ;_au1_n = _au1_n -> _name_n_list ) { 
# 924 ""
Ptype _au2_t ;
int _au2_sm ;

# 951 ""
int _au2_tc ;
Ptype _au2_tt ;

# 924 ""
_au2_t = _au1_n -> _expr__O4.__C4_tp ;
_au2_sm = 0 ;
if (_au2_t == 0 ){ 
# 1225 ""
struct ea _au0__V13 ;

# 926 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"N::dcl_print(%n)T missing", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)_au1_n )),
# 926 ""
((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au2_t -> _node_base == 97 ){ 
# 928 ""
Pname _au3_bn ;

# 928 ""
_au3_bn = (((struct basetype *)_au2_t ))-> _basetype_b_name ;
if ((_au3_bn -> _name_lex_level && (_au3_bn -> _expr__O4.__C4_tp -> _node_base != 119 ))&& (_au3_bn -> _expr__O4.__C4_tp -> _node_base != 121 ))
# 932 ""
_au1_n -> _expr__O4.__C4_tp = (_au2_t = _au3_bn ->
# 932 ""
_expr__O4.__C4_tp );
}
switch (_au2_t -> _node_base ){ 
# 935 ""
case 125 : 
# 936 ""
case 110 : 
# 937 ""
if ((((struct ptr *)_au2_t ))-> _pvtyp_typ -> _node_base == 97 ){ 
# 938 ""
Pname _au4_bn ;
# 938 ""
_au4_bn = (((struct basetype *)(((struct ptr *)_au2_t ))-> _pvtyp_typ ))-> _basetype_b_name ;
if ((_au4_bn -> _name_lex_level && (_au4_bn -> _expr__O4.__C4_tp -> _node_base != 119 ))&& (_au4_bn -> _expr__O4.__C4_tp -> _node_base != 121 ))
# 942 ""
(((struct ptr *)_au2_t ))-> _pvtyp_typ = _au4_bn ->
# 942 ""
_expr__O4.__C4_tp ;
}
}
if (_au1_n -> _name_n_stclass == 13 )if (_au0_list )continue ;
else 
# 945 ""
return ;
if ((_au1_n -> _name_where . _loc_line != last_line . _loc_line )|| (_au1_n -> _name_where . _loc_file != last_line . _loc_file ))
# 947 ""
if (last_ll = _au1_n -> _name_where .
# 947 ""
_loc_line )
# 948 ""
_loc_putline ( & _au1_n -> _name_where ) ;
else 
# 950 ""
_loc_putline ( & last_line ) ;
_au2_tc = (((struct basetype *)_au2_t ))-> _basetype_b_const ;
for(_au2_tt = _au2_t ;_au2_tt -> _node_base == 97 ;_au2_tt = (((struct basetype *)_au2_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ) 
# 953 ""
_au2_tc |= (((struct basetype *)_au2_tt ))-> _basetype_b_const ;
switch (_au2_t -> _node_base ){ 
# 955 ""
case 6 : 
# 956 ""
if (_au1_n -> _node_base != 123 ){ 
# 957 ""
_classdef_dcl_print ( ((struct classdef *)_au2_t ), _au1_n ) ;
# 957 ""

# 958 ""
_au2_sm = 1 ;
}
break ;
case 13 : 
# 962 ""
_enumdef_dcl_print ( ((struct enumdef *)_au2_t ), (struct name *)0 ) ;
_au2_sm = 1 ;
break ;
case 108 : 
# 966 ""
{ Pfct _au4_f ;

# 967 ""
struct name *_au0__Xthis_use_name ;

# 966 ""
_au4_f = (((struct fct *)_au2_t ));
if (_au1_n -> _node_base == 123 )puttok ( (unsigned char )35 ) ;
if ((_au1_n -> _name_n_dcl_printed == 2 )|| ((_au1_n -> _name_n_dcl_printed == 1 )&& (_au4_f -> _fct_body == 0 )))
# 970 ""
{ 
# 971 ""
_au2_sm = 1 ;
break ;
}
if (_au4_f -> _fct_f_result == 0 )make_res ( _au4_f ) ;
if (_au4_f -> _fct_body && (_au1_n -> _name_n_sto == 14 ))_au1_n -> _name_n_sto = 0 ;
if (_au4_f -> _fct_f_inline ){ 
# 977 ""
if (debug_opt ){ 
# 978 ""
if (((_au4_f -> _type_defined & 01 )&& (_au4_f -> _type_defined & 02 ))&& (_au4_f -> _fct_f_inline !=
# 978 ""
77 ))
# 981 ""
goto prnt_def ;
else if (_au1_n -> _name_n_dcl_printed == 0 )
# 983 ""
goto prnt_dcl ;
else { 
# 985 ""
_au2_sm = 1 ;
break ;
}
}
if (_au4_f -> _fct_f_virtual || _au1_n -> _name_n_addr_taken ){ 
# 990 ""
prnt_dcl :
# 991 ""
{ TOK _au6_st ;
Pblock _au6_b ;

# 991 ""
_au6_st = _au1_n -> _name_n_sto ;
_au6_b = _au4_f -> _fct_body ;
_au4_f -> _fct_body = 0 ;
_type_dcl_print ( _au2_t , _au1_n ) ;
_au1_n -> _name_n_dcl_printed = 1 ;
_au1_n -> _name_n_sto = _au6_st ;
_au4_f -> _fct_body = _au6_b ;
break ;
}
}
else _au2_sm = 1 ;
}
else if (((_au4_f -> _type_defined & 01 )== 0 )|| ((_au4_f -> _type_defined & 02 )== 0 ))
# 1005 ""
goto prnt_dcl ;
else if ((_au1_n -> _expr__O7.__C7_n_table == gtbl )&& (strcmp ( (char *)_au1_n -> _expr__O5.__C5_string , (char *)"main") == 0 )){ 
# 1007 ""
MAIN =
# 1007 ""
1 ;
( (_au0__Xthis_use_name = _table_look ( gtbl , "main", (unsigned char )0 ) ), ( (_au0__Xthis_use_name -> _name_n_used ++ )) )
# 1008 ""
;
_au4_f -> _fct_f_signature = 0 ;
_type_dcl_print ( _au2_t , _au1_n ) ;
_au1_n -> _name_n_dcl_printed = (_au4_f -> _fct_body ? 2 : 1 );
MAIN = 0 ;
}
else { 
# 1015 ""
prnt_def :
# 1016 ""
if ((_au1_n -> _name_n_oper == 161 )|| (_au1_n -> _name_n_oper == 162 )){ 
# 1017 ""
Pclass _au6_cl ;

# 1017 ""
_au6_cl = (((struct classdef *)_au1_n -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ));
if (_au6_cl -> _classdef_c_body == 3 )_classdef_print_all_vtbls ( _au6_cl , _au6_cl ) ;
}
_type_dcl_print ( _au2_t , _au1_n ) ;
_au1_n -> _name_n_dcl_printed = (_au4_f -> _fct_body ? 2 : 1 );
}
if (_au4_f -> _fct_body )_au2_sm = 1 ;
break ;
}
case 76 : 
# 1027 ""
{ 
# 1028 ""
{ Plist _au4_gl ;

# 1028 ""
_au4_gl = (((struct gen *)_au2_t ))-> _gen_fct_list ;

# 1028 ""
for(;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) { 
# 1029 ""
Pname _au5_nn ;

# 1029 ""
_au5_nn = _au4_gl -> _name_list_f ;
_name_dcl_print ( _au5_nn , (unsigned char )0 ) ;
_au2_sm = 1 ;
}
break ;
}
}

# 1035 ""
case 1 : 
# 1036 ""
fprintf ( out_file , (char *)"asm(\"%s\")\n", ((char *)(((struct basetype *)_au2_t ))-> _basetype_b_name )) ;
break ;
case 21 : 
# 1039 ""
case 121 : 
# 1040 ""
case 5 : 
# 1041 ""
case 22 : 
# 1042 ""
case 29 : 
# 1043 ""
tcx :
# 1044 ""
if ((_au2_tc && (_au1_n -> _name_n_sto !=
# 1044 ""
14 ))&& (((_au1_n -> _name_n_scope == 14 )|| (_au1_n -> _name_n_scope == 31 ))|| (_au1_n -> _name_n_scope == 108 )))
# 1049 ""
{ 
# 1050 ""
if (_au1_n -> _name_n_evaluated ){ 
# 1051 ""
_au2_sm =
# 1051 ""
1 ;
break ;
}
}
_au2_tc = 0 ;
default : 
# 1057 ""
{ 
# 1058 ""
Pexpr _au4_i ;

# 1058 ""
_au4_i = _au1_n -> _expr__O6.__C6_n_initializer ;
if (_au2_tc ){ 
# 1060 ""
switch (_au2_tt -> _node_base ){ 
# 1061 ""
case 5 : 
# 1062 ""
case 29 : 
# 1063 ""
case 21 : 
# 1064 ""
case 22 : 
# 1065 ""
case
# 1065 ""
121 : 
# 1066 ""
goto tcx ;
}
}
if (_au1_n -> _node_base == 123 ){ 
# 1070 ""
{ Pname _au5_tn ;

# 1070 ""
_au5_tn = _table_look ( ktbl , _au1_n -> _expr__O5.__C5_string , (unsigned char )159 ) ;

# 1070 ""
for(;_au5_tn ;_au5_tn = _au5_tn -> _name_n_tbl_list ) 
# 1071 ""
if ((_au5_tn && _au5_tn -> _name_lex_level )&& (_au2_t == _au5_tn -> _expr__O4.__C4_tp ))
# 1073 ""
return ;
puttok ( (unsigned char )35 ) ;
}
}

# 1076 ""
if (_au1_n -> _name_n_stclass == 27 ){ 
# 1077 ""
Pname _au5_cln ;

# 1077 ""
_au5_cln = _type_is_cl_obj ( _au1_n -> _expr__O4.__C4_tp ) ;
if (_au5_cln ){ 
# 1079 ""
Pclass _au6_cl ;

# 1079 ""
_au6_cl = (((struct classdef *)_au5_cln -> _expr__O4.__C4_tp ));
if ((((_au6_cl -> _classdef_csu != 6 )&& (_au6_cl -> _classdef_baselist == 0 ))&& (( _au6_cl -> _classdef_c_itor ) == 0 ))&& (_au6_cl -> _classdef_virt_count ==
# 1080 ""
0 ))
# 1083 ""
puttok ( (unsigned char )27 ) ;
}
else 
# 1086 ""
puttok ( (unsigned char )27 ) ;
}
if (_au4_i ){ 
# 1089 ""
if ((_au1_n -> _name_n_sto == 14 )&& (_au1_n -> _name_n_stclass == 31 )){ 
# 1090 ""
_au1_n -> _expr__O6.__C6_n_initializer = 0 ;
_type_dcl_print ( _au2_t , _au1_n ) ;
puttok ( (unsigned char )72 ) ;
_au1_n -> _expr__O6.__C6_n_initializer = _au4_i ;
_au1_n -> _name_n_sto = 0 ;
_type_dcl_print ( _au2_t , _au1_n ) ;
_au1_n -> _name_n_sto = 14 ;
}
else 
# 1099 ""
_type_dcl_print ( _au2_t , _au1_n ) ;
}
else if (_au1_n -> _name_n_evaluated && (((struct basetype *)_au2_t ))-> _basetype_b_const ){ 
# 1102 ""
if ((_au1_n -> _name_n_sto == 14 )&& (_au1_n -> _name_n_stclass == 31 )){
# 1102 ""

# 1103 ""
int _au6_v ;

# 1103 ""
_au6_v = _au1_n -> _name_n_evaluated ;
_au1_n -> _name_n_evaluated = 0 ;
_type_dcl_print ( _au2_t , _au1_n ) ;
puttok ( (unsigned char )72 ) ;
_au1_n -> _name_n_evaluated = _au6_v ;
_au1_n -> _name_n_sto = 0 ;
_type_dcl_print ( _au2_t , _au1_n ) ;
_au1_n -> _name_n_sto = 14 ;
}
else 
# 1113 ""
_type_dcl_print ( _au2_t , _au1_n ) ;
}
else { 
# 1116 ""
if (((((_au1_n -> _name_n_sto == 0 )|| (_au1_n -> _name_n_val && (_au1_n -> _name_n_evaluated == 0 )))&& (_au0_this -> _name_n_stclass == 31 ))&&
# 1116 ""
(_au1_n -> _name_n_sto != 31 ))&& (_au1_n -> _expr__O7.__C7_n_table == gtbl ))
# 1119 ""
{ 
# 1120 ""
if (_au1_n -> _name_n_val && (_au1_n -> _name_n_evaluated == 0 )){ 
# 1121 ""
_au1_n -> _name_n_sto =
# 1121 ""
0 ;
}
{ Ptype _au6_tt ;

# 1123 ""
_au6_tt = _au2_t ;
zaq :
# 1125 ""
switch (_au6_tt -> _node_base ){ 
# 1126 ""
case 97 : 
# 1127 ""
_au6_tt = (((struct basetype *)_au6_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1127 ""
goto zaq ;
case 119 : 
# 1129 ""
{ 
# 1130 ""
TOK _au8_csu ;

# 1130 ""
_au8_csu = (((struct classdef *)(((struct basetype *)_au6_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ))-> _classdef_csu ;
if (_au8_csu != 36 )
# 1132 ""
_au1_n -> _expr__O6.__C6_n_initializer = (_au4_i = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )124 , zero , (struct
# 1132 ""
expr *)0 ) );
break ;
}
case 125 : 
# 1136 ""
if (_type_memptr ( _au6_tt ) ){ 
# 1137 ""
_au4_i = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 ,
# 1137 ""
zero , zero ) ;
_au1_n -> _expr__O6.__C6_n_initializer = (_au4_i = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )124 , _au4_i , zero ) );
break ;
}
case 5 : 
# 1142 ""
case 29 : 
# 1143 ""
case 21 : 
# 1144 ""
case 121 : 
# 1145 ""
case 22 : 
# 1146 ""
case 15 : 
# 1147 ""
case 11 :
# 1147 ""

# 1148 ""
case 181 : 
# 1149 ""
_au1_n -> _expr__O6.__C6_n_initializer = (_au4_i = zero );
}
}
}

# 1152 ""
_type_dcl_print ( _au2_t , _au1_n ) ;
}
if (_au1_n -> _name_n_scope != 136 ){ 
# 1155 ""
if (_au4_i ){ 
# 1156 ""
puttok ( (unsigned char )70 ) ;
{ Pexpr _au6_i2 ;

# 1157 ""
_au6_i2 = _au4_i ;
while (_au6_i2 -> _node_base == 113 )_au6_i2 = _au6_i2 -> _expr__O5.__C5_e1 ;
if (_au6_i2 -> _node_base == 124 )_au4_i = _au6_i2 ;
if (((_au2_t != _au4_i -> _expr__O4.__C4_tp )&& (_au4_i -> _node_base != 86 ))&& (_au4_i -> _node_base != 124 ))
# 1162 ""
{ 
# 1163 ""
Ptype _au7_t1 ;

# 1163 ""
_au7_t1 = _au1_n -> _expr__O4.__C4_tp ;
cmp :
# 1165 ""
switch (_au7_t1 -> _node_base ){ 
# 1166 ""
case 97 : 
# 1167 ""
_au7_t1 = (((struct basetype *)_au7_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto cmp ;
default : 
# 1170 ""
_expr_print ( _au4_i ) ;
break ;
case 110 : 
# 1173 ""
if ((((struct vec *)_au7_t1 ))-> _pvtyp_typ -> _node_base == 5 ){ 
# 1174 ""
_expr_print ( _au4_i ) ;
break ;
}
case 125 : 
# 1178 ""
case 158 : 
# 1179 ""
if ((_au4_i -> _expr__O4.__C4_tp == 0 )|| _type_check ( _au1_n -> _expr__O4.__C4_tp , _au4_i -> _expr__O4.__C4_tp , (unsigned
# 1179 ""
char )0 ) ){ 
# 1180 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))):
# 1180 ""
_flsbuf ( ((unsigned int )'(' ), out_file ) ;
{ bit _au9_oc ;

# 1181 ""
_au9_oc = Cast ;
Cast = 1 ;
_type_print ( _au2_t ) ;
Cast = _au9_oc ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1185 ""
)')' ), out_file ) ;
}
}

# 1187 ""
if (_au4_i )Eprint ( _au4_i ) ;
}
}
else { 
# 1191 ""
if (_au4_i == zero ){ 
# 1192 ""
while (_au2_t -> _node_base == 97 )_au2_t = (((struct basetype *)_au2_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
}
if (_au4_i )Eprint ( _au4_i ) ;
}
}
}
else 
# 1197 ""
if (_au1_n -> _name_n_evaluated ){ 
# 1198 ""
puttok ( (unsigned char )70 ) ;
if ((_au1_n -> _expr__O4.__C4_tp -> _node_base != 21 )|| _type_is_unsigned ( _au1_n -> _expr__O4.__C4_tp ) ){ 
# 1200 ""
fputs ( (char *)"((", out_file ) ;
# 1200 ""

# 1201 ""
{ bit _au7_oc ;

# 1201 ""
_au7_oc = Cast ;
Cast = 1 ;
_type_print ( _au1_n -> _expr__O4.__C4_tp ) ;
Cast = _au7_oc ;
fprintf ( out_file , (char *)")%d)", _au1_n -> _name_n_val ) ;
}
}
else fprintf ( out_file , (char *)"%d", _au1_n -> _name_n_val ) ;
}
}
}
}
switch (_au0_list ){ 
# 1214 ""
case 72 : 
# 1215 ""
if (_au2_sm == 0 )puttok ( (unsigned char )72 ) ;
break ;
case 0 : 
# 1218 ""
if (_au2_sm == 0 )puttok ( (unsigned char )72 ) ;
return ;
case 71 : 
# 1221 ""
if (_au1_n -> _name_n_list )puttok ( (unsigned char )71 ) ;
break ;
}
}
}
;

# 1226 ""
char *local_sign (_au0_pt )Ptype _au0_pt ;
{ 
# 1228 ""
char _au1_buf [256];
char *_au1_bb ;
int _au1_ll ;

# 1232 ""
char *_au1_p ;

# 1229 ""
_au1_bb = _type_signature ( _au0_pt , _au1_buf ) ;
_au1_ll = (_au1_bb - _au1_buf );
if (255 < _au1_ll )errorFI_PC__ ( (int )'i' , (char *)"local class N buffer overflow") ;
_au1_p = (((char *)_new ( (long )((sizeof (char ))* (_au1_ll + 1 ))) ));
strcpy ( _au1_p , (char *)_au1_buf ) ;
return _au1_p ;
}
;

# 1236 ""
char _enumdef_dcl_print (_au0_this , _au0_cln )
# 302 ""
struct enumdef *_au0_this ;

# 1236 ""
Pname _au0_cln ;
{ 
# 1238 ""
char *_au1_s ;

# 1240 ""
Pname _au1_px ;

# 1240 ""
Pname _au1_p ;

# 1238 ""
_au1_s = (_au0_cln ? _au0_cln -> _expr__O5.__C5_string : (((char *)0 )));
fprintf ( out_file , (char *)"enum %s { ", _au0_this -> _enumdef_string ) ;
{ ;

# 1240 ""
_au1_p = _au0_this -> _enumdef_mem ;
for(;_au1_p ;_au1_p = _au1_px ) 
# 1240 ""
{ 
# 1241 ""
_au1_px = _au1_p -> _name_n_list ;
if (_au1_s ){ 
# 1243 ""
if (_au1_p -> _expr__O6.__C6_n_initializer )
# 1244 ""
fprintf ( out_file , (char *)"%s__%s = %d", _au1_p -> _expr__O5.__C5_string , _au1_s , _au1_p -> _name_n_val ) ;
# 1244 ""
else 
# 1246 ""
fprintf ( out_file , (char *)"%s__%s", _au1_p -> _expr__O5.__C5_string , _au1_s ) ;
}
else { 
# 1249 ""
if (_au1_p -> _expr__O6.__C6_n_initializer )
# 1250 ""
fprintf ( out_file , (char *)"%s = %d", _au1_p -> _expr__O5.__C5_string , _au1_p -> _name_n_val ) ;
else 
# 1252 ""
fprintf ( out_file , (char *)"%s", _au1_p -> _expr__O5.__C5_string ) ;
}
if (_au1_px )puttok ( (unsigned char )71 ) ;
_au1_p -> _expr__O6.__C6_n_initializer = 0 ;
_name__dtor ( _au1_p , 1) ;
}
} _au0_this -> _enumdef_mem = 0 ;
puttok ( (unsigned char )74 ) ;
puttok ( (unsigned char )72 ) ;
}
;

# 1262 ""
extern char *make_local_name ();
char _name_print (_au0_this )
# 641 ""
struct name *_au0_this ;

# 1264 ""
{ 
# 1265 ""
if (_au0_this == 0 )errorFI_PC__ ( (int )'i' , (char *)"0->N::print()") ;
if (_au0_this -> _expr__O5.__C5_string == 0 ){ 
# 1267 ""
if (emode )((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned
# 1267 ""
int )'?' ))))): _flsbuf ( ((unsigned int )'?' ), out_file ) ;
return ;
}
switch (_au0_this -> _node_base ){ 
# 1271 ""
case 123 : 
# 1272 ""
( fputs ( (char *)_au0_this -> _expr__O5.__C5_string , out_file ) , (((-- out_file ->
# 1272 ""
__iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file )
# 1272 ""
)) ;
return ;
case 177 : 
# 1275 ""
_expr_print ( ((struct expr *)_au0_this )) ;
return ;
}
if (emode ){ 
# 1279 ""
Ptable _au2_tbl ;
char *_au2_cs ;
bit _au2_f ;

# 1280 ""
_au2_cs = 0 ;
_au2_f = 0 ;
if (_au0_this -> _expr__O4.__C4_tp ){ 
# 1283 ""
switch (_au0_this -> _expr__O4.__C4_tp -> _node_base ){ 
# 1284 ""
case 76 : 
# 1285 ""
case 108 : 
# 1286 ""
_au2_f = 1 ;
default : 
# 1288 ""
if (_au2_tbl = _au0_this -> _expr__O7.__C7_n_table ){ 
# 1289 ""
if (_au2_tbl == gtbl ){ 
# 1290 ""
if (_au2_f == 0 )fputs ( (char *)"::",
# 1290 ""
out_file ) ;
}
else { 
# 1293 ""
if (_au2_tbl -> _table_t_name ){ 
# 1294 ""
_au2_cs = _au2_tbl -> _table_t_name -> _expr__O5.__C5_string ;
fprintf ( out_file , (char *)"%s::", _au2_cs ) ;
}
}
}
if ((_au0_this -> _name_n_scope == 136 )&& (strcmp ( (char *)_au0_this -> _expr__O5.__C5_string , (char *)"this") == 0 )){ 
# 1300 ""
Ptype _au5_tt ;
Pname _au5_cn ;

# 1300 ""
_au5_tt = (((struct ptr *)_au0_this -> _expr__O4.__C4_tp ))-> _pvtyp_typ ;
_au5_cn = (((struct basetype *)_au5_tt ))-> _basetype_b_name ;
fprintf ( out_file , (char *)"%s::", _au5_cn -> _expr__O5.__C5_string ) ;
}
case 6 : 
# 1305 ""
case 13 : 
# 1306 ""
break ;
}
nop :
# 1309 ""
switch (_au0_this -> _name_n_oper ){ 
# 1310 ""
case 97 : 
# 1311 ""
fputs ( (char *)"operator ", out_file ) ;
if (_au0_this -> _expr__O4.__C4_tp )_type_dcl_print ( (((struct fct *)_au0_this -> _expr__O4.__C4_tp ))-> _fct_returns , (struct name *)0 ) ;
break ;
case 0 : 
# 1315 ""
fputs ( (char *)_au0_this -> _expr__O5.__C5_string , out_file ) ;
break ;
case 162 : 
# 1318 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'~' ))))): _flsbuf (
# 1318 ""
((unsigned int )'~' ), out_file ) ;
case 161 : 
# 1320 ""
if (_au2_cs )
# 1321 ""
fputs ( (char *)_au2_cs , out_file ) ;
else { 
# 1323 ""
fputs ( (char *)"constructor", out_file ) ;
_au2_f = 0 ;
}
break ;
case 123 : 
# 1328 ""
fputs ( (char *)_au0_this -> _expr__O5.__C5_string , out_file ) ;
break ;
default : 
# 1331 ""
fputs ( (char *)"operator ", out_file ) ;
fputs ( (char *)(keys [_au0_this -> _name_n_oper ]), out_file ) ;
break ;
}
if (_au2_f )fputs ( (char *)"()", out_file ) ;
}
else { 
# 1338 ""
if (_au0_this -> _name_n_oper )goto nop ;
if (_au0_this -> _expr__O5.__C5_string )fputs ( (char *)_au0_this -> _expr__O5.__C5_string , out_file ) ;
}
return ;
}
{ char *_au1_sig ;
Pclass _au1_cl ;
int _au1_i ;

# 1343 ""
_au1_sig = 0 ;
_au1_cl = 0 ;
_au1_i = _au0_this -> _name_n_union ;
if (_au0_this -> _expr__O4.__C4_tp ){ 
# 1347 ""
Ptable _au2_tbl ;
switch (_au0_this -> _expr__O4.__C4_tp -> _node_base ){ 
# 1349 ""
default : 
# 1350 ""
if (_au2_tbl = _au0_this -> _expr__O7.__C7_n_table ){ 
# 1351 ""
Pname _au4_tn ;
if (_au2_tbl == gtbl ){ 
# 1353 ""
if (_au1_i ){ 
# 1354 ""
if (_au0_this -> _name_n_anon )
# 1355 ""
fprintf ( out_file , (char *)"__O%d.%s.", _au1_i , _au0_this -> _name_n_anon )
# 1355 ""
;
else fprintf ( out_file , (char *)"__O%d.", _au1_i ) ;
}
break ;
}
if (_au4_tn = _au2_tbl -> _table_t_name ){ 
# 1361 ""
_au1_cl = (((struct classdef *)_au4_tn -> _expr__O4.__C4_tp ));
if (_au1_i ){ 
# 1363 ""
if ((((_au1_cl -> _classdef_string [0 ])== '_' )&& ((_au1_cl -> _classdef_string [1 ])== '_' ))&& ((_au1_cl -> _classdef_string [2 ])== 'C' ))
# 1366 ""
{ 
# 1367 ""
if (_au0_this ->
# 1367 ""
_name_n_anon )
# 1368 ""
fprintf ( out_file , (char *)"__O%d.%s.", _au1_i , _au0_this -> _name_n_anon ) ;
else fprintf ( out_file , (char *)"__O%d.", _au1_i ) ;
}
else 
# 1372 ""
if (_au1_cl -> _classdef_lex_level )
# 1373 ""
{ 
# 1374 ""
char *_au7_str ;

# 1374 ""
_au7_str = make_local_name ( _au1_cl , 1 ) ;
fprintf ( out_file , (char *)"__O%d%s.", _au1_i , _au7_str ) ;
_delete ( (char *)_au7_str ) ;
}
else 
# 1379 ""
fprintf ( out_file , (char *)"__O%d__%d%s.", _au1_i , _au1_cl -> _classdef_strlen , _au1_cl -> _classdef_string ) ;
_au1_cl = 0 ;
}
else if (((((_au1_cl -> _classdef_string [0 ])== '_' )&& ((_au1_cl -> _classdef_string [1 ])== '_' ))&& ((_au1_cl -> _classdef_string [2 ])== 'C' ))&& (_au0_this -> _name_n_stclass != 31 ))
# 1386 ""
_au1_cl =
# 1386 ""
0 ;
break ;
}
}
switch (_au0_this -> _name_n_stclass ){ 
# 1391 ""
case 31 : 
# 1392 ""
case 14 : 
# 1393 ""
if (_au1_i )
# 1394 ""
fprintf ( out_file , (char *)"__O%d.", _au1_i ) ;
# 1394 ""
else 
# 1395 ""
if ((_au0_this -> _name_n_sto == 31 )&& (_au0_this -> _expr__O4.__C4_tp -> _node_base != 108 )){ 
# 1396 ""
if (_au0_this -> _name_lex_level == 0 )
# 1397 ""
fputs ( (char
# 1397 ""
*)"__S", out_file ) ;
else 
# 1399 ""
fprintf ( out_file , (char *)"__%d", _au0_this -> _name_lex_level ) ;
}
break ;
default : 
# 1403 ""
if ((((_au0_this -> _expr__O5.__C5_string [0 ])!= '_' )|| ((_au0_this -> _expr__O5.__C5_string [1 ])!= '_' ))|| ((_au0_this -> _expr__O5.__C5_string [2 ])!= 'C' )){ 
# 1404 ""
if (_au1_i )
# 1405 ""
{
# 1405 ""

# 1406 ""
if (_au0_this -> _name_n_anon )
# 1407 ""
fprintf ( out_file , (char *)"__%d__O%d.%s.", _au0_this -> _name_lex_level - 1 , _au1_i , _au0_this -> _name_n_anon ) ;
else fprintf ( out_file , (char *)"__%d__O%d.", _au0_this -> _name_lex_level - 1 , _au1_i ) ;
}
else 
# 1411 ""
fprintf ( out_file , (char *)"__%d", _au0_this -> _name_lex_level ) ;
}
}
break ;
case 6 : 
# 1416 ""
case 13 : 
# 1417 ""
break ;
}
if (_au0_this -> _expr__O4.__C4_tp -> _node_base == 108 ){ 
# 1420 ""
_au1_sig = (((struct fct *)_au0_this -> _expr__O4.__C4_tp ))-> _fct_f_signature ;
if (_au1_sig && ((_au1_sig [0 ])== 0 ))_au1_sig = 0 ;
}
}
if (_au0_this -> _expr__O5.__C5_string ){ 
# 1425 ""
fputs ( (char *)_au0_this -> _expr__O5.__C5_string , out_file ) ;
if (_au1_cl ){ 
# 1427 ""
if (_au1_cl -> _classdef_lex_level ){ 
# 1428 ""
char *_au4_str ;

# 1428 ""
_au4_str = (_au4_str = make_local_name ( _au1_cl , 1 ) );
fputs ( (char *)_au4_str , out_file ) ;
_delete ( (char *)_au4_str ) ;
}
else fprintf ( out_file , (char *)"__%d%s", _au1_cl -> _classdef_strlen , _au1_cl -> _classdef_string ) ;
}
if (_au1_sig ){ 
# 1435 ""
if (_au1_cl == 0 )fputs ( (char *)"__", out_file ) ;
fputs ( (char *)_au1_sig , out_file ) ;
}
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int
# 1438 ""
)' ' ), out_file ) ;
}
}
}
;

# 1441 ""
char _type_print (_au0_this )
# 289 ""
struct type *_au0_this ;

# 1442 ""
{ 
# 1443 ""
switch (_au0_this -> _node_base ){ 
# 1444 ""
case 125 : 
# 1445 ""
case 158 : 
# 1446 ""
case 110 : 
# 1447 ""
_type_dcl_print ( (struct type *)(((struct ptr *)_au0_this )),
# 1447 ""
(struct name *)0 ) ;
break ;
case 108 : 
# 1450 ""
_fct_dcl_print ( ((struct fct *)_au0_this )) ;
break ;
case 6 : 
# 1453 ""
case 13 : 
# 1454 ""
if (emode )
# 1455 ""
fprintf ( out_file , (char *)"%k", _au0_this -> _node_base ) ;
else 
# 1457 ""
fprintf ( out_file , (char *)"struct %s *", (((struct classdef *)_au0_this ))-> _classdef_string ) ;
break ;
case 97 : 
# 1460 ""
if (Cast ){ 
# 1461 ""
_type_print ( (((struct basetype *)_au0_this ))-> _basetype_b_name -> _expr__O4.__C4_tp ) ;
break ;
}
default : 
# 1465 ""
_basetype_dcl_print ( ((struct basetype *)_au0_this )) ;
}
}
;

# 1468 ""
char *_type_signature (_au0_this , _au0_p )
# 289 ""
struct type *_au0_this ;

# 1468 ""
register char *_au0_p ;
{ 
# 1470 ""
Ptype _au1_t ;
int _au1_pp ;

# 1470 ""
_au1_t = _au0_this ;
_au1_pp = 0 ;
xx :
# 1473 ""
switch (_au1_t -> _node_base ){ 
# 1474 ""
case 97 : 
# 1475 ""
if ((((struct basetype *)_au1_t ))-> _basetype_b_const )(*(_au0_p ++ ))= 'C' ;
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto xx ;
case 110 : 
# 1479 ""
if (_au1_pp && (((struct vec *)_au1_t ))-> _vec_size ){ 
# 1480 ""
(*(_au0_p ++ ))= 'A' ;
sprintf ( _au0_p , (char *)"%d\0", (((struct vec *)_au1_t ))-> _vec_size ) ;
while (*(++ _au0_p ));
(*(_au0_p ++ ))= '_' ;
}
else 
# 1486 ""
(*(_au0_p ++ ))= 'P' ;
_au1_t = (((struct vec *)_au1_t ))-> _pvtyp_typ ;
_au1_pp = 1 ;
goto xx ;
case 125 : 
# 1491 ""
if ((((struct ptr *)_au1_t ))-> _ptr_rdo )(*(_au0_p ++ ))= 'C' ;
if ((((struct ptr *)_au1_t ))-> _ptr_memof ){ 
# 1493 ""
Pclass _au3_cl ;
register char *_au3_s ;
int _au3_d ;

# 1493 ""
_au3_cl = (((struct ptr *)_au1_t ))-> _ptr_memof ;
_au3_s = _au3_cl -> _classdef_string ;
_au3_d = _au3_cl -> _classdef_strlen ;
if (_au3_d == 0 )_au3_cl -> _classdef_strlen = (_au3_d = strlen ( (char *)_au3_s ) );
(*(_au0_p ++ ))= 'M' ;
if (_au3_d / 10 )(*(_au0_p ++ ))= ('0' + (_au3_d / 10 ));
(*(_au0_p ++ ))= ('0' + (_au3_d % 10 ));
while ((*(_au0_p ++ ))= (*(_au3_s ++ )));
-- _au0_p ;
}
else 
# 1504 ""
(*(_au0_p ++ ))= 'P' ;
_au1_t = (((struct ptr *)_au1_t ))-> _pvtyp_typ ;
_au1_pp = 1 ;
goto xx ;
case 158 : 
# 1509 ""
(*(_au0_p ++ ))= 'R' ;
_au1_t = (((struct ptr *)_au1_t ))-> _pvtyp_typ ;
_au1_pp = 1 ;
goto xx ;
case 108 : 
# 1514 ""
{ Pfct _au3_f ;
Pname _au3_n ;

# 1514 ""
_au3_f = (((struct fct *)_au1_t ));
_au3_n = _au3_f -> _fct_argtype ;
if (_au3_f -> _fct_f_const )(*(_au0_p ++ ))= 'C' ;
if (_au3_f -> _fct_f_static )(*(_au0_p ++ ))= 'S' ;
(*(_au0_p ++ ))= 'F' ;
if (_au3_n == 0 )
# 1520 ""
(*(_au0_p ++ ))= 'v' ;
else 
# 1522 ""
for(;_au3_n ;_au3_n = _au3_n -> _name_n_list ) { 
# 1523 ""
int _au4_i ;

# 1523 ""
_au4_i = 0 ;
{ Pname _au4_nn ;

# 1524 ""
_au4_nn = _au3_f -> _fct_argtype ;

# 1524 ""
for(;_au3_n != _au4_nn ;_au4_nn = _au4_nn -> _name_n_list ) { 
# 1525 ""
_au4_i ++ ;
if ((_au4_nn -> _expr__O4.__C4_tp == _au3_n -> _expr__O4.__C4_tp )|| (_type_check ( _au4_nn -> _expr__O4.__C4_tp , _au3_n -> _expr__O4.__C4_tp , (unsigned char )0 ) ==
# 1526 ""
0 )){ 
# 1527 ""
int _au6_x ;
Pname _au6_nnn ;

# 1527 ""
_au6_x = 1 ;
_au6_nnn = _au3_n ;
while ((_au6_nnn = _au6_nnn -> _name_n_list )&& (_au6_x < 9 )){ 
# 1530 ""
if ((_au6_nnn -> _expr__O4.__C4_tp == _au3_n -> _expr__O4.__C4_tp )|| (_type_check ( _au6_nnn -> _expr__O4.__C4_tp ,
# 1530 ""
_au3_n -> _expr__O4.__C4_tp , (unsigned char )0 ) == 0 ))
# 1531 ""
{ 
# 1532 ""
_au6_x ++ ;
_au3_n = _au6_nnn ;
}
else 
# 1536 ""
break ;
}
if (_au6_x == 1 )
# 1539 ""
(*(_au0_p ++ ))= 'T' ;
else { 
# 1541 ""
(*(_au0_p ++ ))= 'N' ;
(*(_au0_p ++ ))= ('0' + _au6_x );
}
if (9 < _au4_i )(*(_au0_p ++ ))= ('0' + (_au4_i / 10 ));
(*(_au0_p ++ ))= ('0' + (_au4_i % 10 ));
goto zk ;
}
}
_au0_p = _type_signature ( _au3_n -> _expr__O4.__C4_tp , _au0_p ) ;
zk :;
}
}

# 1552 ""
if (_au3_f -> _fct_nargs_known == 155 )(*(_au0_p ++ ))= 'e' ;
if (_au1_pp ){ 
# 1554 ""
(*(_au0_p ++ ))= '_' ;
_au0_p = _type_signature ( _au3_f -> _fct_returns , _au0_p ) ;
}
(*_au0_p )= 0 ;
return _au0_p ;
}
}
if ((((struct basetype *)_au1_t ))-> _basetype_b_const )(*(_au0_p ++ ))= 'C' ;
if ((((struct basetype *)_au1_t ))-> _basetype_b_unsigned )(*(_au0_p ++ ))= 'U' ;
{ register char *_au1_s ;
int _au1_d ;
Pclass _au1_cl ;
switch (_au1_t -> _node_base ){ 
# 1567 ""
case 141 : break ;
case 138 : break ;
case 38 : (*(_au0_p ++ ))= 'v' ;

# 1569 ""
break ;
case 5 : (*(_au0_p ++ ))= 'c' ;

# 1570 ""
break ;
case 29 : (*(_au0_p ++ ))= 's' ;

# 1571 ""
break ;
case 21 : (*(_au0_p ++ ))= 'i' ;

# 1572 ""
break ;
case 22 : (*(_au0_p ++ ))= 'l' ;

# 1573 ""
break ;
case 15 : (*(_au0_p ++ ))= 'f' ;

# 1574 ""
break ;
case 11 : (*(_au0_p ++ ))= 'd' ;

# 1575 ""
break ;
case 181 : (*(_au0_p ++ ))= 'r' ;

# 1576 ""
break ;
case 121 : 
# 1578 ""
{ Penum _au3_en ;

# 1578 ""
_au3_en = (((struct enumdef *)(((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
_au1_s = _au3_en -> _enumdef_string ;
_au1_d = _au3_en -> _enumdef_strlen ;
if (_au1_d == 0 )_au3_en -> _enumdef_strlen = (_au1_d = strlen ( (char *)_au1_s ) );
goto pppp ;
}
case 119 : 
# 1585 ""
{ _au1_cl = (((struct classdef *)(((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
_au1_s = _au1_cl -> _classdef_string ;
_au1_d = _au1_cl -> _classdef_strlen ;
if (_au1_d == 0 )_au1_cl -> _classdef_strlen = (_au1_d = strlen ( (char *)_au1_s ) );
pppp :
# 1590 ""
if (_au1_d / 10 )(*(_au0_p ++ ))= ('0' + (_au1_d / 10 ));
(*(_au0_p ++ ))= ('0' + (_au1_d % 10 ));
while ((*(_au0_p ++ ))= (*(_au1_s ++ )));
-- _au0_p ;
break ;
}
case 114 : 
# 1597 ""
default : 
# 1598 ""
{ 
# 1602 ""
struct ea _au0__V14 ;

# 1598 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"signature of %k", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_i = ((long )_au1_t ->
# 1598 ""
_node_base )), ((((struct ea *)(& _au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
(*_au0_p )= 0 ;
return _au0_p ;
}
}
;

# 1603 ""
char _basetype_dcl_print (_au0_this )
# 434 ""
struct basetype *_au0_this ;

# 1604 ""
{ 
# 1605 ""
Pname _au1_nn ;
Pclass _au1_cl ;
if (emode ){ 
# 1608 ""
if (_au0_this -> _basetype_b_virtual )puttok ( (unsigned char )77 ) ;
if (_au0_this -> _basetype_b_inline )puttok ( (unsigned char )75 ) ;
if (_au0_this -> _basetype_b_const )puttok ( (unsigned char )26 ) ;
}
if (_au0_this -> _basetype_b_unsigned )puttok ( (unsigned char )37 ) ;
switch (_au0_this -> _node_base ){ 
# 1614 ""
case 141 : 
# 1615 ""
if (emode )
# 1616 ""
fputs ( (char *)"any ", out_file ) ;
else 
# 1618 ""
fputs ( (char *)"int ", out_file ) ;
break ;
case 138 : 
# 1621 ""
if (emode )
# 1622 ""
fputs ( (char *)"zero ", out_file ) ;
else 
# 1624 ""
fputs ( (char *)"int ", out_file ) ;
break ;
case 38 : 
# 1627 ""
if ((emode == 0 )&& (ansi_opt == 0 )){ 
# 1628 ""
puttok ( (unsigned char )5 ) ;
break ;
}
case 5 : 
# 1632 ""
case 29 : 
# 1633 ""
case 21 : 
# 1634 ""
case 22 : 
# 1635 ""
case 15 : 
# 1636 ""
case 11 : 
# 1637 ""
case 181 :
# 1637 ""

# 1638 ""
puttok ( _au0_this -> _node_base ) ;
break ;
case 121 : 
# 1641 ""
_au1_nn = _au0_this -> _basetype_b_name ;
eob :
# 1643 ""
if (emode == 0 )
# 1644 ""
_basetype_dcl_print ( (((struct enumdef *)_au1_nn -> _expr__O4.__C4_tp ))-> _enumdef_e_type ) ;
else { 
# 1646 ""
puttok ( (unsigned char )13 ) ;
_name_print ( _au1_nn ) ;
}
break ;
case 119 : 
# 1651 ""
_au1_nn = _au0_this -> _basetype_b_name ;
cob :
# 1653 ""
_au1_cl = (((struct classdef *)_au1_nn -> _expr__O4.__C4_tp ));
if (_au1_cl && ((_au1_cl -> _classdef_csu == 36 )|| (_au1_cl -> _classdef_csu == 167 )))
# 1655 ""
puttok ( (unsigned char )36 ) ;
else 
# 1657 ""
puttok ( (unsigned char )32 ) ;
{ 
# 1659 ""
char *_au3_s ;

# 1659 ""
_au3_s = 0 ;
if (_au1_cl && _au1_cl -> _classdef_lex_level )_au3_s = make_local_name ( _au1_cl , (int )0 ) ;
( fputs ( (char *)(_au3_s ? _au3_s : _au1_nn -> _expr__O5.__C5_string ), out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int
# 1661 ""
)((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
_delete ( (char *)_au3_s ) ;
}
break ;
case 97 : 
# 1666 ""
if (emode == 0 ){ 
# 1667 ""
switch (_au0_this -> _basetype_b_name -> _expr__O4.__C4_tp -> _node_base ){ 
# 1668 ""
case 119 : 
# 1669 ""
_au1_nn = (((struct
# 1669 ""
basetype *)_au0_this -> _basetype_b_name -> _expr__O4.__C4_tp ))-> _basetype_b_name ;
goto cob ;
case 121 : 
# 1672 ""
_au1_nn = (((struct basetype *)_au0_this -> _basetype_b_name -> _expr__O4.__C4_tp ))-> _basetype_b_name ;
goto eob ;
}
}
_name_print ( _au0_this -> _basetype_b_name ) ;
break ;
default : 
# 1679 ""
if (emode ){ 
# 1680 ""
if (((0 < _au0_this -> _node_base )&& (_au0_this -> _node_base <= 255 ))&& (keys [_au0_this -> _node_base ]))
# 1681 ""
fprintf ( out_file ,
# 1681 ""
(char *)" %s", keys [_au0_this -> _node_base ]) ;
else 
# 1683 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'?' ))))): _flsbuf ( ((unsigned
# 1683 ""
int )'?' ), out_file ) ;
}
else 
# 1686 ""
{ 
# 1688 ""
struct ea _au0__V15 ;

# 1688 ""
struct ea _au0__V16 ;

# 1686 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%p->BT::dcl_print(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 1686 ""
((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1686 ""
_node_base )), ((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;

# 1689 ""
Pbase memptr_type ;
char _type_dcl_print (_au0_this , _au0_n )
# 289 ""
struct type *_au0_this ;

# 1690 ""
Pname _au0_n ;
{ 
# 1692 ""
Ptype _au1_t ;
Pptr _au1_p ;
TOK _au1_pre ;

# 1692 ""
_au1_t = _au0_this ;

# 1694 ""
_au1_pre = 0 ;
if (_au1_t == 0 )errorFI_PC__ ( (int )'i' , (char *)"0->dcl_print()") ;
if (_au0_n && (_au0_n -> _expr__O4.__C4_tp != _au1_t )){ 
# 1810 ""
struct ea _au0__V17 ;

# 1810 ""
struct ea _au0__V18 ;

# 1696 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"not %n'sT (%p)", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)_au0_n )),
# 1696 ""
((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_p = ((char *)_au1_t )),
# 1696 ""
((((struct ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _node_base == 76 ){ 
# 1698 ""
{ Plist _au2_gl ;

# 1698 ""
_au2_gl = (((struct gen *)_au0_this ))-> _gen_fct_list ;

# 1698 ""
for(;_au2_gl ;_au2_gl = _au2_gl -> _name_list_l ) { 
# 1699 ""
Pname _au3_nn ;

# 1699 ""
_au3_nn = _au2_gl -> _name_list_f ;
_type_dcl_print ( _au3_nn -> _expr__O4.__C4_tp , _au3_nn ) ;
if (_au2_gl -> _name_list_l )puttok ( (unsigned char )72 ) ;
}
return ;
}
}

# 1705 ""
tbuf = (tbufvec [freetbuf ]);
if (tbuf == 0 ){ 
# 1707 ""
if (freetbuf == 9)errorFI_PC__ ( (int )'i' , (char *)"AT nesting overflow") ;
(tbufvec [freetbuf ])= (tbuf = (((struct dcl_buf *)_new ( (long )(sizeof (struct dcl_buf ))) )));
}
freetbuf ++ ;
( (tbuf -> _dcl_buf_b = 0 ), ( (tbuf -> _dcl_buf_n = _au0_n ), (tbuf -> _dcl_buf_li = (tbuf -> _dcl_buf_ri = 0 ))) )
# 1711 ""
;
if (_au0_n && _au0_n -> _name_n_xref )( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= ((unsigned char )125 ))) ;
while (_au1_t ){ 
# 1714 ""
TOK _au2_k ;
switch (_au1_t -> _node_base ){ 
# 1716 ""
case 125 : 
# 1717 ""
_au1_p = (((struct ptr *)_au1_t ));
_au2_k = (_au1_p -> _ptr_rdo ? 163 : 125 );
goto ppp ;
case 158 : 
# 1721 ""
_au1_p = (((struct ptr *)_au1_t ));
_au2_k = (_au1_p -> _ptr_rdo ? 164 : 158 );
ppp :
# 1724 ""
if (_au1_p -> _ptr_memof ){ 
# 1725 ""
if (emode ){ 
# 1726 ""
( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= _au2_k )) ;
( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= 173 ), ((tbuf -> _dcl_buf_lnode [tbuf -> _dcl_buf_li ])= _au1_p -> _ptr_memof )) ;
}
else { 
# 1730 ""
_au1_t = _au1_p -> _pvtyp_typ ;
while (_au1_t -> _node_base == 97 )_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au1_t -> _node_base == 108 ){ 
# 1733 ""
extern Pbase mptr_type ;
( (tbuf -> _dcl_buf_b = mptr_type )) ;
goto zaq ;
}
else 
# 1738 ""
( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= _au2_k )) ;
}
}
else 
# 1742 ""
( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= _au2_k )) ;
_au1_pre = 125 ;
_au1_t = _au1_p -> _pvtyp_typ ;
break ;
case 110 : 
# 1747 ""
{ Pvec _au4_v ;

# 1747 ""
_au4_v = (((struct vec *)_au1_t ));
if ((Cast && (_au1_pre != 125 ))&& (_au1_pre != 110 )){ 
# 1749 ""
( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= ((unsigned char )125 )))
# 1749 ""
;
_au1_pre = 125 ;
}
else { 
# 1753 ""
if (_au1_pre == 125 )( ( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= ((unsigned char )40 ))) ,
# 1753 ""
( ((tbuf -> _dcl_buf_right [++ tbuf -> _dcl_buf_ri ])= ((unsigned char )41 )), ((tbuf -> _dcl_buf_rnode [tbuf -> _dcl_buf_ri ])= ((struct node *)0 ))) )
# 1753 ""
;
( ((tbuf -> _dcl_buf_right [++ tbuf -> _dcl_buf_ri ])= ((unsigned char )110 )), ((tbuf -> _dcl_buf_rnode [tbuf -> _dcl_buf_ri ])= ((struct node *)_au4_v ))) ;
# 1754 ""

# 1755 ""
_au1_pre = 110 ;
}
_au1_t = _au4_v -> _pvtyp_typ ;
break ;
}
case 108 : 
# 1761 ""
{ Pfct _au4_f ;

# 1761 ""
_au4_f = (((struct fct *)_au1_t ));
if (_au1_pre == 125 )
# 1763 ""
( ( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= ((unsigned char )40 ))) , ( ((tbuf ->
# 1763 ""
_dcl_buf_right [++ tbuf -> _dcl_buf_ri ])= ((unsigned char )41 )), ((tbuf -> _dcl_buf_rnode [tbuf -> _dcl_buf_ri ])= ((struct node *)0 ))) ) ;
else if ((emode && _au4_f -> _fct_memof )&& (_au0_n == 0 ))
# 1765 ""
( ((tbuf -> _dcl_buf_left [++ tbuf -> _dcl_buf_li ])= 173 ), ((tbuf -> _dcl_buf_lnode [tbuf ->
# 1765 ""
_dcl_buf_li ])= _au4_f -> _fct_memof )) ;
( ((tbuf -> _dcl_buf_right [++ tbuf -> _dcl_buf_ri ])= ((unsigned char )108 )), ((tbuf -> _dcl_buf_rnode [tbuf -> _dcl_buf_ri ])= ((struct node *)_au4_f ))) ;
# 1766 ""

# 1767 ""
_au1_pre = 108 ;
_au1_t = (_au4_f -> _fct_s_returns ? _au4_f -> _fct_s_returns : _au4_f -> _fct_returns );
break ;
}
case 114 : 
# 1772 ""
( ((tbuf -> _dcl_buf_right [++ tbuf -> _dcl_buf_ri ])= ((unsigned char )114 )), ((tbuf -> _dcl_buf_rnode [tbuf -> _dcl_buf_ri ])= ((struct
# 1772 ""
node *)_au1_t ))) ;
( (tbuf -> _dcl_buf_b = (((struct basetype *)(((struct basetype *)_au1_t ))-> _basetype__O3.__C3_b_fieldtype )))) ;
_au1_t = 0 ;
break ;
case 0 : 
# 1777 ""
errorFI_PC__ ( (int )'i' , (char *)"noBT(B=0)") ;
case 97 : 
# 1779 ""
if (Cast ){ 
# 1780 ""
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
break ;
}
default : 
# 1784 ""
if (emode ){ 
# 1785 ""
char *_au4_s ;
{ Ptype _au4_tt ;

# 1786 ""
_au4_tt = _au1_t ;

# 1786 ""
for(;_au4_tt -> _node_base == 97 ;_au4_tt = (((struct basetype *)_au4_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ) ;
switch (_au4_tt -> _node_base ){ 
# 1788 ""
case 6 : 
# 1789 ""
_au4_s = (((struct classdef *)_au4_tt ))-> _classdef_string ;
if ((((_au4_s [0 ])== '_' )&& ((_au4_s [1 ])== '_' ))&& ((_au4_s [2 ])== 'C' ))_au4_s = "class";
goto fret ;
case 13 : 
# 1793 ""
_au4_s = "enum";
goto fret ;
case 76 : 
# 1796 ""
_au4_s = "overloaded";
fret :
# 1798 ""
fputs ( (char *)_au4_s , out_file ) ;
freetbuf -- ;
return ;
}
}
}

# 1803 ""
( (tbuf -> _dcl_buf_b = (((struct basetype *)_au1_t )))) ;
goto zaq ;
}
}
zaq :
# 1808 ""
_dcl_buf_put ( tbuf ) ;
freetbuf -- ;
}
;

# 1811 ""
char _fct_dcl_print (_au0_this )
# 472 ""
struct fct *_au0_this ;

# 1812 ""
{ 
# 1813 ""
Pname _au1_nn ;

# 1829 ""
Pname _au1_at ;

# 1814 ""
if (emode ){ 
# 1815 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf (
# 1815 ""
((unsigned int )'(' ), out_file ) ;
for(_au1_nn = _au0_this -> _fct_argtype ;_au1_nn ;) { 
# 1817 ""
_type_dcl_print ( _au1_nn -> _expr__O4.__C4_tp , (struct name *)0 ) ;
if (_au1_nn = _au1_nn -> _name_n_list )puttok ( (unsigned char )71 ) ;
else 
# 1818 ""
break ;
}
switch (_au0_this -> _fct_nargs_known ){ 
# 1821 ""
case 0 : 
# 1822 ""
case 155 : puttok ( (unsigned char )155 ) ;

# 1822 ""
break ;
}
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1824 ""
)')' ), out_file ) ;
if (_au0_this -> _fct_f_const )puttok ( (unsigned char )26 ) ;
if (_au0_this -> _fct_f_static )puttok ( (unsigned char )31 ) ;
return ;
}
_au1_at = _au0_this -> _fct_f_args ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'(' ))))): _flsbuf ( ((unsigned int
# 1830 ""
)'(' ), out_file ) ;
if (ansi_opt ){ 
# 1832 ""
_au1_at = (_au0_this -> _fct_f_this ? _au0_this -> _fct_f_this : (_au0_this -> _fct_f_result ? _au0_this -> _fct_f_result : _au0_this -> _fct_argtype ));
if (_au1_at == 0 ){ 
# 1834 ""
if (_au0_this -> _fct_nargs_known == 155 ){ 
# 1835 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++
# 1835 ""
))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int )')' ), out_file ) ;
return ;
}
puttok ( (unsigned char )38 ) ;
}
else if (_au0_this -> _fct_body && (Cast == 0 ))
# 1841 ""
_name_dcl_print ( _au1_at , (unsigned char )71 ) ;
else { 
# 1843 ""
for(_au1_nn = _au1_at ;_au1_nn ;) { 
# 1844 ""
_type_dcl_print ( _au1_nn -> _expr__O4.__C4_tp , _au1_nn ) ;
if (_au1_nn = _au1_nn -> _name_n_list )puttok ( (unsigned char )71 ) ;
else 
# 1845 ""
break ;
}
}
if (_au0_this -> _fct_nargs_known == 155 )fputs ( (char *)",...", out_file ) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1849 ""
)')' ), out_file ) ;
}
else { 
# 1852 ""
if (_au0_this -> _fct_body && (Cast == 0 )){ 
# 1853 ""
for(_au1_nn = _au1_at ;_au1_nn ;) { 
# 1854 ""
_name_print ( _au1_nn ) ;
if (_au1_nn = _au1_nn -> _name_n_list )puttok ( (unsigned char )71 ) ;
else 
# 1855 ""
break ;
}
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned int
# 1857 ""
)')' ), out_file ) ;
}
else 
# 1860 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )')' ))))): _flsbuf ( ((unsigned
# 1860 ""
int )')' ), out_file ) ;
}
}
;

# 1863 ""
char print_body (_au0_f )Pfct _au0_f ;
{ 
# 1865 ""
if (Cast == 0 ){ 
# 1866 ""
if ((ansi_opt == 0 )&& _au0_f -> _fct_f_args )_name_dcl_print ( _au0_f -> _fct_f_args , (unsigned char )72 )
# 1866 ""
;
if (MAIN ){ 
# 1868 ""
fputs ( (char *)"{ _main(); ", out_file ) ;
_stmt_print ( (struct stmt *)_au0_f -> _fct_body ) ;
puttok ( (unsigned char )74 ) ;
}
else 
# 1873 ""
_stmt_print ( (struct stmt *)_au0_f -> _fct_body ) ;
}
}
;

# 1876 ""
Pbcl shared_seen ;
char _classdef_print_members (_au0_this )
# 378 ""
struct classdef *_au0_this ;

# 1878 ""
{ 
# 1879 ""
int _au1_i ;
Pbcl _au1_l ;

# 1904 ""
Pname _au1_nn ;

# 1880 ""
_au1_l = _au0_this -> _classdef_baselist ;
if (_au1_l ){ 
# 1882 ""
if (_au1_l -> _node_base == 85 ){ 
# 1883 ""
_classdef_print_members ( _au1_l -> _basecl_bclass ) ;
{ int _au3_boff ;
int _au3_ba ;
int _au3_xtra ;
int _au3_waste ;

# 1884 ""
_au3_boff = _au1_l -> _basecl_bclass -> _classdef_real_size ;
_au3_ba = _type_align ( (struct type *)_au1_l -> _basecl_bclass ) ;
_au3_xtra = (_au3_boff % _au3_ba );
_au3_waste = (_au3_xtra ? (_au3_ba - _au3_xtra ): 0);
if (_au3_waste ){ 
# 1889 ""
char *_au4_s ;

# 1889 ""
_au4_s = make_name ( (unsigned char )'W' ) ;
fprintf ( out_file , (char *)"char %s[%d];\n", _au4_s , _au3_waste ) ;
_delete ( (char *)_au4_s ) ;
}
_au1_l = _au1_l -> _basecl_next ;
}
}

# 1895 ""
for(;_au1_l ;_au1_l = _au1_l -> _basecl_next ) 
# 1896 ""
if (_au1_l -> _node_base == 85 ){ 
# 1897 ""
Pclass _au3_bcl ;

# 1897 ""
_au3_bcl = _au1_l -> _basecl_bclass ;
puttok ( (unsigned char )32 ) ;
( fputs ( (char *)_au3_bcl -> _classdef_string , out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++
# 1899 ""
))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
( (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'O' ))))): _flsbuf ( ((unsigned
# 1900 ""
int )'O' ), out_file ) ), fputs ( (char *)_au3_bcl -> _classdef_string , out_file ) ) ;
puttok ( (unsigned char )72 ) ;
}
}
for(_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_nn ;_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
# 1904 ""

# 1905 ""
if (((((((_au1_nn -> _node_base == 85 )&& (_au1_nn -> _name_n_union == 0 ))&& (_au1_nn -> _expr__O4.__C4_tp -> _node_base != 108 ))&& (_au1_nn -> _expr__O4.__C4_tp -> _node_base !=
# 1905 ""
76 ))&& (_au1_nn -> _expr__O4.__C4_tp -> _node_base != 6 ))&& (_au1_nn -> _expr__O4.__C4_tp -> _node_base != 13 ))&& (_au1_nn -> _name_n_stclass != 31 ))
# 1911 ""
{ 
# 1912 ""
if ((_au1_nn ->
# 1912 ""
_expr__O4.__C4_tp -> _node_base == 114 )&& ((((struct basetype *)_au1_nn -> _expr__O4.__C4_tp ))-> _basetype_b_bits == 0 ))continue ;
{ Pexpr _au3_i ;

# 1913 ""
_au3_i = _au1_nn -> _expr__O6.__C6_n_initializer ;
_au1_nn -> _expr__O6.__C6_n_initializer = 0 ;
_name_dcl_print ( _au1_nn , (unsigned char )0 ) ;
_au1_nn -> _expr__O6.__C6_n_initializer = _au3_i ;
}
}
}

# 1919 ""
for(_au1_l = _au0_this -> _classdef_baselist ;_au1_l ;_au1_l = _au1_l -> _basecl_next ) 
# 1920 ""
if ((_au1_l -> _node_base == 77 )&& _au1_l -> _basecl_ptr_offset ){ 
# 1921 ""
Pclass _au2_bcl ;
char *_au2_bs ;

# 1921 ""
_au2_bcl = _au1_l -> _basecl_bclass ;
_au2_bs = _au2_bcl -> _classdef_string ;
puttok ( (unsigned char )32 ) ;
( fputs ( (char *)_au2_bs , out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))=
# 1924 ""
(((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'*' ))))): _flsbuf ( ((unsigned int
# 1925 ""
)'*' ), out_file ) ;
( (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'P' ))))): _flsbuf ( ((unsigned
# 1926 ""
int )'P' ), out_file ) ), fputs ( (char *)_au2_bs , out_file ) ) ;
puttok ( (unsigned char )72 ) ;
}
}
;

# 1930 ""
char _classdef_print_vtbl (_au0_this , _au0_vtab )
# 378 ""
struct classdef *_au0_this ;

# 1930 ""
Pvirt _au0_vtab ;
{ 
# 1933 ""
int _au1_oo ;

# 1935 ""
char *_au1_str ;
char *_au1_s ;

# 1937 ""
struct vl *_au0__Xthis__ctor_vl ;

# 1932 ""
vlist = (struct vl *)( (_au0__Xthis__ctor_vl = 0 ), ( (_au0__Xthis__ctor_vl = (struct vl *)_new ( (long )(sizeof (struct vl))) ), (
# 1932 ""
(_au0__Xthis__ctor_vl -> _vl_cl = _au0_this ), ( (_au0__Xthis__ctor_vl -> _vl_vt = _au0_vtab ), ( (_au0__Xthis__ctor_vl -> _vl_next = vlist ), ((_au0__Xthis__ctor_vl ))) ) )
# 1932 ""
) ) ;
_au1_oo = vtbl_opt ;
vtbl_opt = -1;
_au1_str = (_au0_this -> _classdef_lex_level ? make_local_name ( _au0_this , (int )0 ) : (((char *)0 )));

# 1935 ""
_au1_s = vtbl_name ( _au0_vtab -> _virt_string , _au1_str ? _au1_str : _au0_this -> _classdef_string ) ;

# 1937 ""
vtbl_opt = _au1_oo ;
(_au1_s [2 ])= 'p' ;
fprintf ( out_file , (char *)"extern struct __mptr* %s;\n", _au1_s ) ;
_delete ( (char *)_au1_s ) ;
_delete ( (char *)_au1_str ) ;
}
;

# 1943 ""
struct vl *vlist = 0 ;
char really_really_print ();
int p2 (_au0_nn , _au0_t , _au0_cl , _au0_vtab , _au0_s )Pname _au0_nn ;

# 1945 ""
Ptype _au0_t ;

# 1945 ""
Pclass _au0_cl ;

# 1945 ""
Pvirt _au0_vtab ;

# 1945 ""
char *_au0_s ;
{ 
# 1947 ""
int _au1_init ;

# 1959 ""
int _au1_oo ;

# 1961 ""
char *_au1_sstr ;
char *_au1_ss ;

# 1948 ""
if (_au0_t -> _node_base == 108 ){ 
# 1949 ""
Pfct _au2_f ;

# 1949 ""
_au2_f = (((struct fct *)_au0_t ));
if ((((_au0_nn -> _expr__O6.__C6_n_initializer || (_au0_nn -> _name_n_sto == 31 ))|| _au2_f -> _fct_f_inline )|| _au2_f -> _fct_f_imeasure )|| (_au2_f -> _fct_f_virtual == 0 ))
# 1954 ""
return (int
# 1954 ""
)0 ;
_au1_init = (_au2_f -> _fct_body != 0 );
}
else 
# 1958 ""
_au1_init = (_au0_nn -> _expr__O6.__C6_n_initializer != 0 );
_au1_oo = vtbl_opt ;
vtbl_opt = 1 ;
_au1_sstr = (_au0_cl -> _classdef_lex_level ? make_local_name ( _au0_cl , (int )0 ) : (((char *)0 )));

# 1961 ""
_au1_ss = vtbl_name ( _au0_vtab -> _virt_string , _au1_sstr ? _au1_sstr : _au0_cl -> _classdef_string ) ;

# 1963 ""
if (_au1_init ){ 
# 1964 ""
really_really_print ( _au0_cl , _au0_vtab , _au1_ss , _au0_s ) ;
}
else { 
# 1967 ""
fprintf ( out_file , (char *)"extern struct __mptr %s[];\n", _au1_ss ) ;
(_au0_s [2 ])= 'p' ;
fprintf ( out_file , (char *)"struct __mptr* %s = ", _au0_s ) ;
fprintf ( out_file , (char *)"%s;\n", _au1_ss ) ;
}
vtbl_opt = _au1_oo ;
_delete ( (char *)_au1_ss ) ;
_delete ( (char *)_au1_sstr ) ;
return 1 ;
}
;

# 1977 ""
char _classdef_really_print (_au0_this , _au0_vtab )
# 378 ""
struct classdef *_au0_this ;

# 1977 ""
Pvirt _au0_vtab ;
{ 
# 1979 ""
int _au1_oo ;

# 1981 ""
char *_au1_str ;
char *_au1_s ;

# 1984 ""
int _au1_i ;
Pname _au1_nn ;

# 1979 ""
_au1_oo = vtbl_opt ;
vtbl_opt = -1;
_au1_str = (_au0_this -> _classdef_lex_level ? make_local_name ( _au0_this , (int )0 ) : (((char *)0 )));

# 1981 ""
_au1_s = vtbl_name ( _au0_vtab -> _virt_string , _au1_str ? _au1_str : _au0_this -> _classdef_string ) ;

# 1983 ""
vtbl_opt = _au1_oo ;
;
for(_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_nn ;_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
# 1985 ""

# 1986 ""
Ptype _au2_t ;

# 1986 ""
_au2_t = _au1_nn -> _expr__O4.__C4_tp ;
zse :
# 1988 ""
if (_au2_t )
# 1989 ""
switch (_au2_t -> _node_base ){ 
# 1990 ""
case 97 : 
# 1991 ""
_au2_t = (((struct basetype *)_au2_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto zse ;
case 108 : 
# 1994 ""
if (p2 ( _au1_nn , _au2_t , _au0_this , _au0_vtab , _au1_s ) )return ;
break ;
case 76 : 
# 1997 ""
{ { Plist _au4_gl ;

# 1997 ""
_au4_gl = (((struct gen *)_au2_t ))-> _gen_fct_list ;

# 1997 ""
for(;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) 
# 1998 ""
if (p2 ( _au4_gl -> _name_list_f , _au4_gl -> _name_list_f -> _expr__O4.__C4_tp , _au0_this , _au0_vtab , _au1_s ) )return
# 1998 ""
;
}
}
}
}

# 2002 ""
if (vtbl_opt ){ 
# 2003 ""
char *_au2_sstr ;
char *_au2_ss ;

# 2003 ""
_au2_sstr = (_au0_this -> _classdef_lex_level ? make_local_name ( _au0_this , (int )0 ) : (((char *)0 )));
_au2_ss = vtbl_name ( _au0_vtab -> _virt_string , _au1_str ? _au1_str : _au0_this -> _classdef_string ) ;
really_really_print ( _au0_this , _au0_vtab , _au2_ss , _au1_s ) ;
_delete ( (char *)_au2_ss ) ;
_delete ( (char *)_au2_sstr ) ;
}
_delete ( (char *)_au1_s ) ;
_delete ( (char *)_au1_str ) ;
}
;

# 2012 ""
extern char really_really_print (_au0__A19 , _au0_vtab , _au0_s , _au0_ss )Pclass _au0__A19 ;

# 2012 ""
Pvirt _au0_vtab ;

# 2012 ""
char *_au0_s ;

# 2012 ""
char *_au0_ss ;
{ 
# 2014 ""
Pname _au1_nn ;
int _au1_i ;

# 2039 ""
Pname _au1_n ;

# 2016 ""
for(_au1_i = 0 ;_au1_nn = (_au0_vtab -> _virt_virt_init [_au1_i ]). _velem_n ;_au1_i ++ ) { 
# 2017 ""
Pfct _au2_f ;

# 2017 ""
_au2_f = (((struct fct *)_au1_nn -> _expr__O4.__C4_tp ));
if (_au1_nn -> _expr__O6.__C6_n_initializer ){ 
# 2019 ""
static int _static_pv ;
if (_static_pv == 0 ){ 
# 2021 ""
fprintf ( out_file , (char *)"char __pure_virtual_called();\n") ;
_static_pv = 1 ;
}
continue ;
}
if (_au2_f -> _node_base != 108 ){ 
# 2055 ""
struct ea _au0__V20 ;

# 2026 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"vtbl %n", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )),
# 2026 ""
((((struct ea *)(& _au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_nn -> _name_n_dcl_printed == 0 ){ 
# 2028 ""
if (_au2_f -> _fct_f_inline && vtbl_opt )puttok ( (unsigned char )31 ) ;
if (_au2_f -> _fct_f_result == 0 )make_res ( _au2_f ) ;
{ Ptype _au3_r ;

# 2030 ""
_au3_r = (_au2_f -> _fct_s_returns ? _au2_f -> _fct_s_returns : _au2_f -> _fct_returns );
_type_print ( _au3_r ) ;
_name_print ( _au1_nn ) ;
fputs ( (char *)"()", out_file ) ;
puttok ( (unsigned char )72 ) ;
_au1_nn -> _name_n_dcl_printed = 1 ;
}
}
}

# 2038 ""
fprintf ( out_file , (char *)"struct __mptr %s[] = {0,0,0,\n", _au0_s ) ;
;
for(_au1_i = 0 ;_au1_n = (_au0_vtab -> _virt_virt_init [_au1_i ]). _velem_n ;_au1_i ++ ) { 
# 2041 ""
if (_au1_n -> _expr__O6.__C6_n_initializer )
# 2042 ""
fputs ( (char *)"0,0,(__vptp)__pure_virtual_called,\n", out_file ) ;
# 2042 ""
else 
# 2043 ""
{ 
# 2044 ""
fprintf ( out_file , (char *)"%d,0,(__vptp)", - (_au0_vtab -> _virt_virt_init [_au1_i ]). _velem_offset ) ;
_name_print ( _au1_n ) ;
_au1_n -> _name_n_addr_taken = 1 ;
fputs ( (char *)",\n", out_file ) ;
}
}
fputs ( (char *)"0,0,0};\n", out_file ) ;
(_au0_ss [2 ])= 'p' ;
fprintf ( out_file , (char *)"struct __mptr* %s = ", _au0_ss ) ;
(_au0_s [2 ])= 'v' ;
fprintf ( out_file , (char *)"%s;\n", _au0_s ) ;
}
;

# 2056 ""
extern char _ctype [];
extern char *src_file_name ;
extern char *vtbl_name (_au0_s1 , _au0_s2 )char *_au0_s1 ;

# 2058 ""
char *_au0_s2 ;
{ 
# 2060 ""
char *_au1_s3 ;
int _au1_ll ;
int _au1_ll2 ;
int _au1_ll3 ;
int _au1_sz ;

# 2066 ""
char *_au1_buf ;

# 2060 ""
_au1_s3 = (((vtbl_opt == -1)&& src_file_name )? src_file_name : (((char *)0 )));
_au1_ll = (_au0_s1 ? strlen ( (char *)_au0_s1 ) : 0);
_au1_ll2 = strlen ( (char *)_au0_s2 ) ;
_au1_ll3 = (_au1_s3 ? strlen ( (char *)_au1_s3 ) : 0);
_au1_sz = (((((_au1_ll + _au1_ll2 )+ _au1_ll3 )+ 20 )/ 32 )+ 1 );
_au1_sz *= 32 ;
_au1_buf = (((char *)_new ( (long )((sizeof (char ))* _au1_sz )) ));
if (_au1_s3 ){ 
# 2068 ""
if (_au0_s1 )
# 2069 ""
sprintf ( _au1_buf , (char *)"__vtbl__%d%s__%d%s__%s", _au1_ll , _au0_s1 , _au1_ll2 , _au0_s2 , _au1_s3 ) ;
else 
# 2071 ""
sprintf ( _au1_buf , (char *)"__vtbl__%d%s__%s", _au1_ll2 , _au0_s2 , _au1_s3 ) ;
}
else if (_au0_s1 )
# 2074 ""
sprintf ( _au1_buf , (char *)"__vtbl__%d%s__%d%s", _au1_ll , _au0_s1 , _au1_ll2 , _au0_s2 ) ;
else 
# 2076 ""
sprintf ( _au1_buf , (char *)"__vtbl__%d%s", _au1_ll2 , _au0_s2 ) ;
if (vtbl_opt == -1){ 
# 2078 ""
{ char *_au2_p ;

# 2078 ""
_au2_p = ((_au1_buf + _au1_ll2 )+ 11 );

# 2078 ""
for(;*_au2_p ;_au2_p ++ ) 
# 2079 ""
if ((! (((_ctype + 1 )[*_au2_p ])& 3))&& (! (((_ctype + 1 )[*_au2_p ])& 04 )))(*_au2_p )= '_' ;
}
}

# 2081 ""
return _au1_buf ;
}
;

# 2083 ""
char _classdef_print_all_vtbls (_au0_this , _au0_bcl )
# 378 ""
struct classdef *_au0_this ;

# 2083 ""
Pclass _au0_bcl ;
{ 
# 2085 ""
Pvirt _au1_blist ;

# 2091 ""
Pbcl _au1_b ;

# 2085 ""
for(_au1_blist = _au0_bcl -> _classdef_virt_list ;_au1_blist ;_au1_blist = _au1_blist -> _virt_next ) { 
# 2086 ""
if (_au0_this != _au1_blist -> _virt_vclass )continue ;
if (_au1_blist -> _virt_printed )continue ;
_classdef_print_vtbl ( _au0_this , _au1_blist ) ;
_au1_blist -> _virt_printed = 1 ;
}
for(_au1_b = _au0_bcl -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) 
# 2092 ""
_classdef_print_all_vtbls ( _au0_this , _au1_b -> _basecl_bclass ) ;
if (_au0_this == _au0_bcl )_au0_this -> _classdef_c_body = 0 ;
}
;

# 2095 ""
char _classdef_dcl_print (_au0_this , _au0__A21 )
# 378 ""
struct classdef *_au0_this ;

# 2095 ""
Pname _au0__A21 ;
{ 
# 2099 ""
int _au1_i ;
Pname _au1_nn ;

# 2111 ""
TOK _au1_lvl ;
Pname _au1_n ;

# 2122 ""
TOK _au1_c ;

# 2124 ""
char *_au1_str ;

# 2127 ""
int _au1_sm ;
int _au1_sz ;
int _au1_dvirt ;

# 2133 ""
Pbcl _au1_b ;

# 2097 ""
if (((_au0_this -> _classdef_c_body == 0 )|| (_au0_this -> _classdef_c_body == 3 ))|| ((_au0_this -> _type_defined & 01 )== 0 ))return ;
_au0_this -> _classdef_c_body = 3 ;
;
for(_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_nn ;_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
# 2100 ""

# 2101 ""
if ((((_au1_nn -> _node_base == 85 )&& (_au1_nn -> _name_n_union == 0 ))&& (_au1_nn -> _expr__O4.__C4_tp -> _node_base == 6 ))&& ((((struct classdef *)_au1_nn -> _expr__O4.__C4_tp ))->
# 2101 ""
_classdef_c_body == 1 ))
# 2105 ""
_classdef_dcl_print ( ((struct classdef *)_au1_nn -> _expr__O4.__C4_tp ), _au1_nn ) ;
else if ((_au1_nn -> _node_base == 123 )&& ((((struct basetype *)_au1_nn -> _expr__O4.__C4_tp ))-> _node_base != 119 ))
# 2107 ""
_name_dcl_print ( _au1_nn , (unsigned char )0 )
# 2107 ""
;
else if (_au1_nn -> _expr__O4.__C4_tp && (_au1_nn -> _expr__O4.__C4_tp -> _node_base == 13 ))
# 2109 ""
_enumdef_dcl_print ( ((struct enumdef *)_au1_nn -> _expr__O4.__C4_tp ), _au1_nn ) ;
}
_au1_lvl = (_au0_this -> _classdef_lex_level ? 183 : 0);

# 2111 ""
_au1_n = _table_look ( ktbl , _au0_this -> _classdef_string , _au1_lvl ) ;

# 2113 ""
if (_au1_n == 0 )_au1_n = _table_look ( ktbl , _au0_this -> _classdef_string , (unsigned char )159 ) ;
if (_au1_n ){ 
# 2115 ""
if ((_au1_n -> _name_where . _loc_line != last_line . _loc_line )|| (_au1_n -> _name_where . _loc_file != last_line . _loc_file ))
# 2117 ""
if (last_ll =
# 2117 ""
_au1_n -> _name_where . _loc_line )
# 2118 ""
_loc_putline ( & _au1_n -> _name_where ) ;
else 
# 2120 ""
_loc_putline ( & last_line ) ;
}
_au1_c = ((_au0_this -> _classdef_csu == 6 )? (((unsigned int )32 )): (((unsigned int )_au0_this -> _classdef_csu )));
puttok ( _au1_c ) ;
_au1_str = 0 ;
if (_au0_this -> _classdef_lex_level )_au1_str = make_local_name ( _au0_this , (int )0 ) ;
( fputs ( (char *)(_au1_str ? _au1_str : _au0_this -> _classdef_string ), out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int
# 2126 ""
)((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
_au1_sm = 0 ;

# 2127 ""
_au1_sz = _type_tsizeof ( (struct type *)_au0_this ) ;

# 2127 ""
_au1_dvirt = 0 ;

# 2130 ""
fprintf ( out_file , (char *)"{\t/* sizeof %s == %d */\n", _au1_str ? _au1_str : _au0_this -> _classdef_string , _au0_this -> _classdef_obj_size ) ;
_delete ( (char *)_au1_str ) ;
_classdef_print_members ( _au0_this ) ;
for(_au1_b = _au0_this -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 2134 ""
if (_au1_b -> _node_base != 77 )continue ;
{ Pclass _au2_bcl ;

# 2135 ""
_au2_bcl = _au1_b -> _basecl_bclass ;
_au1_dvirt += _au2_bcl -> _classdef_virt_count ;
if (_au1_b -> _basecl_allocated == 0 )continue ;
puttok ( (unsigned char )32 ) ;
( fputs ( (char *)_au2_bcl -> _classdef_string , out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++
# 2139 ""
))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
( (((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'O' ))))): _flsbuf ( ((unsigned
# 2140 ""
int )'O' ), out_file ) ), fputs ( (char *)_au2_bcl -> _classdef_string , out_file ) ) ;
puttok ( (unsigned char )72 ) ;
}
}

# 2143 ""
fputs ( (char *)"};\n", out_file ) ;
for(_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_nn ;_au1_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
# 2144 ""

# 2145 ""
if ((_au1_nn -> _node_base == 85 )&& (_au1_nn -> _name_n_union == 0 )){ 
# 2146 ""
Ptype _au3_t ;

# 2146 ""
_au3_t = _au1_nn -> _expr__O4.__C4_tp ;
switch (_au3_t -> _node_base ){ 
# 2148 ""
case 108 : 
# 2149 ""
case 76 : 
# 2150 ""
break ;
default : 
# 2152 ""
if (_au1_nn -> _name_n_stclass == 31 ){ 
# 2153 ""
TOK _au5_b ;

# 2153 ""
_au5_b = _au1_nn -> _name_n_sto ;
_au1_nn -> _name_n_sto = (_au1_nn -> _name_n_evaluated ? (((unsigned int )31 )): (((unsigned int )_au5_b )));
_name_dcl_print ( _au1_nn , (unsigned char )0 ) ;
_au1_nn -> _name_n_sto = _au5_b ;
}
}
}
}
if (vtbl_opt != -1)_classdef_print_all_vtbls ( _au0_this , _au0_this ) ;
}
;
extern char *make_local_name (_au0_cl , _au0_ln )Pclass _au0_cl ;

# 2164 ""
int _au0_ln ;
{ 
# 2166 ""
char *_au1_buf ;

# 2168 ""
char *_au1_fsig ;

# 2170 ""
char *_au1_fs ;
int _au1_class_len ;
int _au1_sz ;

# 2167 ""
if (_au0_cl -> _classdef_in_fct == 0 ){ 
# 2200 ""
struct ea _au0__V22 ;

# 2167 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"localC %s missingFN", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)_au0_cl ->
# 2167 ""
_classdef_string )), ((((struct ea *)(& _au0__V22 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_fsig = (((struct fct *)_au0_cl -> _classdef_in_fct -> _expr__O4.__C4_tp ))-> _fct_f_signature ;
if (_au1_fsig == 0 )_au1_fsig = local_sign ( _au0_cl -> _classdef_in_fct -> _expr__O4.__C4_tp ) ;
_au1_fs = _au0_cl -> _classdef_in_fct -> _expr__O5.__C5_string ;

# 2170 ""
_au1_class_len = ((((_au0_cl -> _classdef_strlen + strlen ( (char *)_au1_fsig ) )+ strlen ( (char *)_au1_fs ) )+ strlen ( (char *)_au0_cl ->
# 2170 ""
_classdef_lcl ) )+ 4 );

# 2170 ""
_au1_sz = (((_au1_class_len + 20 )/ 32 )+ 1 );

# 2173 ""
if ((((struct fct *)_au0_cl -> _classdef_in_fct -> _expr__O4.__C4_tp ))-> _fct_memof == 0 ){ 
# 2174 ""
_au1_sz *= 32 ;
_au1_buf = (((char *)_new ( (long )((sizeof (char ))* _au1_sz )) ));
if (_au0_ln )
# 2177 ""
sprintf ( _au1_buf , (char *)"__%d%s__%s__%s%s", _au1_class_len , _au0_cl -> _classdef_string , _au1_fs , _au1_fsig , _au0_cl -> _classdef_lcl ) ;
else 
# 2179 ""
sprintf ( _au1_buf , (char *)"%s__%s__%s%s", _au0_cl -> _classdef_string , _au1_fs , _au1_fsig , _au0_cl -> _classdef_lcl ) ;
}
else 
# 2182 ""
{ 
# 2183 ""
char *_au2_cs ;
int _au2_len ;

# 2183 ""
_au2_cs = (((struct classdef *)(((struct fct *)_au0_cl -> _classdef_in_fct -> _expr__O4.__C4_tp ))-> _fct_memof ))-> _classdef_string ;
_au2_len = (((struct classdef *)(((struct fct *)_au0_cl -> _classdef_in_fct -> _expr__O4.__C4_tp ))-> _fct_memof ))-> _classdef_strlen ;
if (_au2_len < 10 )
# 2186 ""
++ _au1_class_len ;
else 
# 2188 ""
if (_au2_len > 99 )
# 2189 ""
_au1_class_len += 3 ;
else _au1_class_len += 2 ;
_au1_class_len += _au2_len ;
_au1_sz = (((_au1_class_len + 20 )/ 32 )+ 1 );
_au1_sz *= 32 ;
_au1_buf = (((char *)_new ( (long )((sizeof (char ))* _au1_sz )) ));
if (_au0_ln )
# 2196 ""
sprintf ( _au1_buf , (char *)"__%d%s__%s__%d%s%s%s", _au1_class_len , _au0_cl -> _classdef_string , _au1_fs , _au2_len , _au2_cs , _au1_fsig , _au0_cl -> _classdef_lcl )
# 2196 ""
;
else sprintf ( _au1_buf , (char *)"%s__%s__%d%s%s%s", _au0_cl -> _classdef_string , _au1_fs , _au2_len , _au2_cs , _au1_fsig , _au0_cl -> _classdef_lcl ) ;
# 2197 ""
}

# 2199 ""
return _au1_buf ;
}
;

/* the end */
