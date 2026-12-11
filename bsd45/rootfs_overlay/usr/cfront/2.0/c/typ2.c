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
extern int chars_in_largest ;
int largest_int = 0 ;
char typ_init ()
# 834 ""
{ 
# 834 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 835 ""
chars_in_largest = strlen ( (char *)LARGEST_INT ) ;
largest_int = (((int )str_to_long ( (char *)LARGEST_INT ) ));
defa_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )21 , (struct name *)0 ) ;
int_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )21 , (struct name *)0 ) ;
int_type -> _node_permanent = 1 ;
defa_type -> _node_permanent = 1 ;
moe_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )21 , (struct name *)0 ) ;
moe_type -> _node_permanent = 1 ;
moe_type -> _basetype_b_const = 1 ;
_basetype_check ( moe_type , (struct name *)0 ) ;
uint_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )21 , (struct name *)0 ) ;
uint_type -> _node_permanent = 1 ;
_basetype_type_adj ( uint_type , (unsigned char )37 ) ;
_basetype_check ( uint_type , (struct name *)0 ) ;
long_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )22 , (struct name *)0 ) ;
long_type -> _node_permanent = 1 ;
_basetype_check ( long_type , (struct name *)0 ) ;
ulong_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )22 , (struct name *)0 ) ;
ulong_type -> _node_permanent = 1 ;
_basetype_type_adj ( ulong_type , (unsigned char )37 ) ;
_basetype_check ( ulong_type , (struct name *)0 ) ;
short_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )29 , (struct name *)0 ) ;
short_type -> _node_permanent = 1 ;
_basetype_check ( short_type , (struct name *)0 ) ;
ushort_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )29 , (struct name *)0 ) ;
ushort_type -> _node_permanent = 1 ;
_basetype_type_adj ( ushort_type , (unsigned char )37 ) ;
_basetype_check ( ushort_type , (struct name *)0 ) ;
float_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )15 , (struct name *)0 ) ;
float_type -> _node_permanent = 1 ;
double_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )11 , (struct name *)0 ) ;
double_type -> _node_permanent = 1 ;
ldouble_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )181 , (struct name *)0 ) ;
ldouble_type -> _node_permanent = 1 ;
zero_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )138 , (struct name *)0 ) ;
zero_type -> _node_permanent = 1 ;
zero -> _expr__O4.__C4_tp = (struct type *)zero_type ;
void_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )38 , (struct name *)0 ) ;
void_type -> _node_permanent = 1 ;
char_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )5 , (struct name *)0 ) ;
char_type -> _node_permanent = 1 ;
uchar_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )5 , (struct name *)0 ) ;
uchar_type -> _node_permanent = 1 ;
_basetype_type_adj ( uchar_type , (unsigned char )37 ) ;
_basetype_check ( uchar_type , (struct name *)0 ) ;
Pchar_type = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 880 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)char_type )), ((_au0__Xthis__ctor_ptr ))) )
# 880 ""
) ) ))) ;
Pchar_type -> _node_permanent = 1 ;
Pint_type = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 882 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)int_type )), ((_au0__Xthis__ctor_ptr ))) )
# 882 ""
) ) ))) ;
Pint_type -> _node_permanent = 1 ;
Pvoid_type = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 884 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)void_type )), ((_au0__Xthis__ctor_ptr ))) )
# 884 ""
) ) ))) ;
Pvoid_type -> _node_permanent = 1 ;
Pfctvec_type = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)int_type , (struct name *)0 , (unsigned char )0 ) ;
Pfctvec_type = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 887 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = Pfctvec_type ), ((_au0__Xthis__ctor_ptr ))) ) )
# 887 ""
) ))) ;
Pfctvec_type = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 888 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = Pfctvec_type ), ((_au0__Xthis__ctor_ptr ))) ) )
# 888 ""
) ))) ;
Pfctvec_type -> _node_permanent = 1 ;
any_tbl = (struct table *)_table__ctor ( (struct table *)0 , (short )20 , (struct table *)0 , (struct name *)0 ) ;
gtbl = (struct table *)_table__ctor ( (struct table *)0 , (short )257 , (struct table *)0 , (struct name *)0 ) ;
gtbl -> _table_t_name = (struct name *)_name__ctor ( (struct name *)0 , "global") ;
}
;

# 894 ""
Pbase _basetype_arit_conv (_au0_this , _au0_t )
# 434 ""
struct basetype *_au0_this ;

# 894 ""
Pbase _au0_t ;
{ 
# 897 ""
bit _au1_l ;
bit _au1_u ;
bit _au1_f ;
bit _au1_l1 ;
bit _au1_u1 ;
bit _au1_f1 ;

# 896 ""
while (_au0_this -> _node_base == 97 )_au0_this = (((struct basetype *)(((struct basetype *)_au0_this ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
;

# 897 ""
;

# 897 ""
;

# 897 ""
_au1_l1 = (_au0_this -> _node_base == 22 );

# 897 ""
_au1_u1 = _au0_this -> _basetype_b_unsigned ;

# 897 ""
_au1_f1 = (((_au0_this -> _node_base == 15 )|| (_au0_this -> _node_base == 11 ))|| (_au0_this -> _node_base == 181 ));

# 903 ""
if (_au0_t ){ 
# 904 ""
while (_au0_t -> _node_base == 97 )_au0_t = (((struct basetype *)(((struct basetype *)_au0_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
{ bit _au2_l2 ;
bit _au2_u2 ;
bit _au2_f2 ;

# 905 ""
_au2_l2 = (_au0_t -> _node_base == 22 );
_au2_u2 = _au0_t -> _basetype_b_unsigned ;
_au2_f2 = (((_au0_t -> _node_base == 15 )|| (_au0_t -> _node_base == 11 ))|| (_au0_this -> _node_base == 181 ));
_au1_l = (_au1_l1 || _au2_l2 );
_au1_u = (_au1_u1 || _au2_u2 );
_au1_f = (_au1_f1 || _au2_f2 );
}
}
else 
# 912 ""
{ 
# 913 ""
_au1_l = _au1_l1 ;
_au1_u = _au1_u1 ;
_au1_f = _au1_f1 ;
}
if (_au1_f ){ 
# 918 ""
if ((_au0_this -> _node_base == 181 )|| (_au0_t && (_au0_t -> _node_base == 181 )))return ldouble_type ;
if ((_au0_this -> _node_base == 11 )|| (_au0_t && (_au0_t -> _node_base == 11 )))return double_type ;
return float_type ;
}
if (_au1_l & _au1_u )return ulong_type ;
if (_au1_l & (! _au1_u ))return long_type ;
if (_au1_u ){ 
# 925 ""
if ((_au0_this -> _node_base == 21 )|| (_au0_t && (_au0_t -> _node_base == 21 )))return uint_type ;
if (SZ_SHORT == SZ_INT )
# 927 ""
if ((_au0_this -> _node_base == 29 )|| (_au0_t && (_au0_t -> _node_base == 29 )))return uint_type ;
return int_type ;
}
return int_type ;
}
;

# 932 ""
bit vec_const = 0 ;
bit fct_const = 0 ;
bit _type_tconst (_au0_this )
# 289 ""
struct type *_au0_this ;

# 935 ""
{ 
# 936 ""
Ptype _au1_t ;

# 936 ""
_au1_t = _au0_this ;
vec_const = 0 ;
fct_const = 0 ;
xxx :
# 940 ""
switch (_au1_t -> _node_base ){ 
# 941 ""
case 97 : 
# 942 ""
if ((((struct basetype *)_au1_t ))-> _basetype_b_const )return (unsigned char )1 ;
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto xxx ;
case 110 : 
# 946 ""
vec_const = 1 ;
return (unsigned char )1 ;
case 125 : 
# 949 ""
case 158 : 
# 950 ""
return (((struct ptr *)_au1_t ))-> _ptr_rdo ;
case 108 : 
# 952 ""
case 76 : 
# 953 ""
fct_const = 1 ;
return (unsigned char )1 ;
default : 
# 956 ""
return (((struct basetype *)_au1_t ))-> _basetype_b_const ;
}
}
;

# 959 ""
TOK _type_set_const (_au0_this , _au0_mode )
# 289 ""
struct type *_au0_this ;

# 959 ""
bit _au0_mode ;
{ 
# 961 ""
Ptype _au1_t ;
int _au1_m ;

# 961 ""
_au1_t = _au0_this ;

# 963 ""
xxx :
# 964 ""
switch (_au1_t -> _node_base ){ 
# 965 ""
case 97 : 
# 966 ""
_au1_m = (((struct basetype *)_au1_t ))-> _basetype_b_const ;
(((struct basetype *)_au1_t ))-> _basetype_b_const = _au0_mode ;
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto xxx ;
case 141 : 
# 971 ""
case 158 : 
# 972 ""
case 110 : 
# 973 ""
return _au1_t -> _node_base ;
case 125 : 
# 975 ""
_au1_m = (((struct ptr *)_au1_t ))-> _ptr_rdo ;
(((struct ptr *)_au1_t ))-> _ptr_rdo = _au0_mode ;
return (unsigned char )_au1_m ;
default : 
# 979 ""
_au1_m = (((struct basetype *)_au1_t ))-> _basetype_b_const ;
(((struct basetype *)_au1_t ))-> _basetype_b_const = _au0_mode ;
return (unsigned char )_au1_m ;
}
}
;

# 984 ""
Pptr _type_is_ref (_au0_this )
# 289 ""
struct type *_au0_this ;

# 985 ""
{ 
# 986 ""
Ptype _au1_t ;

# 986 ""
_au1_t = _au0_this ;
xxx :
# 988 ""
switch (_au1_t -> _node_base ){ 
# 989 ""
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 989 ""
goto xxx ;
case 158 : return (((struct ptr *)_au1_t ));
default : return (struct ptr *)0 ;
}
}
;

# 994 ""
Pclass Mptr ;
Pptr _type_is_ptr (_au0_this )
# 289 ""
struct type *_au0_this ;

# 996 ""
{ 
# 997 ""
Ptype _au1_t ;

# 997 ""
_au1_t = _au0_this ;
xxx :
# 999 ""
switch (_au1_t -> _node_base ){ 
# 1000 ""
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1000 ""
goto xxx ;
case 125 : 
# 1002 ""
case 110 : Mptr = (((struct ptr *)_au1_t ))-> _ptr_memof ;
return (((struct ptr *)_au1_t ));
default : return (struct ptr *)0 ;
}
}
;

# 1007 ""
Pptr _type_is_ptr_or_ref (_au0_this )
# 289 ""
struct type *_au0_this ;

# 1008 ""
{ 
# 1009 ""
Ptype _au1_t ;

# 1009 ""
_au1_t = _au0_this ;
xxx :
# 1011 ""
switch (_au1_t -> _node_base ){ 
# 1012 ""
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1012 ""
goto xxx ;
case 125 : 
# 1014 ""
case 158 : 
# 1015 ""
case 110 : Mptr = (((struct ptr *)_au1_t ))-> _ptr_memof ;
return (((struct ptr *)_au1_t ));
default : return (struct ptr *)0 ;
}
}
;

# 1020 ""
int _type_align (_au0_this )
# 289 ""
struct type *_au0_this ;

# 1021 ""
{ 
# 1022 ""
Ptype _au1_t ;

# 1022 ""
_au1_t = _au0_this ;
xx :
# 1024 ""
switch (_au1_t -> _node_base ){ 
# 1025 ""
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1025 ""
goto xx ;
case 119 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1026 ""
goto xx ;
case 110 : _au1_t = (((struct vec *)_au1_t ))-> _pvtyp_typ ;

# 1027 ""
goto xx ;
case 141 : return 1 ;
case 5 : return AL_CHAR ;
case 29 : return AL_SHORT ;
case 21 : return AL_INT ;
case 22 : return AL_LONG ;
case 15 : return AL_FLOAT ;
case 11 : return AL_DOUBLE ;
case 181 : return AL_LDOUBLE ;
case 125 : 
# 1037 ""
case 158 : return AL_WPTR ;
case 6 : return (int )(((struct classdef *)_au1_t ))-> _classdef_obj_align ;
case 13 : 
# 1040 ""
case 121 : return AL_INT ;
case 38 : error ( (char *)"illegal use of void") ;

# 1041 ""
return AL_INT ;
default : { 
# 1044 ""
struct ea _au0__V12 ;

# 1044 ""
struct ea _au0__V13 ;

# 1042 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"(%d,%k)->type::align", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)_au1_t )),
# 1042 ""
((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_i = ((long )_au1_t ->
# 1042 ""
_node_base )), ((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;

# 1045 ""
bit fake_sizeof ;
int _type_tsizeof (_au0_this )
# 289 ""
struct type *_au0_this ;

# 1047 ""
{ 
# 1048 ""
Ptype _au1_t ;

# 1048 ""
_au1_t = _au0_this ;
zx :
# 1050 ""
if (_au1_t == 0 )errorFI_PC__ ( (int )'i' , (char *)"typ.tsizeof(t==0)") ;
switch (_au1_t -> _node_base ){ 
# 1052 ""
case 97 : 
# 1053 ""
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto zx ;
case 119 : 
# 1056 ""
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au1_t == 0 )return (int )0 ;
goto zx ;
case 141 : return 1 ;
case 38 : return (int )0 ;
case 138 : return SZ_WPTR ;
case 5 : return SZ_CHAR ;
case 29 : return SZ_SHORT ;
case 21 : return SZ_INT ;
case 22 : return SZ_LONG ;
case 15 : return SZ_FLOAT ;
case 11 : return SZ_DOUBLE ;
case 181 : return SZ_LDOUBLE ;
case 110 : 
# 1070 ""
{ Pvec _au3_v ;

# 1070 ""
_au3_v = (((struct vec *)_au1_t ));
if (_au3_v -> _vec_size == 0 ){ 
# 1072 ""
if (fake_sizeof == 0 )errorFI_PC__ ( (int )'w' , (char *)"sizeof array with undeclared dimension") ;
return SZ_WPTR ;
}
return (_au3_v -> _vec_size * _type_tsizeof ( _au3_v -> _pvtyp_typ ) );
}
case 158 : 
# 1078 ""
case 125 : 
# 1079 ""
{ int _au3_k ;

# 1079 ""
_au3_k = ((((struct ptr *)_au1_t ))-> _ptr_memof ? 4: 0);
_au1_t = (((struct ptr *)_au1_t ))-> _pvtyp_typ ;
xxx :
# 1082 ""
switch (_au1_t -> _node_base ){ 
# 1083 ""
default : return SZ_WPTR ;
case 5 : return SZ_BPTR ;
case 108 : return (SZ_WPTR + _au3_k );
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1086 ""
goto xxx ;
}
}
case 114 : 
# 1090 ""
return (int )(((((struct basetype *)_au1_t ))-> _basetype_b_bits / BI_IN_BYTE )+ 1 );
case 6 : 
# 1092 ""
{ 
# 1093 ""
Pclass _au3_cl ;

# 1093 ""
_au3_cl = (((struct classdef *)_au1_t ));
if ((_au3_cl -> _type_defined & 3)== 0 ){ 
# 1095 ""
{ 
# 1106 ""
struct ea _au0__V14 ;

# 1095 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%tU, size not known", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au3_cl )), ((((struct ea *)(&
# 1095 ""
_au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return SZ_INT ;
} }
if (_au3_cl -> _classdef_c_body == 1 )
# 1099 ""
_classdef_dcl_print ( _au3_cl , (struct name *)0 ) ;
return _au3_cl -> _classdef_obj_size ;
}
case 121 : 
# 1103 ""
case 13 : return SZ_INT ;
default : return (int )0 ;
}
}
;

# 1107 ""
bit _type_vec_type (_au0_this )
# 289 ""
struct type *_au0_this ;

# 1108 ""
{ 
# 1109 ""
Ptype _au1_t ;

# 1109 ""
_au1_t = _au0_this ;
xx :
# 1111 ""
switch (_au1_t -> _node_base ){ 
# 1112 ""
case 141 : 
# 1113 ""
case 110 : 
# 1114 ""
case 125 : 
# 1115 ""
case 158 : return (unsigned char
# 1115 ""
)1 ;
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1116 ""
goto xx ;
default : return (unsigned char )0 ;
}
}
;

# 1120 ""
int ref_initializer = 0 ;
Ptype _type_deref (_au0_this )
# 289 ""
struct type *_au0_this ;

# 1122 ""
{ 
# 1123 ""
Ptype _au1_t ;

# 1123 ""
_au1_t = _au0_this ;
xx :
# 1125 ""
switch (_au1_t -> _node_base ){ 
# 1126 ""
case 97 : 
# 1127 ""
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto xx ;
case 125 : 
# 1130 ""
case 158 : 
# 1131 ""
case 110 : 
# 1132 ""
{ if (_au1_t == Pvoid_type )error ( (char *)"void* deRd") ;
{ Ptype _au3_tt ;

# 1133 ""
_au3_tt = (_au1_t = (((struct vec *)_au1_t ))-> _pvtyp_typ );
if (ref_initializer == 0 ){ 
# 1135 ""
while (_au3_tt -> _node_base == 97 )_au3_tt = (((struct basetype *)_au3_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au3_tt -> _node_base == 119 ){ 
# 1137 ""
_au3_tt = (((struct basetype *)_au3_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au3_tt && ((((struct classdef *)_au3_tt ))-> _type_defined & 3))
# 1139 ""
(_type_tsizeof ( _au1_t ) );
}
}
}
}

# 1143 ""
case 141 : 
# 1144 ""
return _au1_t ;
default : 
# 1146 ""
error ( (char *)"nonP deRd") ;
return (struct type *)any_type ;
}
}
;

# 1150 ""
Pfct _type_memptr (_au0_this )
# 289 ""
struct type *_au0_this ;

# 1151 ""
{ 
# 1152 ""
Ptype _au1_t ;

# 1152 ""
_au1_t = _au0_this ;
while (_au1_t -> _node_base == 97 )_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if ((_au1_t -> _node_base != 125 )|| ((((struct ptr *)_au1_t ))-> _ptr_memof == 0 ))return (struct fct *)0 ;
_au1_t = (((struct ptr *)_au1_t ))-> _pvtyp_typ ;
while (_au1_t -> _node_base == 97 )_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
return ((_au1_t -> _node_base == 108 )? (((struct fct *)_au1_t )): (((struct fct *)0 )));
}
;

/* the end */
