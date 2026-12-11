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
extern int BI_IN_WORD ;
extern int BI_IN_BYTE ;
extern int SZ_CHAR ;
extern int AL_CHAR ;
extern int SZ_SHORT ;
extern int AL_SHORT ;
extern int SZ_INT ;
extern int AL_INT ;
extern int SZ_LONG ;
extern int AL_LONG ;
extern int SZ_FLOAT ;
extern int AL_FLOAT ;
extern int SZ_DOUBLE ;
extern int AL_DOUBLE ;
extern int SZ_LDOUBLE ;
extern int AL_LDOUBLE ;
extern int SZ_STRUCT ;
extern int AL_STRUCT ;
extern int SZ_WORD ;
extern int SZ_WPTR ;
extern int AL_WPTR ;
extern int SZ_BPTR ;
extern int AL_BPTR ;
extern char *LARGEST_INT ;
extern int F_SENSITIVE ;
extern int F_OPTIMIZED ;

# 830 ""
char *chunk ();
Pbase short_type ;
Pbase int_type ;
Pbase char_type ;
Pbase long_type ;
Pbase uchar_type ;
Pbase ushort_type ;
Pbase uint_type ;
Pbase ulong_type ;
Pbase zero_type ;
Pbase float_type ;
Pbase double_type ;
Pbase ldouble_type ;
Pbase void_type ;
Pbase any_type ;
Ptype Pint_type ;
Ptype Pchar_type ;
Ptype Pvoid_type ;
Ptype Pfctvec_type ;
Ptable gtbl ;
Ptable any_tbl ;
Pname Cdcl ;
Pstmt Cstmt ;
bit new_type ;
extern int suppress_error ;
char echeck (_au0_t1 , _au0_t2 )Ptype _au0_t1 ;

# 855 ""
Ptype _au0_t2 ;
{ 
# 857 ""
if (_au0_t1 == _au0_t2 )return ;
if (((_au0_t1 -> _node_base == 121 )&& (_au0_t2 -> _node_base == 121 ))&& ((((struct basetype *)_au0_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp == (((struct basetype *)_au0_t2 ))-> _basetype_b_name ->
# 858 ""
_expr__O4.__C4_tp ))
# 860 ""
return ;
{ 
# 862 ""
struct ea _au0__V12 ;

# 862 ""
struct ea _au0__V13 ;

# 861 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( strict_opt ? 0: 119, (char *)"%t assigned to %t", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char
# 861 ""
*)_au0_t2 )), ((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char
# 861 ""
*)_au0_t1 )), ((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
;

# 863 ""
extern Ptype np_promote (_au0_oper , _au0_r1 , _au0_r2 , _au0_t1 , _au0_t2 , _au0_p )TOK _au0_oper ;

# 863 ""
TOK _au0_r1 ;

# 863 ""
TOK _au0_r2 ;

# 863 ""
Ptype _au0_t1 ;

# 863 ""
Ptype _au0_t2 ;

# 863 ""
TOK _au0_p ;
{ 
# 865 ""
if (_au0_r2 == 'A' )return _au0_t1 ;
switch (_au0_r1 ){ 
# 867 ""
case 'A' : return _au0_t2 ;
case 'Z' : 
# 869 ""
switch (_au0_r2 ){ 
# 870 ""
case 'Z' : return (struct type *)int_type ;
case 'I' : 
# 872 ""
case 'F' : return (struct type *)(_au0_p ? _basetype_arit_conv ( ((struct basetype *)_au0_t2 ), (struct basetype *)0 ) : (((struct
# 872 ""
basetype *)0 )));
case 'P' : return _au0_t2 ;
default : { 
# 944 ""
struct ea _au0__V14 ;

# 874 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"zero(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_i = ((long )_au0_r2 )),
# 874 ""
((((struct ea *)(& _au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
case 'I' : 
# 877 ""
switch (_au0_r2 ){ 
# 878 ""
case 'Z' : _au0_t2 = 0 ;
case 'I' : 
# 880 ""
case 'F' : return (struct type *)(_au0_p ? _basetype_arit_conv ( ((struct basetype *)_au0_t1 ), ((struct basetype *)_au0_t2 )) : (((struct
# 880 ""
basetype *)0 )));
case 'P' : switch (_au0_oper ){ 
# 882 ""
case 54 : 
# 883 ""
case 126 : break ;
default : { 
# 944 ""
struct ea _au0__V15 ;

# 884 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"int%kP", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 884 ""
_au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 884 ""
return (struct type *)any_type ;
} }
return _au0_t2 ;
case 108 : { 
# 944 ""
struct ea _au0__V16 ;

# 887 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"int%kF", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 887 ""
_au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 887 ""
return (struct type *)any_type ;
default : { 
# 944 ""
struct ea _au0__V17 ;

# 888 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"int(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_i = ((long )_au0_r2 )),
# 888 ""
((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 888 ""
return (struct type *)any_type ;
} } }
case 'F' : 
# 891 ""
switch (_au0_r2 ){ 
# 892 ""
case 'Z' : _au0_t2 = 0 ;
case 'I' : 
# 894 ""
case 'F' : return (struct type *)(_au0_p ? _basetype_arit_conv ( ((struct basetype *)_au0_t1 ), ((struct basetype *)_au0_t2 )) : (((struct
# 894 ""
basetype *)0 )));
case 'P' : { 
# 944 ""
struct ea _au0__V18 ;

# 895 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"float%kP", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 895 ""
_au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 895 ""
return (struct type *)any_type ;
case 108 : { 
# 944 ""
struct ea _au0__V19 ;

# 896 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"float%kF", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 896 ""
_au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 896 ""
return (struct type *)any_type ;
default : { 
# 944 ""
struct ea _au0__V20 ;

# 897 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"float(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_i = ((long )_au0_r2 )),
# 897 ""
((((struct ea *)(& _au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 897 ""
return (struct type *)any_type ;
} } } }
case 'P' : 
# 900 ""
switch (_au0_r2 ){ 
# 901 ""
case 'Z' : return _au0_t1 ;
case 'I' : 
# 903 ""
switch (_au0_oper ){ 
# 904 ""
case 54 : 
# 905 ""
case 55 : 
# 906 ""
case 126 : 
# 907 ""
case 127 : break ;
# 907 ""

# 908 ""
default : { 
# 944 ""
struct ea _au0__V21 ;

# 908 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"P%k int", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 908 ""
_au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 908 ""
return (struct type *)any_type ;
} }
return _au0_t1 ;
case 'F' : { 
# 944 ""
struct ea _au0__V22 ;

# 911 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"P%k float", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 911 ""
_au0__V22 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 911 ""
return (struct type *)any_type ;
case 'P' : 
# 913 ""
if (_type_check ( _au0_t1 , _au0_t2 , (unsigned char )70 ) ){ 
# 914 ""
switch (_au0_oper ){ 
# 915 ""
case 62 :
# 915 ""

# 916 ""
case 63 : 
# 917 ""
case 59 : 
# 918 ""
case 61 : 
# 919 ""
case 60 : 
# 920 ""
case 58 : 
# 921 ""
case 68 : 
# 922 ""
if (_type_check (
# 922 ""
_au0_t2 , _au0_t1 , (unsigned char )70 ) == 0 )goto zz ;
}
{ 
# 944 ""
struct ea _au0__V23 ;

# 944 ""
struct ea _au0__V24 ;

# 944 ""
struct ea _au0__V25 ;

# 924 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"T mismatch:%t %k%t", (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au0_t1 )), ((((struct ea *)(&
# 924 ""
_au0__V23 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 924 ""
_au0__V24 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char *)_au0_t2 )), ((((struct ea *)(&
# 924 ""
_au0__V25 ))))) ) , (struct ea *)ea0 ) ;
return (struct type *)any_type ;
} }
zz :
# 928 ""
switch (_au0_oper ){ 
# 929 ""
case 55 : 
# 930 ""
case 127 : return (struct type *)int_type ;
case 54 : 
# 932 ""
case 126 : error ( (char *)"P +P") ;

# 932 ""
return (struct type *)any_type ;
default : return _au0_t1 ;
}
case 108 : return _au0_t1 ;
default : { 
# 944 ""
struct ea _au0__V26 ;

# 936 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"P(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_i = ((long )_au0_r2 )),
# 936 ""
((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} } }
case 108 : 
# 939 ""
{ 
# 944 ""
struct ea _au0__V27 ;

# 944 ""
struct ea _au0__V28 ;

# 939 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"F%k%t", (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 939 ""
_au0__V27 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_p = ((char *)_au0_t2 )), ((((struct ea *)(&
# 939 ""
_au0__V28 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct type *)any_type ;
default : 
# 942 ""
{ 
# 944 ""
struct ea _au0__V29 ;

# 944 ""
struct ea _au0__V30 ;

# 942 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"np_promote(%d,%d)", (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_i = ((long )_au0_r1 )),
# 942 ""
((((struct ea *)(& _au0__V29 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_i = ((long )_au0_r2 )),
# 942 ""
((((struct ea *)(& _au0__V30 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} } }
}
;

# 945 ""
TOK _type_kind (_au0_this , _au0_oper , _au0_v )
# 289 ""
struct type *_au0_this ;

# 945 ""
TOK _au0_oper ;

# 945 ""
TOK _au0_v ;
{ 
# 947 ""
Ptype _au1_t ;

# 947 ""
_au1_t = _au0_this ;
if (_au0_this == 0 )errorFI_PC__ ( (int )'i' , (char *)"type::kind(): this==0") ;
xx :
# 950 ""
switch (_au1_t -> _node_base ){ 
# 951 ""
case 141 : return (unsigned char )'A' ;
case 138 : return (unsigned char )'Z' ;
case 114 : 
# 954 ""
case 5 : 
# 955 ""
case 29 : 
# 956 ""
case 21 : 
# 957 ""
case 22 : 
# 958 ""
case 121 : return (unsigned
# 958 ""
char )'I' ;
case 15 : 
# 960 ""
case 181 : 
# 961 ""
case 11 : if (_au0_v == 'I' ){ 
# 1003 ""
struct ea _au0__V31 ;

# 961 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"float operand for %k", (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 961 ""
_au0__V31 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
# 961 ""
return (unsigned char )'F' ;
case 110 : 
# 963 ""
case 125 : if (_au0_v != 'P' ){ 
# 1003 ""
struct ea _au0__V32 ;

# 963 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"P operand for %k", (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 963 ""
_au0__V32 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} switch (_au0_oper ){ 
# 965 ""
case 48 : 
# 966 ""
case 49 : 
# 967 ""
case 55 : 
# 968 ""
case 54 : 
# 969 ""
case 127 : 
# 970 ""
case
# 970 ""
126 : 
# 971 ""
if ((_au1_t -> _node_base == 125 )&& ((((struct ptr *)_au1_t ))-> _ptr_memof || ((((struct ptr *)_au1_t ))-> _pvtyp_typ -> _node_base == 108 )))
# 973 ""
{ 
# 1003 ""
struct
# 1003 ""
ea _au0__V33 ;

# 1003 ""
struct ea _au0__V34 ;

# 973 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%t operand of%k", (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 973 ""
_au0__V33 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V34 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 973 ""
_au0__V34 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 975 ""
_type_tsizeof ( (((struct ptr *)_au1_t ))-> _pvtyp_typ ) ;
break ;
default : 
# 978 ""
if ((_au1_t -> _node_base == 125 )&& ((((struct ptr *)_au1_t ))-> _ptr_memof || ((((struct ptr *)_au1_t ))-> _pvtyp_typ -> _node_base == 108 )))
# 980 ""
{
# 980 ""

# 1003 ""
struct ea _au0__V35 ;

# 1003 ""
struct ea _au0__V36 ;

# 980 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%t operand of%k", (struct ea *)( ( (((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 980 ""
_au0__V35 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 980 ""
_au0__V36 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} case 66 : 
# 982 ""
case 67 : 
# 983 ""
case 70 : 
# 984 ""
case 63 : 
# 985 ""
case 62 : 
# 986 ""
case 20 : 
# 987 ""
case
# 987 ""
39 : 
# 988 ""
case 10 : 
# 989 ""
case 16 : 
# 990 ""
case 68 : 
# 991 ""
case 46 : 
# 992 ""
break ;
}
return (unsigned char )'P' ;
case 158 : { 
# 1003 ""
struct ea _au0__V37 ;

# 995 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"R operand for %k", (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 995 ""
_au0__V37 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 995 ""
return (unsigned char )'A' ;
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 996 ""
goto xx ;
case 108 : if (_au0_v != 'P' ){ 
# 1003 ""
struct ea _au0__V38 ;

# 997 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"F operand for %k", (struct ea *)( ( (((struct ea *)(& _au0__V38 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 997 ""
_au0__V38 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} 
# 997 ""
return (unsigned char )108 ;
case 76 : { 
# 1003 ""
struct ea _au0__V39 ;

# 998 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"overloaded operand for %k", (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 998 ""
_au0__V39 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 998 ""
return (unsigned char )'A' ;
case 6 : 
# 1000 ""
case 13 : { 
# 1003 ""
struct ea _au0__V40 ;

# 1003 ""
struct ea _au0__V41 ;

# 1000 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k operand for %k", (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct
# 1000 ""
ea *)(& _au0__V40 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct
# 1000 ""
ea *)(& _au0__V41 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 1000 ""
return (unsigned char )'A' ;
default : { 
# 1003 ""
struct ea _au0__V42 ;

# 1003 ""
struct ea _au0__V43 ;

# 1001 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%t operand for %k", (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1001 ""
_au0__V42 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V43 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 1001 ""
_au0__V43 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 1001 ""
return (unsigned char )'A' ;
} } } } }
}
;

# 1004 ""
char _type_dcl (_au0_this , _au0_tbl )
# 289 ""
struct type *_au0_this ;

# 1004 ""
Ptable _au0_tbl ;
{ 
# 1006 ""
static int _static_arg_fudge ;
Ptype _au1_t ;

# 1007 ""
_au1_t = _au0_this ;
if (_au0_this == 0 )errorFI_PC__ ( (int )'i' , (char *)"T::dcl(this==0)") ;
if (_au0_tbl -> _node_base != 142 ){ 
# 1137 ""
struct ea _au0__V44 ;

# 1009 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"T::dcl(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V44 ))-> _ea__O1.__C1_i = ((long )_au0_tbl ->
# 1009 ""
_node_base )), ((((struct ea *)(& _au0__V44 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} xx :
# 1011 ""
switch (_au1_t -> _node_base ){ 
# 1012 ""
case 97 : 
# 1013 ""
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto xx ;
case 125 : 
# 1016 ""
case 158 : 
# 1017 ""
{ Pptr _au3_p ;

# 1017 ""
_au3_p = (((struct ptr *)_au1_t ));
_au1_t = _au3_p -> _pvtyp_typ ;
if (_au1_t -> _node_base == 97 ){ 
# 1020 ""
Ptype _au4_tt ;

# 1020 ""
_au4_tt = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au4_tt -> _node_base == 108 )_au3_p -> _pvtyp_typ = _au4_tt ;
return ;
}
goto xx ;
}
case 110 : 
# 1027 ""
{ Pvec _au3_v ;
Pexpr _au3_e ;

# 1027 ""
_au3_v = (((struct vec *)_au1_t ));
_au3_e = _au3_v -> _vec_dim ;
if (_au3_e ){ 
# 1030 ""
Ptype _au4_et ;
_au3_v -> _vec_dim = (_au3_e = _expr_typ ( _au3_e , _au0_tbl ) );
_au4_et = _au3_e -> _expr__O4.__C4_tp ;
if (( _type_kind ( _au4_et , ((unsigned char )0 ), (unsigned char )'I' ) ) == 'A' ){ 
# 1034 ""
error (
# 1034 ""
(char *)"UN in array dimension") ;
}
else { 
# 1037 ""
long _au5_i ;

# 1044 ""
extern Ptable lcl_tbl ;

# 1038 ""
Neval = 0 ;
_au5_i = _expr_eval ( _au3_e ) ;
if (Neval == 0 ){ 
# 1041 ""
if (largest_int < _au5_i )
# 1042 ""
error ( (char *)"array dimension too large") ;
_au3_v -> _vec_size = (((int )_au5_i ));
;
if (lcl_tbl == 0 )
# 1046 ""
if (_au3_v -> _vec_dim && (_au3_v -> _vec_dim -> _node_permanent == 0 ))_expr_del ( _au3_v -> _vec_dim ) ;
_au3_v -> _vec_dim = 0 ;
}
if (new_type ){ 
# 1050 ""
if (Neval )
# 1051 ""
;
else if (_au5_i == 0 )
# 1053 ""
_au3_v -> _vec_dim = zero ;
else if (_au5_i < 0 ){ 
# 1055 ""
error ( (char *)"negative array dimension") ;
_au5_i = 1 ;
}
}
else { 
# 1060 ""
if (Neval )
# 1061 ""
{ 
# 1137 ""
struct ea _au0__V45 ;

# 1061 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s", (struct ea *)( ( (((struct ea *)(& _au0__V45 ))-> _ea__O1.__C1_p = ((char *)Neval )), ((((struct ea *)(&
# 1061 ""
_au0__V45 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au5_i == 0 )
# 1063 ""
errorFI_PC__ ( (int )'w' , (char *)"array dimension == 0") ;
else if (_au5_i < 0 ){ 
# 1065 ""
error ( (char *)"negative array dimension") ;
_au5_i = 1 ;
}
}
}
}
_au1_t = _au3_v -> _pvtyp_typ ;
llx :
# 1073 ""
switch (_au1_t -> _node_base ){ 
# 1074 ""
case 97 : 
# 1075 ""
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto llx ;
case 108 : 
# 1078 ""
_au3_v -> _pvtyp_typ = _au1_t ;
break ;
case 110 : 
# 1081 ""
if (((((struct vec *)_au1_t ))-> _vec_dim == 0 )&& ((((struct vec *)_au1_t ))-> _vec_size == 0 ))error ( (char *)"null dimension (something like [][] seen)") ;
# 1081 ""

# 1082 ""
if (_static_arg_fudge ){ 
# 1083 ""
_au3_v -> _node_base = 125 ;
(((struct ptr *)_au3_v ))-> _ptr_rdo = 0 ;
(((struct ptr *)_au3_v ))-> _ptr_memof = 0 ;
}
}
goto xx ;
}
case 108 : 
# 1091 ""
{ Pfct _au3_f ;
extern char dargs ();

# 1091 ""
_au3_f = (((struct fct *)_au1_t ));

# 1093 ""
if (_au3_f -> _fct_argtype )dargs ( (struct name *)0 , _au3_f , _au0_tbl ) ;
{ Pname _au3_n ;

# 1094 ""
_au3_n = _au3_f -> _fct_argtype ;

# 1094 ""
for(;_au3_n ;_au3_n = _au3_n -> _name_n_list ) { 
# 1095 ""
_static_arg_fudge ++ ;
_type_dcl ( _au3_n -> _expr__O4.__C4_tp , _au0_tbl ) ;
_static_arg_fudge -- ;
}
{ Pname _au3_cn ;

# 1099 ""
_au3_cn = _type_is_cl_obj ( _au3_f -> _fct_returns ) ;
if (_au3_cn && ( (((struct classdef *)_au3_cn -> _expr__O4.__C4_tp ))-> _classdef_c_itor ) )
# 1101 ""
make_res ( _au3_f ) ;
else if (_au3_f -> _fct_f_this == 0 )
# 1103 ""
_au3_f -> _fct_f_args = _au3_f -> _fct_argtype ;
_au1_t = _au3_f -> _fct_returns ;
goto xx ;
}
}
}

# 1107 ""
case 114 : 
# 1108 ""
{ Pbase _au3_f ;
Pexpr _au3_e ;
long _au3_i ;
Ptype _au3_et ;

# 1108 ""
_au3_f = (((struct basetype *)_au1_t ));
_au3_e = (((struct expr *)_au3_f -> _basetype_b_name ));

# 1112 ""
_au3_e = _expr_typ ( _au3_e , _au0_tbl ) ;
_au3_f -> _basetype_b_name = (((struct name *)_au3_e ));
_au3_et = _au3_e -> _expr__O4.__C4_tp ;
if (( _type_kind ( _au3_et , ((unsigned char )0 ), (unsigned char )'I' ) ) == 'A' ){ 
# 1116 ""
error (
# 1116 ""
(char *)"UN in field size") ;
_au3_i = 1 ;
}
else { 
# 1120 ""
Neval = 0 ;
_au3_i = _expr_eval ( _au3_e ) ;
if (Neval )
# 1123 ""
{ 
# 1137 ""
struct ea _au0__V46 ;

# 1123 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s", (struct ea *)( ( (((struct ea *)(& _au0__V46 ))-> _ea__O1.__C1_p = ((char *)Neval )), ((((struct ea *)(&
# 1123 ""
_au0__V46 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au3_i < 0 ){ 
# 1125 ""
error ( (char *)"negative field size") ;
_au3_i = 1 ;
}
else if ((_type_tsizeof ( _au3_f -> _basetype__O3.__C3_b_fieldtype ) * BI_IN_BYTE )< _au3_i )
# 1129 ""
{ 
# 1137 ""
struct ea _au0__V47 ;

# 1129 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"field size > sizeof(%t)", (struct ea *)( ( (((struct ea *)(& _au0__V47 ))-> _ea__O1.__C1_p = ((char *)_au3_f -> _basetype__O3.__C3_b_fieldtype )), ((((struct
# 1129 ""
ea *)(& _au0__V47 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_e && (_au3_e -> _node_permanent == 0 ))_expr_del ( _au3_e ) ;
}
_au3_f -> _basetype_b_bits = (((int )_au3_i ));
_au3_f -> _basetype_b_name = 0 ;
break ;
}
}
}
;

# 1138 ""
bit vrp_equiv ;
bit const_problem ;
int vhack = 0 ;
int Vcheckerror = 0 ;
bit _type_check (_au0_this , _au0_t , _au0_oper )
# 289 ""
struct type *_au0_this ;

# 1142 ""
Ptype _au0_t ;

# 1142 ""
TOK _au0_oper ;
{ 
# 1144 ""
Ptype _au1_t1 ;
Ptype _au1_t2 ;
Ptype _au1_tt1 ;
Ptype _au1_tt2 ;
int _au1_cnst1 ;
int _au1_cnst2 ;
TOK _au1_b1 ;

# 1150 ""
TOK _au1_b2 ;
bit _au1_first ;
TOK _au1_r ;
int _au1_vv ;
int _au1_ptr_count ;
int _au1_fct_seen ;
int _au1_over ;
Pptr _au1_p1 ;
Pptr _au1_p2 ;
int _au1_p_count ;

# 1144 ""
_au1_t1 = _au0_this ;
_au1_t2 = _au0_t ;
_au1_tt1 = _au0_this ;
_au1_tt2 = _au0_t ;
_au1_cnst1 = 0 ;
_au1_cnst2 = 0 ;

# 1151 ""
_au1_first = 1 ;

# 1154 ""
_au1_ptr_count = 0 ;
_au1_fct_seen = 0 ;

# 1157 ""
_au1_p1 = 0 ;
_au1_p2 = 0 ;
_au1_p_count = 0 ;
if ((_au1_t1 == 0 )|| (_au1_t2 == 0 )){ 
# 1660 ""
struct ea _au0__V48 ;

# 1660 ""
struct ea _au0__V49 ;

# 1660 ""
struct ea _au0__V50 ;

# 1160 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"check(%p,%p,%d)", (struct ea *)( ( (((struct ea *)(& _au0__V48 ))-> _ea__O1.__C1_p = ((char *)_au1_t1 )),
# 1160 ""
((((struct ea *)(& _au0__V48 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V49 ))-> _ea__O1.__C1_p = ((char *)_au1_t2 )),
# 1160 ""
((((struct ea *)(& _au0__V49 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V50 ))-> _ea__O1.__C1_i = ((long )_au0_oper )),
# 1160 ""
((((struct ea *)(& _au0__V50 ))))) ) , (struct ea *)ea0 ) ;
} if (_au0_oper == 77 ){ 
# 1162 ""
_au1_vv = 1 ;
Vcheckerror = 0 ;
_au0_oper = 0 ;
}
else 
# 1167 ""
_au1_vv = 0 ;
if (_au0_oper == 76 ){ 
# 1169 ""
_au1_over = 1 ;
_au0_oper = 0 ;
}
else 
# 1173 ""
_au1_over = 0 ;
const_problem = 0 ;
while (_au1_t1 && _au1_t2 ){ 
# 1176 ""
top :
# 1177 ""
if (_au1_t1 == _au1_t2 ){ 
# 1178 ""
if (_au1_cnst1 == _au1_cnst2 )return (unsigned char )0 ;
if (_au0_oper ){ 
# 1180 ""
if (_au1_tt1 = (struct type *)_type_is_ptr ( _au1_tt1 ) ){ 
# 1181 ""
if (_au1_cnst2 < _au1_cnst1 )return (unsigned char )0 ;
# 1181 ""

# 1182 ""
if ((_au1_cnst2 == 1 )&& _type_tconst ( _au1_tt2 ) ){ 
# 1183 ""
_au1_tt2 = (struct type *)_type_is_ptr ( _au1_tt2 ) ;
if (_type_tconst ( _au1_tt2 ) )return (unsigned char )1 ;
return (unsigned char )0 ;
}
}
else { 
# 1189 ""
if ((_au0_oper == 136 )|| (_au1_cnst1 < _au1_cnst2 ))return (unsigned char )0 ;
}
}
else { 
# 1193 ""
if (_au1_p_count && ((_au1_p1 -> _ptr_rdo + _au1_cnst1 )== (_au1_p2 -> _ptr_rdo + _au1_cnst2 )))
# 1194 ""
return (unsigned char )0 ;
}
const_problem = 1 ;
return (unsigned char )1 ;
}
if ((_au1_t1 -> _node_base == 141 )|| (_au1_t2 -> _node_base == 141 ))return (unsigned char )0 ;
_au1_b1 = _au1_t1 -> _node_base ;
switch (_au1_b1 ){ 
# 1202 ""
case 97 : 
# 1203 ""
if ((((struct basetype *)_au1_t1 ))-> _basetype_b_const )_au1_cnst1 ++ ;
_au1_t1 = (((struct basetype *)_au1_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto top ;
}
_au1_b2 = _au1_t2 -> _node_base ;
switch (_au1_b2 ){ 
# 1209 ""
case 97 : 
# 1210 ""
if ((((struct basetype *)_au1_t2 ))-> _basetype_b_const )_au1_cnst2 ++ ;
_au1_t2 = (((struct basetype *)_au1_t2 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto top ;
}
if (_au1_b1 != _au1_b2 ){ 
# 1215 ""
switch (_au1_b1 ){ 
# 1216 ""
case 125 : 
# 1217 ""
switch (_au1_b2 ){ 
# 1218 ""
case 110 : 
# 1219 ""
if (_au1_ptr_count )return (unsigned
# 1219 ""
char )1 ;
_au1_t1 = (((struct ptr *)_au1_t1 ))-> _pvtyp_typ ;
_au1_t2 = (((struct vec *)_au1_t2 ))-> _pvtyp_typ ;
if ((_au0_oper == 0 )&& (_au1_over == 0 ))return (unsigned char )1 ;
_au1_ptr_count ++ ;
_au1_first = 0 ;
goto top ;
case 108 : 
# 1227 ""
_au1_t1 = (((struct ptr *)_au1_t1 ))-> _pvtyp_typ ;
if (_au1_t1 -> _node_base != 38 )
# 1229 ""
if ((_au1_first == 0 )|| (_au1_t1 -> _node_base != _au1_b2 ))return (unsigned char )1 ;
_au1_first = 0 ;
goto top ;
}
_au1_first = 0 ;
break ;
case 108 : 
# 1236 ""
switch (_au1_b2 ){ 
# 1237 ""
case 125 : 
# 1238 ""
_au1_t2 = (((struct ptr *)_au1_t2 ))-> _pvtyp_typ ;
if ((_au1_t1 -> _node_base != 38 )&& ((_au1_first == 0 )|| (_au1_t2 -> _node_base != _au1_b1 )))
# 1240 ""
return (unsigned char )1 ;
_au1_first = 0 ;
goto top ;
}
_au1_first = 0 ;
break ;
case 110 : 
# 1247 ""
switch (_au1_b2 ){ 
# 1248 ""
case 125 : 
# 1249 ""
if (_au1_ptr_count )return (unsigned char )1 ;
_au1_t1 = (((struct vec *)_au1_t1 ))-> _pvtyp_typ ;
_au1_t2 = (((struct ptr *)_au1_t2 ))-> _pvtyp_typ ;
switch (_au0_oper ){ 
# 1253 ""
case 136 : 
# 1254 ""
case 70 : 
# 1255 ""
case 78 : 
# 1256 ""
break ;
case 0 : 
# 1258 ""
if (_au1_over )break ;
default : 
# 1260 ""
return (unsigned char )1 ;
}
_au1_ptr_count ++ ;
_au1_first = 0 ;
goto top ;
}
_au1_first = 0 ;
break ;
}
goto base_check ;
}
switch (_au1_b1 ){ 
# 1272 ""
case 110 : 
# 1273 ""
if ((_au1_first == 0 )&& ((((struct vec *)_au1_t1 ))-> _vec_size != (((struct vec *)_au1_t2 ))-> _vec_size ))return (unsigned
# 1273 ""
char )1 ;
_au1_first = 0 ;
_au1_t1 = (((struct vec *)_au1_t1 ))-> _pvtyp_typ ;
_au1_t2 = (((struct vec *)_au1_t2 ))-> _pvtyp_typ ;
_au1_ptr_count ++ ;
break ;
case 125 : 
# 1280 ""
case 158 : 
# 1281 ""
_au1_first = 0 ;
_au1_p1 = (((struct ptr *)_au1_t1 ));
_au1_p2 = (((struct ptr *)_au1_t2 ));
_au1_p_count ++ ;
if (_au1_p1 -> _ptr_memof != _au1_p2 -> _ptr_memof ){ 
# 1286 ""
_au1_t1 = _au1_p1 -> _pvtyp_typ ;
_au1_t2 = _au1_p2 -> _pvtyp_typ ;
while (_au1_t1 -> _node_base == 97 )_au1_t1 = (((struct basetype *)_au1_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
while (_au1_t2 -> _node_base == 97 )_au1_t2 = (((struct basetype *)_au1_t2 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au1_t1 != _au1_t2 ){ 
# 1291 ""
if (((_au1_p1 -> _ptr_memof == 0 )|| (_au1_p2 -> _ptr_memof == 0 ))|| (_classdef_baseofFPCclassdef___ ( _au1_p1 -> _ptr_memof , _au1_p2 ->
# 1291 ""
_ptr_memof ) == 0 ))
# 1294 ""
return (unsigned char )1 ;
Nstd ++ ;
}
}
_au1_t1 = _au1_p1 -> _pvtyp_typ ;
_au1_t2 = _au1_p2 -> _pvtyp_typ ;
_au1_ptr_count ++ ;
if (_au0_oper == 0 ){ 
# 1302 ""
if (((_au1_p1 -> _ptr_rdo + _au1_cnst1 )!= (_au1_p2 -> _ptr_rdo + _au1_cnst2 ))&& ((_au1_cnst1 + (((struct basetype *)_au1_t1 ))-> _basetype_b_const )!=
# 1302 ""
(_au1_cnst2 + (((struct basetype *)_au1_t2 ))-> _basetype_b_const )))
# 1303 ""
{ 
# 1304 ""
if (_type_check ( _au1_t1 , _au1_t2 , (unsigned char )0 ) == 0 )const_problem = 1 ;
# 1304 ""

# 1305 ""
return (unsigned char )1 ;
}
if ((_au1_b1 == 158 )&& (_type_tconst ( _au1_t1 ) != _type_tconst ( _au1_t2 ) ))
# 1308 ""
const_problem = 1 ;
}
break ;
case 108 : 
# 1312 ""
_au1_first = 0 ;
{ Pfct _au4_f1 ;
Pfct _au4_f2 ;
Pname _au4_a1 ;
Pname _au4_a2 ;
TOK _au4_k1 ;
TOK _au4_k2 ;
int _au4_n1 ;
int _au4_n2 ;

# 1313 ""
_au4_f1 = (((struct fct *)_au1_t1 ));
_au4_f2 = (((struct fct *)_au1_t2 ));
_au4_a1 = _au4_f1 -> _fct_argtype ;
_au4_a2 = _au4_f2 -> _fct_argtype ;
_au4_k1 = _au4_f1 -> _fct_nargs_known ;
_au4_k2 = _au4_f2 -> _fct_nargs_known ;
_au4_n1 = _au4_f1 -> _fct_nargs ;
_au4_n2 = _au4_f2 -> _fct_nargs ;
if (_au4_f1 -> _fct_memof != _au4_f2 -> _fct_memof ){ 
# 1322 ""
if ((_au4_f1 -> _fct_memof == 0 )&& (_au4_f2 -> _fct_f_this == 0 ))
# 1323 ""
goto sss ;
if (_au1_vv == 0 )
# 1325 ""
if (((_au4_f1 -> _fct_memof == 0 )|| (_au4_f2 -> _fct_memof == 0 ))|| (_classdef_baseofFPCclassdef___ ( _au4_f1 -> _fct_memof , _au4_f2 -> _fct_memof )
# 1325 ""
== 0 ))
# 1327 ""
return (unsigned char )1 ;
Nstd ++ ;
sss :;
}
if (_au4_k1 != _au4_k2 )return (unsigned char )1 ;
if (((_au4_n1 != _au4_n2 )&& _au4_k1 )&& _au4_k2 ){ 
# 1333 ""
goto aaa ;
}
else if (_au4_a1 && _au4_a2 ){ 
# 1336 ""
int _au5_i ;

# 1336 ""
_au5_i = 0 ;
while (_au4_a1 && _au4_a2 ){ 
# 1338 ""
_au5_i ++ ;
if (_type_check ( _au4_a1 -> _expr__O4.__C4_tp , _au4_a2 -> _expr__O4.__C4_tp , (unsigned char )(_au1_over ? 76 : 0)) )return (unsigned char
# 1339 ""
)1 ;
_au4_a1 = _au4_a1 -> _name_n_list ;
_au4_a2 = _au4_a2 -> _name_n_list ;
}
if (_au4_a1 || _au4_a2 )goto aaa ;
}
else if (_au4_a1 || _au4_a2 ){ 
# 1346 ""
aaa :
# 1347 ""
if (_au4_k1 == 155 ){ 
# 1348 ""
switch (_au0_oper ){ 
# 1349 ""
case 0 : 
# 1350 ""
if (_au4_a2 && (_au4_k2 ==
# 1350 ""
0 ))break ;
return (unsigned char )1 ;
case 70 : 
# 1353 ""
if (_au4_a2 && (_au4_k2 == 0 ))break ;
return (unsigned char )1 ;
case 136 : 
# 1356 ""
if (_au4_a1 )return (unsigned char )1 ;
break ;
case 78 : 
# 1359 ""
return (unsigned char )1 ;
}
}
else if (_au4_k2 == 155 ){ 
# 1363 ""
return (unsigned char )1 ;
}
else if (_au4_k1 || _au4_k2 ){ 
# 1366 ""
return (unsigned char )1 ;
}
}
_au1_t1 = _au4_f1 -> _fct_returns ;
_au1_t2 = _au4_f2 -> _fct_returns ;
_au1_fct_seen = 1 ;
switch (_au0_oper ){ 
# 1373 ""
case 0 : 
# 1374 ""
if (_au4_f1 -> _fct_f_const != _au4_f2 -> _fct_f_const ){ 
# 1375 ""
if (_type_check ( _au1_t1 , _au1_t2 , (unsigned
# 1375 ""
char )0 ) == 0 )const_problem = 1 ;
return (unsigned char )1 ;
}
break ;
default : 
# 1380 ""
if (_au4_f1 -> _fct_f_const && (_au4_f2 -> _fct_f_const == 0 ))return (unsigned char )1 ;
}
if (_au1_vv && _type_check ( _au1_t1 , _au1_t2 , (unsigned char )0 ) ){ Vcheckerror = 1 ;

# 1382 ""
return (unsigned char )1 ;
}
}

# 1384 ""
break ;
case 114 : 
# 1386 ""
goto field_check ;
case 5 : 
# 1388 ""
case 29 : 
# 1389 ""
case 21 : 
# 1390 ""
case 22 : 
# 1391 ""
goto int_check ;
case 15 : 
# 1393 ""
case 11 : 
# 1394 ""
case 181 : 
# 1395 ""
goto float_check ;
case 121 : 
# 1397 ""
goto enum_check ;
case 119 : 
# 1399 ""
goto cla_check ;
case 138 : 
# 1401 ""
case 38 : 
# 1402 ""
return (unsigned char )0 ;
default : 
# 1404 ""
{ 
# 1660 ""
struct ea _au0__V51 ;

# 1660 ""
struct ea _au0__V52 ;

# 1660 ""
struct ea _au0__V53 ;

# 1404 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"T::check(o=%d %d %d)", (struct ea *)( ( (((struct ea *)(& _au0__V51 ))-> _ea__O1.__C1_i = ((long )_au0_oper )),
# 1404 ""
((((struct ea *)(& _au0__V51 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V52 ))-> _ea__O1.__C1_i = ((long )_au1_b1 )),
# 1404 ""
((((struct ea *)(& _au0__V52 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V53 ))-> _ea__O1.__C1_i = ((long )_au1_b2 )),
# 1404 ""
((((struct ea *)(& _au0__V53 ))))) ) , (struct ea *)ea0 ) ;
} }
}
if (_au1_t1 || _au1_t2 ){ 
# 1408 ""
const_problem = 0 ;
return (unsigned char )1 ;
}
return (unsigned char )0 ;
field_check :
# 1413 ""
switch (_au0_oper ){ 
# 1414 ""
case 0 : 
# 1415 ""
case 136 : 
# 1416 ""
errorFI_PC__ ( (int )'i' , (char *)"check field?") ;
}
return (unsigned char )0 ;
enum_check :
# 1420 ""
if ((((struct basetype *)_au1_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp != (((struct basetype *)_au1_t2 ))-> _basetype_b_name -> _expr__O4.__C4_tp )goto base_check ;
goto const_check ;
float_check :
# 1423 ""
if (((_au1_first == 0 )&& (_au1_b1 != _au1_b2 ))&& (_au1_b2 != 138 ))return (unsigned char )1 ;
int_check :
# 1425 ""
if ((((struct basetype *)_au1_t1 ))-> _basetype_b_unsigned != (((struct basetype *)_au1_t2 ))-> _basetype_b_unsigned ){ 
# 1426 ""
if (_au1_first == 0 )return (unsigned char )1 ;
if (_au0_oper )
# 1428 ""
Nstd ++ ;
else 
# 1430 ""
return (unsigned char )1 ;
}
const_check :
# 1433 ""
if (_au0_oper == 0 ){ 
# 1434 ""
if ((_type_tconst ( _au1_t1 ) + _au1_cnst1 )!= (_type_tconst ( _au1_t2 ) + _au1_cnst2 )){ 
# 1435 ""
const_problem = 1 ;
# 1435 ""

# 1436 ""
return (unsigned char )1 ;
}
}
else if (_au1_first == 0 ){ 
# 1440 ""
if (((_type_tconst ( _au1_t1 ) + _au1_cnst1 )== 0 )&& (_type_tconst ( _au1_t2 ) + _au1_cnst2 )){
# 1440 ""

# 1441 ""
if (_type_is_ptr ( _au1_tt1 ) ){ 
# 1442 ""
if (fct_const || vec_const )_au1_cnst2 -- ;
if ((_au1_cnst2 - _type_tconst ( _au1_tt2 ) )< (_au1_cnst1 - _type_tconst ( _au1_tt1 ) ))return (unsigned char )0 ;
if ((_au1_cnst2 == 1 )&& _type_tconst ( _au1_tt2 ) )return (unsigned char )0 ;
if ((_type_tconst ( _au1_t2 ) + _au1_cnst2 )== (_type_tconst ( _au1_t1 ) + _au1_cnst1 ))return (unsigned char )0 ;
}
else { 
# 1448 ""
if (_au1_cnst1 < _au1_cnst2 )return (unsigned char )0 ;
}
const_problem = 1 ;
return (unsigned char )1 ;
}
else { }
}
else 
# 1456 ""
{ }

# 1458 ""
return (unsigned char )0 ;
cla_check :
# 1460 ""
{ Pname _au2_n1 ;
Pname _au2_n2 ;

# 1460 ""
_au2_n1 = (((struct basetype *)_au1_t1 ))-> _basetype_b_name ;
_au2_n2 = (((struct basetype *)_au1_t2 ))-> _basetype_b_name ;
if (_au2_n1 == _au2_n2 )goto const_check ;
if ((1 < _au1_ptr_count )|| _au1_fct_seen )return (unsigned char )1 ;
switch (_au0_oper ){ 
# 1465 ""
case 136 : 
# 1466 ""
case 70 : 
# 1467 ""
case 28 : 
# 1468 ""
case 78 : 
# 1469 ""
{ extern TOK ppbase ;
ppbase = 25 ;
if (_classdef_is_base ( ((struct classdef *)_au2_n2 -> _expr__O4.__C4_tp ), _au2_n1 -> _expr__O5.__C5_string ) ){ 
# 1472 ""
if (ppbase != 25 ){ 
# 1473 ""
const_problem = 0 ;
return (unsigned char )1 ;
}
Nstd ++ ;
goto const_check ;
}
}
case 0 : 
# 1481 ""
case 76 : 
# 1482 ""
const_problem = 0 ;
return (unsigned char )1 ;
}
goto const_check ;
}
base_check :
# 1488 ""
if (_au0_oper )
# 1489 ""
if (_au1_first || (1 != _au1_ptr_count )){ 
# 1490 ""
if ((_au1_b1 == 38 )|| (_au1_b2 == 38 ))return (unsigned char )1 ;
}
else { 
# 1493 ""
if (_au1_b1 == 38 ){ 
# 1494 ""
register Ptype _au3_tpx ;

# 1494 ""
_au3_tpx = _au0_this ;
tpxloop :
# 1496 ""
switch (_au3_tpx -> _node_base ){ 
# 1497 ""
default : 
# 1498 ""
const_problem = 0 ;
return (unsigned char )1 ;
case 38 : break ;
case 125 : 
# 1502 ""
case 110 : _au3_tpx = (((struct vec *)_au3_tpx ))-> _pvtyp_typ ;
goto tpxloop ;
case 97 : _au3_tpx = (((struct basetype *)_au3_tpx ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto tpxloop ;
}
_au3_tpx = _au0_t ;
bloop :
# 1509 ""
switch (_au3_tpx -> _node_base ){ 
# 1510 ""
default : 
# 1511 ""
const_problem = 0 ;
return (unsigned char )1 ;
case 110 : 
# 1514 ""
case 125 : 
# 1515 ""
case 108 : Nstd ++ ;
goto const_check ;
case 97 : _au3_tpx = (((struct basetype *)_au3_tpx ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto bloop ;
}
}
if (_au1_b2 != 138 ){ 
# 1522 ""
const_problem = 0 ;
return (unsigned char )1 ;
}
}
switch (_au0_oper ){ 
# 1527 ""
case 0 : 
# 1528 ""
if (_au1_b1 != _au1_b2 ){ 
# 1529 ""
const_problem = 0 ;
}
return (unsigned char )1 ;
case 78 : 
# 1533 ""
switch (_au1_b1 ){ 
# 1534 ""
case 121 : 
# 1535 ""
case 138 : 
# 1536 ""
case 5 : 
# 1537 ""
case 29 : 
# 1538 ""
case 21 :
# 1538 ""

# 1539 ""
switch (_au1_b2 ){ 
# 1540 ""
case 22 : 
# 1541 ""
case 15 : 
# 1542 ""
case 11 : 
# 1543 ""
case 181 : 
# 1544 ""
case 121 : 
# 1545 ""
case 138 :
# 1545 ""

# 1546 ""
case 5 : 
# 1547 ""
case 29 : 
# 1548 ""
case 21 : 
# 1549 ""
case 114 : 
# 1550 ""
Nstd ++ ;
if (_au1_b1 == 121 )echeck ( _au1_t1 , _au1_t2 ) ;
goto const_check ;
}
return (unsigned char )1 ;
case 22 : 
# 1556 ""
switch (_au1_b2 ){ 
# 1557 ""
case 15 : 
# 1558 ""
case 11 : 
# 1559 ""
case 181 : 
# 1560 ""
case 138 : 
# 1561 ""
case 121 :
# 1561 ""

# 1562 ""
case 5 : 
# 1563 ""
case 29 : 
# 1564 ""
case 21 : 
# 1565 ""
case 114 : 
# 1566 ""
Nstd ++ ;
goto const_check ;
}
return (unsigned char )1 ;
case 15 : 
# 1571 ""
case 11 : 
# 1572 ""
case 181 : 
# 1573 ""
switch (_au1_b2 ){ 
# 1574 ""
case 22 : 
# 1575 ""
case 138 : 
# 1576 ""
case 121 :
# 1576 ""

# 1577 ""
case 5 : 
# 1578 ""
case 29 : 
# 1579 ""
case 21 : 
# 1580 ""
case 15 : 
# 1581 ""
case 11 : 
# 1582 ""
case 181 : 
# 1583 ""
Nstd ++ ;
# 1583 ""

# 1584 ""
goto const_check ;
}
return (unsigned char )1 ;
case 125 : 
# 1588 ""
switch (_au1_b2 ){ 
# 1589 ""
case 138 : 
# 1590 ""
Nstd ++ ;
goto const_check ;
}
case 158 : 
# 1594 ""
case 110 : 
# 1595 ""
case 119 : 
# 1596 ""
case 108 : 
# 1597 ""
return (unsigned char )1 ;
}
case 136 : 
# 1600 ""
case 70 : 
# 1601 ""
case 28 : 
# 1602 ""
switch (_au1_b1 ){ 
# 1603 ""
case 119 : 
# 1604 ""
return (unsigned char )1 ;
# 1604 ""

# 1605 ""
case 121 : 
# 1606 ""
case 138 : 
# 1607 ""
case 5 : 
# 1608 ""
case 29 : 
# 1609 ""
case 21 : 
# 1610 ""
case 22 : 
# 1611 ""
suppress_error ++ ;
# 1611 ""

# 1612 ""
_au1_r = ( _type_kind ( _au1_t2 , ((unsigned char )70 ), (unsigned char )'P' ) ) ;
suppress_error -- ;
switch (_au1_r ){ 
# 1615 ""
case 'F' : 
# 1616 ""
break ;
case 'A' : 
# 1618 ""
case 'P' : 
# 1619 ""
case 108 : return (unsigned char )1 ;
}
if (_au1_b1 == 121 )echeck ( _au1_t1 , _au1_t2 ) ;
break ;
case 15 : 
# 1624 ""
case 11 : 
# 1625 ""
case 181 : 
# 1626 ""
suppress_error ++ ;
_au1_r = ( _type_kind ( _au1_t2 , ((unsigned char )70 ), (unsigned char )'N' ) ) ;
suppress_error -- ;
switch (_au1_r ){ 
# 1630 ""
case 'A' : 
# 1631 ""
case 'P' : 
# 1632 ""
case 108 : return (unsigned char )1 ;
}
break ;
case 110 : 
# 1636 ""
return (unsigned char )1 ;
case 125 : 
# 1638 ""
suppress_error ++ ;
_au1_r = ( _type_kind ( _au1_t2 , ((unsigned char )70 ), (unsigned char )'P' ) ) ;
suppress_error -- ;
switch (_au1_r ){ 
# 1642 ""
case 'A' : 
# 1643 ""
case 'I' : 
# 1644 ""
case 'F' : return (unsigned char )1 ;
case 108 : if ((((struct ptr *)_au1_t1 ))-> _pvtyp_typ -> _node_base != 108 )return (unsigned char )1 ;
}
break ;
case 158 : 
# 1649 ""
return (unsigned char )1 ;
case 108 : 
# 1651 ""
switch (_au0_oper ){ 
# 1652 ""
case 136 : 
# 1653 ""
case 70 : 
# 1654 ""
return (unsigned char )1 ;
}
}
break ;
}
goto const_check ;
}
;

/* the end */
