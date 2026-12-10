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
extern struct loc no_where ;
static char vbase_pointers (_au0_fn , _au0_cl )Pname _au0_fn ;

# 832 ""
Pclass _au0_cl ;
{ 
# 834 ""
Pfct _au1_f ;

# 834 ""
_au1_f = (((struct fct *)_au0_fn -> _expr__O4.__C4_tp ));
if (_au0_fn -> _name_n_oper == 161 ){ 
# 836 ""
Pname _au2_d ;
Pbcl _au2_b ;

# 836 ""
_au2_d = 0 ;
for(_au2_b = _au0_cl -> _classdef_baselist ;_au2_b ;_au2_b = _au2_b -> _basecl_next ) { 
# 838 ""
if (_au2_b -> _node_base != 77 )continue ;
{ Pname _au3_a ;

# 839 ""
_au3_a = (struct name *)_name__ctor ( (struct name *)0 , _au2_b -> _basecl_bclass -> _classdef_string ) ;
_au3_a -> _expr__O4.__C4_tp = _au2_b -> _basecl_bclass -> _classdef_this_type ;
_au3_a -> _name_n_list = _au2_d ;
_au3_a -> _expr__O7.__C7_n_table = (_au1_f -> _fct_body ? _au1_f -> _fct_body -> _stmt_memtbl : (((struct table *)0 )));
_au3_a -> _name_where = no_where ;
_au2_d = _au3_a ;
}
}

# 846 ""
if (_au2_d ){ 
# 847 ""
{ Pname _au3_dd ;

# 847 ""
_au3_dd = _au2_d ;

# 847 ""
for(;;) { 
# 848 ""
if (_au2_d -> _name_n_list == 0 ){ 
# 849 ""
_au2_d -> _name_n_list = _au1_f -> _fct_f_args -> _name_n_list ;
break ;
}
_au2_d = _au2_d -> _name_n_list ;
}
_au1_f -> _fct_f_args -> _name_n_list = _au3_dd ;
}
}
}

# 857 ""
if (_au0_fn -> _name_n_oper == 162 ){ 
# 858 ""
Pname _au2_fa ;

# 862 ""
Pname _au2_a ;

# 858 ""
_au2_fa = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au2_fa -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au2_fa -> _name_n_scope = 136 ;
_au2_fa -> _name_where = no_where ;
_au2_a = _au1_f -> _fct_f_args ;
if (_au2_a == 0 )
# 864 ""
_au1_f -> _fct_f_args = _au2_fa ;
else { 
# 866 ""
for(;;_au2_a = _au2_a -> _name_n_list ) { 
# 867 ""
if (_au2_a -> _name_n_list == 0 ){ 
# 868 ""
_au2_a -> _name_n_list = _au2_fa ;
break ;
}
}
}
}
}
;

# 875 ""
extern char make_res (_au0_f )Pfct _au0_f ;
{ 
# 877 ""
Pname _au1_cl ;

# 879 ""
Pname _au1_rv ;

# 880 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 877 ""
_au1_cl = _type_is_cl_obj ( _au0_f -> _fct_returns ) ;
if ((_au1_cl == 0 )|| (( (((struct classdef *)_au1_cl -> _expr__O4.__C4_tp ))-> _classdef_c_itor ) == 0 ))return ;
_au1_rv = (struct name *)_name__ctor ( (struct name *)0 , "_result") ;
_au1_rv -> _expr__O4.__C4_tp = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof
# 880 ""
(struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au0_f -> _fct_returns ), ((_au0__Xthis__ctor_ptr )))
# 880 ""
) ) ) ))) ;
_au1_rv -> _name_n_scope = 108 ;
_au1_rv -> _name_n_used = 1 ;
_au1_rv -> _name_n_list = _au0_f -> _fct_argtype ;
if (_au0_f -> _fct_f_this )
# 885 ""
_au0_f -> _fct_f_this -> _name_n_list = _au1_rv ;
else 
# 887 ""
_au0_f -> _fct_f_args = _au1_rv ;
_au0_f -> _fct_f_result = _au1_rv ;
_au0_f -> _fct_s_returns = (struct type *)void_type ;
}
;

# 891 ""
char _name_check_oper (_au0_this , _au0_cn )
# 641 ""
struct name *_au0_this ;

# 891 ""
Pname _au0_cn ;
{ 
# 893 ""
switch (_au0_this -> _name_n_oper ){ 
# 894 ""
case 109 : 
# 895 ""
case 111 : 
# 896 ""
case 44 : 
# 897 ""
if (_au0_cn == 0 ){ 
# 984 ""
struct
# 984 ""
ea _au0__V12 ;

# 897 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"operator%s must be aM", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)(keys [_au0_this -> _name_n_oper ]))), ((((struct
# 897 ""
ea *)(& _au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
case 70 : 
# 900 ""
if (_au0_cn == 0 ){ 
# 984 ""
struct ea _au0__V13 ;

# 900 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"operator%k() must be aM (thisD will soon cease to compile)", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 900 ""
_name_n_oper )), ((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} break ;
case 0 : 
# 903 ""
case 123 : 
# 904 ""
if (_au0_cn && (strcmp ( (char *)_au0_cn -> _expr__O5.__C5_string , (char *)_au0_this -> _expr__O5.__C5_string ) ==
# 904 ""
0 )){ 
# 905 ""
if (_au0_this -> _expr__O4.__C4_tp -> _node_base == 108 ){ 
# 906 ""
Pfct _au4_f ;

# 906 ""
_au4_f = (((struct fct *)_au0_this -> _expr__O4.__C4_tp ));
if (_au4_f -> _fct_returns != (struct type *)defa_type )
# 908 ""
{ 
# 984 ""
struct ea _au0__V14 ;

# 984 ""
struct ea _au0__V15 ;

# 908 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s::%s()W returnT", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_string )), ((((struct
# 908 ""
ea *)(& _au0__V14 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_string )),
# 908 ""
((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au4_f -> _fct_returns = (struct type *)void_type ;
_au0_this -> _expr__O5.__C5_string = "__ct";
_au0_this -> _name_n_oper = 161 ;
}
else 
# 914 ""
{ 
# 984 ""
struct ea _au0__V16 ;

# 984 ""
struct ea _au0__V17 ;

# 914 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"struct%nM%n", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char *)_au0_cn )),
# 914 ""
((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)_au0_cn )),
# 914 ""
((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else 
# 917 ""
_au0_this -> _name_n_oper = 0 ;
break ;
case 162 : 
# 920 ""
if (_au0_cn == 0 ){ 
# 921 ""
_au0_this -> _name_n_oper = 0 ;
{ 
# 984 ""
struct ea _au0__V18 ;

# 922 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"destructor ~%s() not inC", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_string )), ((((struct
# 922 ""
ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else if (strcmp ( (char *)_au0_cn -> _expr__O5.__C5_string , (char *)_au0_this -> _expr__O5.__C5_string ) == 0 ){ 
# 925 ""
dto :
# 926 ""
{ Pfct _au3_f ;
# 926 ""
_au3_f = (((struct fct *)_au0_this -> _expr__O4.__C4_tp ));
_au0_this -> _expr__O5.__C5_string = "__dt";
if (_au0_this -> _expr__O4.__C4_tp -> _node_base != 108 ){ 
# 929 ""
{ 
# 984 ""
struct ea _au0__V19 ;

# 984 ""
struct ea _au0__V20 ;

# 929 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s::~%s notF", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)_au0_cn -> _expr__O5.__C5_string )), ((((struct
# 929 ""
ea *)(& _au0__V19 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)_au0_cn -> _expr__O5.__C5_string )),
# 929 ""
((((struct ea *)(& _au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)void_type , (struct name *)0 , (unsigned char )1 ) ;
# 930 ""
} }
else 
# 932 ""
if (_au3_f -> _fct_returns != (struct type *)defa_type )
# 933 ""
{ 
# 984 ""
struct ea _au0__V21 ;

# 984 ""
struct ea _au0__V22 ;

# 933 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s::~%s()W returnT", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char *)_au0_cn -> _expr__O5.__C5_string )), ((((struct
# 933 ""
ea *)(& _au0__V21 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)_au0_cn -> _expr__O5.__C5_string )),
# 933 ""
((((struct ea *)(& _au0__V22 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_f -> _fct_argtype ){ 
# 935 ""
{ 
# 984 ""
struct ea _au0__V23 ;

# 984 ""
struct ea _au0__V24 ;

# 935 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s::~%s()WAs", (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au0_cn -> _expr__O5.__C5_string )), ((((struct
# 935 ""
ea *)(& _au0__V23 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)_au0_cn -> _expr__O5.__C5_string )),
# 935 ""
((((struct ea *)(& _au0__V24 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au3_f -> _fct_nargs = 0 ;
_au3_f -> _fct_nargs_known = 1 ;
_au3_f -> _fct_argtype = 0 ;
} }
_au3_f -> _fct_returns = (struct type *)void_type ;
}
}
else 
# 942 ""
{ 
# 943 ""
if (strcmp ( (char *)_au0_this -> _expr__O5.__C5_string , (char *)"__dt") == 0 )goto dto ;
{ 
# 984 ""
struct ea _au0__V25 ;

# 984 ""
struct ea _au0__V26 ;

# 944 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"~%s in %s", (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_string )), ((((struct
# 944 ""
ea *)(& _au0__V25 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char *)_au0_cn -> _expr__O5.__C5_string )),
# 944 ""
((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _name_n_oper = 0 ;
} }
break ;
case 97 : 
# 949 ""
if (_au0_cn == 0 ){ 
# 950 ""
{ 
# 984 ""
struct ea _au0__V27 ;

# 950 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"operator%t() not aM", (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char *)(((struct type *)_au0_this -> _expr__O6.__C6_n_initializer )))),
# 950 ""
((((struct ea *)(& _au0__V27 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _name_n_oper = 0 ;
_au0_this -> _expr__O6.__C6_n_initializer = 0 ;
} }
else { 
# 955 ""
Pfct _au3_f ;
Ptype _au3_tx ;

# 955 ""
_au3_f = (((struct fct *)_au0_this -> _expr__O4.__C4_tp ));
_au3_tx = (((struct type *)_au0_this -> _expr__O6.__C6_n_initializer ));
_au0_this -> _expr__O6.__C6_n_initializer = 0 ;
if (_au3_f -> _node_base != 108 ){ 
# 984 ""
struct ea _au0__V28 ;

# 984 ""
struct ea _au0__V29 ;

# 958 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badT for%n::operator%t()", (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_p = ((char *)_au0_cn )), ((((struct ea *)(&
# 958 ""
_au0__V28 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_p = ((char *)_au3_tx )), ((((struct ea *)(&
# 958 ""
_au0__V29 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_f -> _fct_returns != (struct type *)defa_type ){ 
# 960 ""
{ 
# 984 ""
struct ea _au0__V30 ;

# 984 ""
struct ea _au0__V31 ;

# 960 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"resultT for%n::operator%t()", (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_p = ((char *)_au0_cn )), ((((struct ea *)(&
# 960 ""
_au0__V30 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_p = ((char *)_au3_tx )), ((((struct ea *)(&
# 960 ""
_au0__V31 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
if (_au3_f -> _fct_returns && (_au3_f -> _fct_returns -> _node_permanent == 0 ))_type_del ( _au3_f -> _fct_returns ) ;
} }
if (_au3_f -> _fct_argtype ){ 
# 964 ""
{ 
# 984 ""
struct ea _au0__V32 ;

# 984 ""
struct ea _au0__V33 ;

# 964 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n::operator%t()WAs", (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)_au0_cn )), ((((struct ea *)(&
# 964 ""
_au0__V32 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_p = ((char *)_au3_tx )), ((((struct ea *)(&
# 964 ""
_au0__V33 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au3_f -> _fct_argtype = 0 ;
} }
_au3_f -> _fct_returns = _au3_tx ;
{ Pname _au3_nx ;

# 968 ""
_au3_nx = _type_is_cl_obj ( _au3_tx ) ;
if (_au3_nx && can_coerce ( _au3_tx , _au0_cn -> _expr__O4.__C4_tp ) ){ 
# 984 ""
struct ea _au0__V34 ;

# 984 ""
struct ea _au0__V35 ;

# 984 ""
struct ea _au0__V36 ;

# 984 ""
struct ea _au0__V37 ;

# 969 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"both %n::%n(%n) and %n::operator%t()", (struct ea *)( ( (((struct ea *)(& _au0__V34 ))-> _ea__O1.__C1_p = ((char *)_au0_cn )), ((((struct ea *)(&
# 969 ""
_au0__V34 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_p = ((char *)_au0_cn )), ((((struct ea *)(&
# 969 ""
_au0__V35 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_p = ((char *)_au3_nx )), ((((struct ea *)(&
# 969 ""
_au0__V36 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_p = ((char *)_au3_tx )), ((((struct ea *)(&
# 969 ""
_au0__V37 ))))) ) ) ;
} { char _au3_buf [256];
char *_au3_bb ;
int _au3_l2 ;

# 971 ""
_au3_bb = _type_signature ( _au3_tx , _au3_buf ) ;
_au3_l2 = (_au3_bb - _au3_buf );
if (255 < _au3_l2 )errorFI_PC__ ( (int )'i' , (char *)"N::check_oper():N buffer overflow") ;
{ char *_au3_p ;

# 974 ""
_au3_p = (((char *)_new ( (long )((sizeof (char ))* (_au3_l2 + 5 ))) ));
(_au3_p [0 ])= '_' ;
(_au3_p [1 ])= '_' ;
(_au3_p [2 ])= 'o' ;
(_au3_p [3 ])= 'p' ;
strcpy ( _au3_p + 4 , (char *)_au3_buf ) ;
_au0_this -> _expr__O5.__C5_string = _au3_p ;
}
}
}
}

# 982 ""
break ;
}
}
;

# 985 ""
extern Pexpr vbase_args (_au0_a , _au0_bn )Pfct _au0_a ;

# 985 ""
Pname _au0_bn ;
{ 
# 987 ""
Pfct _au1_b ;
Pexpr _au1_args ;
Pexpr _au1_tail ;

# 991 ""
Pname _au1_d ;

# 987 ""
_au1_b = (((struct fct *)_au0_bn -> _expr__O4.__C4_tp ));
_au1_args = 0 ;
_au1_tail = 0 ;
if (_au1_b -> _node_base == 76 )_au1_b = (((struct fct *)(((struct gen *)_au1_b ))-> _gen_fct_list -> _name_list_f -> _expr__O4.__C4_tp ));
for(_au1_d = _au1_b -> _fct_f_args -> _name_n_list ;_au1_d != _au1_b -> _fct_argtype ;_au1_d = _au1_d -> _name_n_list ) { 
# 992 ""
{ Pname _au2_dd ;

# 994 ""
Pexpr _au2_aa ;

# 992 ""
_au2_dd = _au0_a -> _fct_f_args -> _name_n_list ;

# 992 ""
for(;_au2_dd ;_au2_dd = _au2_dd -> _name_n_list ) 
# 993 ""
if (strcmp ( (char *)_au2_dd -> _expr__O5.__C5_string , (char *)_au1_d -> _expr__O5.__C5_string ) == 0 )break ;
# 993 ""

# 994 ""
_au2_aa = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , (struct expr *)_au2_dd , (struct expr *)0 ) ;
if (_au1_args == 0 )
# 996 ""
_au1_args = _au2_aa ;
else 
# 998 ""
_au1_tail -> _expr__O6.__C6_e2 = _au2_aa ;
_au1_tail = _au2_aa ;
}
}

# 1001 ""
return _au1_args ;
}
;

# 1003 ""
char _fct_init_bases (_au0_this , _au0_cl , _au0__A38 )
# 472 ""
struct fct *_au0_this ;

# 1003 ""
Pclass _au0_cl ;

# 1003 ""
Pexpr _au0__A38 ;
{ 
# 1005 ""
Ptable _au1_ftbl ;
Pname _au1_nx ;

# 1006 ""
Pname _au1_nn ;

# 1005 ""
_au1_ftbl = _au0_this -> _fct_body -> _stmt_memtbl ;
{ ;

# 1006 ""
_au1_nn = _au0_this -> _fct_f_init ;
for(;_au1_nn ;( _name__dtor ( _au1_nn , 1) , (_au1_nn = _au1_nx )) ) 
# 1006 ""
{ 
# 1007 ""
Pexpr _au2_i ;

# 1007 ""
_au2_i = _au1_nn -> _expr__O6.__C6_n_initializer ;
_au1_nn -> _expr__O6.__C6_n_initializer = 0 ;
_au1_nx = _au1_nn -> _name_n_list ;
if (_au1_nn -> _expr__O5.__C5_string ){ 
# 1011 ""
if (_au1_nn -> _node_base == 123 ){ 
# 1012 ""
{ Pbcl _au4_l ;

# 1012 ""
_au4_l = _au0_cl -> _classdef_baselist ;

# 1012 ""
for(;_au4_l ;_au4_l = _au4_l -> _basecl_next ) { 
# 1013 ""
Pclass _au5_bcl ;

# 1013 ""
_au5_bcl = _au4_l -> _basecl_bclass ;
if (strcmp ( (char *)_au5_bcl -> _classdef_string , (char *)_au1_nn -> _expr__O5.__C5_string ) == 0 ){ 
# 1015 ""
if (_au4_l -> _basecl_init )
# 1016 ""
{ 
# 1058 ""
struct
# 1058 ""
ea _au0__V39 ;

# 1016 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoIrs for%t", (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_p = ((char *)_au5_bcl )), ((((struct ea *)(&
# 1016 ""
_au0__V39 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1018 ""
_au4_l -> _basecl_init = _fct_base_init ( _au0_this , _au5_bcl , _au2_i , _au1_ftbl , _au4_l -> _basecl_obj_offset ) ;
goto con ;
}
}
{ 
# 1058 ""
struct ea _au0__V40 ;

# 1022 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"unexpectedAL: noBC%n", (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 1022 ""
_au0__V40 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
con :
# 1024 ""
continue ;
} }
}
else 
# 1026 ""
{ 
# 1027 ""
Pname _au4_m ;

# 1027 ""
_au4_m = _table_look ( _au0_cl -> _classdef_memtbl , _au1_nn -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au4_m && (_au4_m -> _expr__O7.__C7_n_table == _au0_cl -> _classdef_memtbl ))
# 1029 ""
_au4_m -> _expr__O6.__C6_n_initializer = _fct_mem_init ( _au0_this , _au4_m , _au2_i , _au1_ftbl ) ;
else 
# 1031 ""
{ 
# 1058 ""
struct ea _au0__V41 ;

# 1058 ""
struct ea _au0__V42 ;

# 1031 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n not inC%n", (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_p = ((char *)_au4_m )), ((((struct ea *)(&
# 1031 ""
_au0__V41 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 1031 ""
_au0__V42 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
else { 
# 1035 ""
Pbcl _au3_l ;

# 1035 ""
_au3_l = _au0_cl -> _classdef_baselist ;
if (_au3_l == 0 ){ 
# 1037 ""
error ( (char *)"unexpectedAL: noBC called") ;
continue ;
}
if (_au3_l -> _basecl_next ){ 
# 1041 ""
error ( (char *)"unnamedBCIr: multipleBCs") ;
continue ;
}
if (_au3_l -> _basecl_init )
# 1045 ""
{ 
# 1058 ""
struct ea _au0__V43 ;

# 1045 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoIrs for%t", (struct ea *)( ( (((struct ea *)(& _au0__V43 ))-> _ea__O1.__C1_p = ((char *)_au3_l -> _basecl_bclass )), ((((struct
# 1045 ""
ea *)(& _au0__V43 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 1047 ""
if (strict_opt ){ 
# 1058 ""
struct ea _au0__V44 ;

# 1047 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"anachronism:N ofBC %t missing", (struct ea *)( ( (((struct ea *)(& _au0__V44 ))-> _ea__O1.__C1_p = ((char *)_au3_l -> _basecl_bclass )), ((((struct
# 1047 ""
ea *)(& _au0__V44 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au3_l -> _basecl_init = _fct_base_init ( _au0_this , _au3_l -> _basecl_bclass , _au2_i , _au1_ftbl , _au3_l -> _basecl_obj_offset ) ;
}
}
}
} { Pbcl _au1_l ;

# 1052 ""
_au1_l = _au0_cl -> _classdef_baselist ;

# 1052 ""
for(;_au1_l ;_au1_l = _au1_l -> _basecl_next ) { 
# 1053 ""
Pname _au2_ctor ;
Pclass _au2_bcl ;

# 1054 ""
_au2_bcl = _au1_l -> _basecl_bclass ;
if ((_au1_l -> _basecl_init == 0 )&& (_au2_ctor = ( _au2_bcl -> _classdef_c_ctor ) ))
# 1056 ""
_au1_l -> _basecl_init = _fct_base_init ( _au0_this , _au2_bcl , (struct
# 1056 ""
expr *)0 , _au1_ftbl , _au1_l -> _basecl_obj_offset ) ;
}
}
}
;

# 1059 ""
int inline_restr = 0 ;
char _fct_dcl (_au0_this , _au0_n )
# 472 ""
struct fct *_au0_this ;

# 1060 ""
Pname _au0_n ;
{ 
# 1062 ""
int _au1_nmem ;
Pname _au1_a ;
Pname _au1_ll ;
Ptable _au1_ftbl ;
Pptr _au1_cct ;
int _au1_const_old ;
int _au1_bit_old ;
int _au1_byte_old ;
int _au1_max_old ;

# 1139 ""
Pname _au1_ax ;

# 1140 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1062 ""
_au1_nmem = 20 ;

# 1066 ""
_au1_cct = 0 ;
_au1_const_old = const_save ;
_au1_bit_old = bit_offset ;
_au1_byte_old = byte_offset ;
_au1_max_old = max_align ;
if (_au0_this -> _node_base != 108 ){ 
# 1201 ""
struct ea _au0__V45 ;

# 1071 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"F::dcl(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V45 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1071 ""
_node_base )), ((((struct ea *)(& _au0__V45 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _fct_body == 0 ){ 
# 1201 ""
struct ea _au0__V46 ;

# 1072 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"F::dcl(body=%d)", (struct ea *)( ( (((struct ea *)(& _au0__V46 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1072 ""
_fct_body )), ((((struct ea *)(& _au0__V46 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if ((_au0_n == 0 )|| (_au0_n -> _node_base != 85 )){ 
# 1201 ""
struct ea _au0__V47 ;

# 1201 ""
struct ea _au0__V48 ;

# 1073 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"F::dcl(N=%d %d)", (struct ea *)( ( (((struct ea *)(& _au0__V47 ))-> _ea__O1.__C1_p = ((char *)_au0_n )),
# 1073 ""
((((struct ea *)(& _au0__V47 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V48 ))-> _ea__O1.__C1_i = ((long )(_au0_n ?
# 1073 ""
(((unsigned int )_au0_n -> _node_base )): (((unsigned int )0 ))))), ((((struct ea *)(& _au0__V48 ))))) ) , (struct ea *)ea0 ,
# 1073 ""
(struct ea *)ea0 ) ;
} if (_au0_this -> _fct_body -> _stmt__O10.__C10_own_tbl )return ;
if (_au0_this -> _fct_body -> _stmt_memtbl == 0 )_au0_this -> _fct_body -> _stmt_memtbl = (struct table *)_table__ctor ( (struct table *)0 , (short )(_au1_nmem + 3 ),
# 1075 ""
gtbl , (struct name *)0 ) ;
_au0_this -> _fct_body -> _stmt__O10.__C10_own_tbl = 1 ;
_au1_ftbl = _au0_this -> _fct_body -> _stmt_memtbl ;
_au1_ftbl -> _table_real_block = (struct stmt *)_au0_this -> _fct_body ;
max_align = 0 ;
bit_offset = 0 ;
( (cc ++ ), ((*cc )= (*(cc - 1 )))) ;
cc -> _dcl_context_nof = _au0_n ;
cc -> _dcl_context_ftbl = _au1_ftbl ;
switch (_au0_n -> _name_n_scope ){ 
# 1085 ""
case 0 : 
# 1086 ""
case 25 : 
# 1087 ""
{ cc -> _dcl_context_not = _au0_n -> _expr__O7.__C7_n_table -> _table_t_name ;
cc -> _dcl_context_cot = (((struct classdef *)cc -> _dcl_context_not -> _expr__O4.__C4_tp ));
cc -> _dcl_context_tot = cc -> _dcl_context_cot -> _classdef_this_type ;
if (_au0_this -> _fct_f_this )_au0_this -> _fct_f_this -> _expr__O7.__C7_n_table = _au1_ftbl ;
cc -> _dcl_context_c_this = _au0_this -> _fct_f_this ;
{ Pclass _au3_cl ;

# 1092 ""
_au3_cl = (((struct classdef *)cc -> _dcl_context_not -> _expr__O4.__C4_tp ));
if ((((((_au3_cl -> _classdef_c_body != 3 )|| _au0_n -> _expr__O6.__C6_n_initializer )|| (_au0_n -> _name_n_sto == 31 ))|| _au0_this -> _fct_f_inline )|| _au0_this -> _fct_f_imeasure )|| (_au0_this ->
# 1093 ""
_fct_f_virtual == 0 ))
# 1099 ""
;
else { 
# 1101 ""
int _au4_i ;
Pname _au4_nn ;

# 1102 ""
for(_au4_nn = _table_get_mem ( _au3_cl -> _classdef_memtbl , _au4_i = 1 ) ;_au4_nn ;_au4_nn = _table_get_mem ( _au3_cl -> _classdef_memtbl , ++ _au4_i ) ) {
# 1102 ""

# 1103 ""
Ptype _au5_t ;

# 1103 ""
_au5_t = _au4_nn -> _expr__O4.__C4_tp ;
if (_au5_t )
# 1105 ""
switch (_au5_t -> _node_base ){ 
# 1106 ""
case 108 : 
# 1107 ""
if (_au4_nn == _au0_n )goto prnt ;
if ((((_au4_nn -> _expr__O6.__C6_n_initializer || (_au4_nn -> _name_n_sto == 31 ))|| (((struct fct *)_au4_nn -> _expr__O4.__C4_tp ))-> _fct_f_inline )|| (((struct fct *)_au4_nn -> _expr__O4.__C4_tp ))-> _fct_f_imeasure )||
# 1108 ""
((((struct fct *)_au4_nn -> _expr__O4.__C4_tp ))-> _fct_f_virtual == 0 ))
# 1112 ""
break ;
goto zaq ;
case 76 : 
# 1115 ""
{ { Plist _au7_gl ;

# 1115 ""
_au7_gl = (((struct gen *)_au5_t ))-> _gen_fct_list ;

# 1115 ""
for(;_au7_gl ;_au7_gl = _au7_gl -> _name_list_l ) { 
# 1116 ""
Pname _au8_nn ;

# 1116 ""
_au8_nn = _au7_gl -> _name_list_f ;
if (_au8_nn == _au0_n )goto prnt ;
if ((((_au8_nn -> _expr__O6.__C6_n_initializer || (_au8_nn -> _name_n_sto == 31 ))|| (((struct fct *)_au8_nn -> _expr__O4.__C4_tp ))-> _fct_f_inline )|| (((struct fct *)_au8_nn -> _expr__O4.__C4_tp ))-> _fct_f_imeasure )||
# 1118 ""
((((struct fct *)_au8_nn -> _expr__O4.__C4_tp ))-> _fct_f_virtual == 0 ))
# 1122 ""
continue ;
goto zaq ;
}
}
}
}
}

# 1128 ""
goto zaq ;
prnt :
# 1130 ""
_classdef_print_all_vtbls ( _au3_cl , _au3_cl ) ;
goto zaq ;
}
}
}
}

# 1135 ""
zaq :
# 1136 ""
if (_au0_this -> _fct_f_result == 0 )make_res ( _au0_this ) ;
if (_au0_this -> _fct_f_result )_au0_this -> _fct_f_result -> _expr__O7.__C7_n_table = _au1_ftbl ;
_type_tsizeof ( _au0_this -> _fct_returns ) ;
;
for(( (_au1_a = _au0_this -> _fct_argtype ), (_au1_ll = 0 )) ;_au1_a ;_au1_a = _au1_ax ) { 
# 1141 ""
_au1_ax = _au1_a -> _name_n_list ;
{ Pname _au2_nn ;
Pname _au2_cn ;

# 1142 ""
_au2_nn = _name_dcl ( _au1_a , _au1_ftbl , (unsigned char )136 ) ;
_au2_cn = _type_is_cl_obj ( _au2_nn -> _expr__O4.__C4_tp ) ;
if (_au2_cn == 0 )_au2_cn = cl_obj_vec ;
if (_au2_cn )(_type_tsizeof ( _au2_cn -> _expr__O4.__C4_tp ) );
_au2_nn -> _name_n_assigned_to = (_au2_nn -> _name_n_used = (_au2_nn -> _name_n_addr_taken = 0 ));
_au2_nn -> _name_n_list = 0 ;
switch (_au2_nn -> _expr__O4.__C4_tp -> _node_base ){ 
# 1149 ""
case 6 : 
# 1150 ""
case 13 : 
# 1151 ""
_name_dcl_print ( _au2_nn , (unsigned char )0 ) ;
# 1151 ""

# 1152 ""
break ;
default : 
# 1154 ""
if (_au1_ll )
# 1155 ""
_au1_ll -> _name_n_list = _au2_nn ;
else 
# 1157 ""
_au0_this -> _fct_f_args = (_au0_this -> _fct_argtype = _au2_nn );
_au1_ll = _au2_nn ;
}
_name__dtor ( _au1_a , 1) ;
}
}

# 1162 ""
if (_au0_this -> _fct_f_result ){ 
# 1163 ""
_au0_this -> _fct_f_args = _au0_this -> _fct_f_result ;
_au0_this -> _fct_f_result -> _name_n_list = _au0_this -> _fct_argtype ;
}
if (_au0_this -> _fct_f_this ){ 
# 1167 ""
_au0_this -> _fct_f_args = _au0_this -> _fct_f_this ;
_au0_this -> _fct_f_this -> _name_n_list = (_au0_this -> _fct_f_result ? _au0_this -> _fct_f_result : _au0_this -> _fct_argtype );
}
if ((_au0_n -> _name_n_oper == 161 )|| (_au0_n -> _name_n_oper == 162 ))vbase_pointers ( _au0_n , cc -> _dcl_context_cot ) ;
if (_au0_n -> _name_n_oper == 161 ){ 
# 1172 ""
const_save = 1 ;
_fct_init_bases ( _au0_this , cc -> _dcl_context_cot , (struct expr *)_au0_this -> _fct_f_init ) ;
}
else if (_au0_this -> _fct_f_init )
# 1176 ""
errorFI_PC__ ( (int )0 , (char *)"unexpectedAL: not aK") ;
_au0_this -> _fct_returns -> _node_permanent = 1 ;
const_save = (_au0_this -> _fct_f_inline && (debug_opt == 0 ));
inline_restr = 0 ;
_block_dcl ( _au0_this -> _fct_body , _au1_ftbl ) ;
_au0_this -> _type_defined |= 01 ;
if ((_au0_this -> _fct_f_inline && inline_restr )&& (_au0_this -> _fct_returns -> _node_base != 38 )){ 
# 1183 ""
_au0_this -> _fct_f_inline = 0 ;
{ char *_au2_s ;

# 1184 ""
_au2_s = ((inline_restr & 32 )? "continue": ((inline_restr & 16 )? "break": ((inline_restr & 8 )? "loop": ((inline_restr & 4 )? "switch": ((inline_restr &
# 1184 ""
2 )? "goto": ((inline_restr & 1 )? "label": ""))))));

# 1191 ""
{ 
# 1201 ""
struct ea _au0__V49 ;

# 1201 ""
struct ea _au0__V50 ;

# 1191 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"\"inline\" ignored, %n contains %s", (struct ea *)( ( (((struct ea *)(& _au0__V49 ))-> _ea__O1.__C1_p = ((char *)_au0_n )),
# 1191 ""
((((struct ea *)(& _au0__V49 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V50 ))-> _ea__O1.__C1_p = ((char *)_au2_s )),
# 1191 ""
((((struct ea *)(& _au0__V50 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_name_simpl ( _au0_n ) ;
_name_dcl_print ( _au0_n , (unsigned char )0 ) ;
} }
}

# 1195 ""
const_save = _au1_const_old ;
if (_au0_this -> _fct_f_inline && (debug_opt == 0 ))isf_list = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long
# 1196 ""
)(sizeof (struct name_list))) ), ( (_au0__Xthis__ctor_name_list -> _name_list_f = _au0_n ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = isf_list ), ((_au0__Xthis__ctor_name_list ))) ) )
# 1196 ""
) ;
bit_offset = _au1_bit_old ;
byte_offset = _au1_byte_old ;
max_align = _au1_max_old ;
( (cc -- )) ;
}
;

# 1202 ""
Pexpr _fct_base_init (_au0_this , _au0_bcl , _au0_i , _au0_ftbl , _au0_offset )
# 472 ""
struct fct *_au0_this ;

# 1202 ""
Pclass _au0_bcl ;

# 1202 ""
Pexpr _au0_i ;

# 1202 ""
Ptable _au0_ftbl ;

# 1202 ""
int _au0_offset ;
{ 
# 1204 ""
Ptype _au1_ty ;
Pexpr _au1_th ;
Pname _au1_ctor ;
Pexpr _au1_ii ;

# 1228 ""
Pname _au1_icn ;

# 1229 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1229 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1204 ""
_au1_ty = _au0_bcl -> _classdef_this_type ;
_au1_th = rptr ( _au1_ty , (struct expr *)_au0_this -> _fct_f_this , _au0_offset ) ;
_au1_ctor = ( _au0_bcl -> _classdef_c_ctor ) ;
_au1_ii = ((_au0_i && (_au0_i -> _node_base == 140 ))? _au0_i -> _expr__O5.__C5_e1 : _au0_i );
if (((_au1_ii && (_au1_ii -> _node_base == 111 ))&& (_au1_ii -> _expr__O5.__C5_e1 -> _node_base == 113 ))&& (_au1_th -> _node_base == 113 ))
# 1211 ""
_au1_th -> _expr__O6.__C6_i2 = _au1_ii ->
# 1211 ""
_expr__O5.__C5_e1 -> _expr__O6.__C6_i2 ;
if (_au1_ctor == 0 ){ 
# 1213 ""
if (_au0_i && (_au0_i -> _node_base != 140 ))_au0_i = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char
# 1213 ""
)140 , _au0_i , (struct expr *)0 ) ;
{ Pexpr _au2_v ;

# 1215 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1214 ""
_au2_v = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 1214 ""
((unsigned char )157 ), _au0_i , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au0_bcl )), ((_au0__Xthis__ctor_texpr )))
# 1214 ""
) ) ;
_au2_v -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au1_th , (struct expr *)0 ) ;
_au2_v = _expr_typ ( _au2_v , _au0_ftbl ) ;
switch (_au2_v -> _node_base ){ 
# 1218 ""
case 111 : 
# 1219 ""
return _au2_v -> _expr__O5.__C5_e1 ;
case 70 : 
# 1221 ""
_au1_th = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor (
# 1221 ""
((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )113 ), ((struct expr *)_au0_this -> _fct_f_this ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr ->
# 1221 ""
_expr__O7.__C7_tp2 = _au1_ty ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
_au2_v = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_v , _au1_th ) ;
return _expr_typ ( _au2_v , _au0_ftbl ) ;
default : 
# 1225 ""
return (struct expr *)0 ;
}
}
}

# 1228 ""
;
if (_au0_i ){ 
# 1230 ""
_au1_ii = _expr_typ ( _au1_ii , _au0_ftbl ) ;
if (((( _au0_bcl -> _classdef_c_itor ) == 0 )&& (_au1_icn = _type_is_cl_obj ( _au1_ii -> _expr__O4.__C4_tp ) ))&& (((((struct classdef *)_au1_icn -> _expr__O4.__C4_tp ))==
# 1231 ""
_au0_bcl )|| _classdef_has_base ( ((struct classdef *)_au1_icn -> _expr__O4.__C4_tp ), _au0_bcl ) ))
# 1233 ""
{ 
# 1234 ""
_au1_th = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( (
# 1234 ""
(_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )113 ), ((struct expr *)_au0_this -> _fct_f_this ), (struct
# 1234 ""
expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au1_ty ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
_au1_th = _expr_contents ( _au1_th ) ;
_au1_th = _expr_typ ( _au1_th , _au0_ftbl ) ;
if ((((struct classdef *)_au1_icn -> _expr__O4.__C4_tp ))!= _au0_bcl ){ 
# 1238 ""
Pptr _au4_r ;

# 1239 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1239 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1238 ""
_au4_r = (struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), (
# 1238 ""
(_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )158 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = (((struct ptr *)_au1_ty ))-> _pvtyp_typ ), ((_au0__Xthis__ctor_ptr ))) ) )
# 1238 ""
) ;
_au1_ii = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 1239 ""
((unsigned char )113 ), _au1_ii , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au4_r )), ((_au0__Xthis__ctor_texpr )))
# 1239 ""
) ) ;
_au1_ii = _expr_typ ( _au1_ii , _au0_ftbl ) ;
}
_au1_ii = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au1_th , _au1_ii ) ;
_au1_ii -> _expr__O4.__C4_tp = _au1_th -> _expr__O4.__C4_tp ;
_au1_ii = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au1_ii , (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), (
# 1244 ""
( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , ((struct expr *)_au0_this -> _fct_f_this ),
# 1244 ""
(struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au1_ty )), ((_au0__Xthis__ctor_cast ))) ) ) )
# 1244 ""
;
_au1_ii -> _expr__O4.__C4_tp = _au1_th -> _expr__O4.__C4_tp ;
return _au1_ii ;
}
if (_au0_i -> _node_base == 140 )_au0_i -> _expr__O5.__C5_e1 = _au1_ii ;
}
return call_ctor ( _au0_ftbl , _au1_th , (struct expr *)_au1_ctor , _au0_i , 44 , vbase_args ( _au0_this , _au1_ctor ) ) ;
}
;

# 1252 ""
Pexpr _fct_mem_init (_au0_this , _au0_mn , _au0_i , _au0_ftbl )
# 472 ""
struct fct *_au0_this ;

# 1252 ""
Pname _au0_mn ;

# 1252 ""
Pexpr _au0_i ;

# 1252 ""
Ptable _au0_ftbl ;
{ 
# 1262 ""
Pname _au1_member ;

# 1264 ""
Pname _au1_cn ;
Pref _au1_tn ;

# 1314 ""
Pptr _au1_pt ;

# 1315 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1254 ""
switch (_au0_mn -> _name_n_stclass ){ 
# 1255 ""
case 31 : 
# 1256 ""
{ 
# 1331 ""
struct ea _au0__V51 ;

# 1256 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"MIr for static%n", (struct ea *)( ( (((struct ea *)(& _au0__V51 ))-> _ea__O1.__C1_p = ((char *)_au0_mn )), ((((struct ea *)(&
# 1256 ""
_au0__V51 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
case 13 : 
# 1259 ""
{ 
# 1331 ""
struct ea _au0__V52 ;

# 1259 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"MIr for enumeration constant%n", (struct ea *)( ( (((struct ea *)(& _au0__V52 ))-> _ea__O1.__C1_p = ((char *)_au0_mn )), ((((struct ea *)(&
# 1259 ""
_au0__V52 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} } }
_au1_member = (((_au0_mn -> _node_base == 25 )&& _au0_mn -> _name__O8.__C8_n_qualifier )? _au0_mn -> _name__O8.__C8_n_qualifier : _au0_mn );
if (_au0_i )_au0_i = _expr_typ ( _au0_i , _au0_ftbl ) ;
_au1_cn = _type_is_cl_obj ( _au1_member -> _expr__O4.__C4_tp ) ;

# 1264 ""
_au1_tn = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1264 ""
((unsigned char )44 ), ((struct expr *)_au0_this -> _fct_f_this ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct
# 1264 ""
expr *)_au1_member )), ((_au0__Xthis__ctor_ref ))) ) ) ;

# 1266 ""
_au1_tn -> _expr__O4.__C4_tp = _au1_member -> _expr__O4.__C4_tp ;
if (_au1_cn ){ 
# 1268 ""
Pclass _au2_mcl ;
Pname _au2_ctor ;
Pname _au2_icn ;

# 1268 ""
_au2_mcl = (((struct classdef *)_au1_cn -> _expr__O4.__C4_tp ));
_au2_ctor = ( _au2_mcl -> _classdef_c_ctor ) ;

# 1271 ""
if (((_au0_i && (( _au2_mcl -> _classdef_c_itor ) == 0 ))&& (_au2_icn = _type_is_cl_obj ( _au0_i -> _expr__O4.__C4_tp ) ))&& ((((struct classdef *)_au2_icn ->
# 1271 ""
_expr__O4.__C4_tp ))== _au2_mcl ))
# 1274 ""
{ 
# 1275 ""
Pexpr _au3_init ;

# 1275 ""
_au3_init = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au1_tn , _au0_i ) ;
_au3_init -> _expr__O4.__C4_tp = _au1_tn -> _expr__O4.__C4_tp ;
_name_assign ( _au1_member ) ;
return _au3_init ;
}
if (_au2_ctor )return call_ctor ( _au0_ftbl , (struct expr *)_au1_tn , (struct expr *)_au2_ctor , _au0_i , 45 , (struct expr *)0 ) ;
{ 
# 1331 ""
struct ea _au0__V53 ;

# 1281 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"Ir forM%nW noK", (struct ea *)( ( (((struct ea *)(& _au0__V53 ))-> _ea__O1.__C1_p = ((char *)_au1_member )), ((((struct ea *)(&
# 1281 ""
_au0__V53 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct expr *)0 ;
} }
if (cl_obj_vec ){ 
# 1285 ""
errorFI_PC__ ( (int )'s' , (char *)"Ir forCM arrayWK") ;
return (struct expr *)0 ;
}
if (_au0_i && (_au0_i -> _node_base == 140 )){ 
# 1289 ""
if (_au0_i -> _expr__O6.__C6_e2 ){ 
# 1331 ""
struct ea _au0__V54 ;

# 1289 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"Ir for%n not a simpleE", (struct ea *)( ( (((struct ea *)(& _au0__V54 ))-> _ea__O1.__C1_p = ((char *)_au1_member )), ((((struct ea *)(&
# 1289 ""
_au0__V54 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_i = _au0_i -> _expr__O5.__C5_e1 ;
}
switch (_au1_member -> _expr__O4.__C4_tp -> _node_base ){ 
# 1293 ""
case 158 : 
# 1294 ""
if (_au0_i == 0 ){ 
# 1295 ""
{ 
# 1331 ""
struct ea _au0__V55 ;

# 1295 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"empty Ir for reference %n", (struct ea *)( ( (((struct ea *)(& _au0__V55 ))-> _ea__O1.__C1_p = ((char *)_au1_member )), ((((struct ea *)(&
# 1295 ""
_au0__V55 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct expr *)0 ;
} }
break ;
case 110 : 
# 1300 ""
case 108 : 
# 1301 ""
case 76 : 
# 1302 ""
{ 
# 1331 ""
struct ea _au0__V56 ;

# 1331 ""
struct ea _au0__V57 ;

# 1302 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"Ir for%n ofT %t", (struct ea *)( ( (((struct ea *)(& _au0__V56 ))-> _ea__O1.__C1_p = ((char *)_au1_member )), ((((struct ea *)(&
# 1302 ""
_au0__V56 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V57 ))-> _ea__O1.__C1_p = ((char *)_au1_member -> _expr__O4.__C4_tp )), ((((struct
# 1302 ""
ea *)(& _au0__V57 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct expr *)0 ;
} }
if (_type_tconst ( _au1_member -> _expr__O4.__C4_tp ) ){ 
# 1306 ""
extern int ignore_const ;
int _au2_save_ignore_const ;

# 1307 ""
_au2_save_ignore_const = ignore_const ;
ignore_const = 1 ;
_au0_i = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au1_tn , _au0_i ) ;
_au0_i = _expr_typ ( _au0_i , _au0_ftbl ) ;
ignore_const = _au2_save_ignore_const ;
return _au0_i ;
}
;
if (_au1_pt = _type_is_ref ( _au1_member -> _expr__O4.__C4_tp ) ){ 
# 1316 ""
switch (_au1_pt -> _pvtyp_typ -> _node_base ){ 
# 1317 ""
case 108 : 
# 1318 ""
case 76 :
# 1318 ""

# 1319 ""
_au0_i = ptr_init ( _au1_pt , _au0_i , _au0_ftbl ) ;
break ;
default : 
# 1322 ""
_au0_i = ref_init ( _au1_pt , _au0_i , _au0_ftbl ) ;
}
_au0_i = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au1_tn , _au0_i ) ;
_au0_i -> _expr__O4.__C4_tp = _au1_tn -> _expr__O4.__C4_tp ;
_name_assign ( _au1_member ) ;
return _au0_i ;
}
_au0_i = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au1_tn , _au0_i ) ;
return _expr_typ ( _au0_i , _au0_ftbl ) ;
}
;

# 1332 ""
extern Pexpr replace_temp (_au0_e , _au0_n )Pexpr _au0_e ;

# 1332 ""
Pexpr _au0_n ;
{ 
# 1334 ""
Pexpr _au1_c ;
Pexpr _au1_ff ;
Pexpr _au1_a ;
Pexpr _au1_tmp ;

# 1334 ""
_au1_c = _au0_e -> _expr__O5.__C5_e1 ;
_au1_ff = _au1_c -> _expr__O5.__C5_e1 ;
_au1_a = _au1_c -> _expr__O6.__C6_e2 ;
_au1_tmp = _au0_e -> _expr__O6.__C6_e2 ;
if (_au1_tmp -> _node_base == 111 )_au1_tmp = _au1_tmp -> _expr__O5.__C5_e1 ;
if (_au1_tmp -> _node_base == 113 )_au1_tmp = _au1_tmp -> _expr__O5.__C5_e1 ;
if ((_au1_tmp -> _node_base == 112 )|| (_au1_tmp -> _node_base == 145 ))_au1_tmp = _au1_tmp -> _expr__O6.__C6_e2 ;
if (_au1_tmp -> _node_base != 85 )return _au0_e ;
_au1_tmp -> _expr__O4.__C4_tp = (struct type *)any_type ;
switch (_au1_ff -> _node_base ){ 
# 1344 ""
case 44 : 
# 1345 ""
if ((_au1_ff -> _expr__O5.__C5_e1 -> _node_base == 145 )&& (_au1_ff -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 == _au1_tmp ))
# 1346 ""
_au1_a =
# 1346 ""
_au1_ff ;
break ;
case 45 : 
# 1349 ""
if ((_au1_ff -> _expr__O5.__C5_e1 -> _node_base == 85 )&& (_au1_ff -> _expr__O5.__C5_e1 == _au1_tmp )){ 
# 1350 ""
_au1_a = _au1_ff ;
_au1_a -> _node_base = 44 ;
}
break ;
}
_au1_a -> _expr__O5.__C5_e1 = _au0_n ;
return _au1_c ;
}
;

# 1358 ""
Pname _classdef_has_ictor (_au0_this )
# 378 ""
struct classdef *_au0_this ;

# 1359 ""
{ 
# 1360 ""
Pname _au1_c ;

# 1362 ""
Pfct _au1_f ;

# 1360 ""
_au1_c = ( _au0_this -> _classdef_c_ctor ) ;
if (_au1_c == 0 )return (struct name *)0 ;
_au1_f = (((struct fct *)_au1_c -> _expr__O4.__C4_tp ));
switch (_au1_f -> _node_base ){ 
# 1364 ""
default : 
# 1365 ""
{ 
# 1384 ""
struct ea _au0__V58 ;

# 1384 ""
struct ea _au0__V59 ;

# 1365 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%s: badK (%k)", (struct ea *)( ( (((struct ea *)(& _au0__V58 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1365 ""
_classdef_string )), ((((struct ea *)(& _au0__V58 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V59 ))-> _ea__O1.__C1_i = ((long
# 1365 ""
)_au1_c -> _expr__O4.__C4_tp -> _node_base )), ((((struct ea *)(& _au0__V59 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 108 : 
# 1367 ""
switch (_au1_f -> _fct_nargs ){ 
# 1368 ""
case 0 : return _au1_c ;
default : if (_au1_f -> _fct_argtype -> _expr__O6.__C6_n_initializer )return _au1_c ;
}
return (struct name *)0 ;
case 76 : 
# 1373 ""
{ { Plist _au3_l ;

# 1373 ""
_au3_l = (((struct gen *)_au1_f ))-> _gen_fct_list ;

# 1373 ""
for(;_au3_l ;_au3_l = _au3_l -> _name_list_l ) { 
# 1374 ""
Pname _au4_n ;

# 1374 ""
_au4_n = _au3_l -> _name_list_f ;
_au1_f = (((struct fct *)_au4_n -> _expr__O4.__C4_tp ));
switch (_au1_f -> _fct_nargs ){ 
# 1377 ""
case 0 : return _au4_n ;
default : if (_au1_f -> _fct_argtype -> _expr__O6.__C6_n_initializer )return _au4_n ;
}
}
return (struct name *)0 ;
}
}
} }
}
;

# 1385 ""
int add_first = 0 ;
Pname _gen_add (_au0_this , _au0_n )
# 484 ""
struct gen *_au0_this ;

# 1386 ""
Pname _au0_n ;
{ 
# 1388 ""
extern int linkage ;
Pfct _au1_f ;
Pname _au1_nx ;

# 1391 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1389 ""
_au1_f = (((struct fct *)_au0_n -> _expr__O4.__C4_tp ));

# 1391 ""
if (_au1_f -> _node_base != 108 ){ 
# 1427 ""
struct ea _au0__V60 ;

# 1391 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n: overloaded nonF", (struct ea *)( ( (((struct ea *)(& _au0__V60 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 1391 ""
_au0__V60 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _gen_fct_list && (_au1_nx = _gen_find ( _au0_this , _au1_f , (unsigned char )1 ) )){ 
# 1393 ""
if ((linkage &&
# 1393 ""
(((struct fct *)_au1_nx -> _expr__O4.__C4_tp ))-> _fct_f_signature )&& ((((struct fct *)_au1_nx -> _expr__O4.__C4_tp ))-> _fct_f_signature [0 ]))
# 1394 ""
{ 
# 1427 ""
struct ea _au0__V61 ;

# 1394 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"inconsistent linkage specifications for%n", (struct ea *)( ( (((struct ea *)(& _au0__V61 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 1394 ""
_au0__V61 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} Nold = 1 ;
}
else { 
# 1398 ""
if (add_first == 0 )
# 1399 ""
if ((linkage == 0 )&& (_au1_f -> _fct_f_signature == 0 ))_fct_sign ( _au1_f ) ;
_au1_nx = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
(*_au1_nx )= (*_au0_n );
_au1_nx -> _name_n_tbl_list = (((struct name *)_au0_n -> _expr__O5.__C5_string ));
_au1_nx -> _node_permanent = 1 ;
Nold = 0 ;
if (_au0_this -> _gen_fct_list ){ 
# 1406 ""
int _au3_clink ;
Plist _au3_gl ;

# 1408 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1406 ""
_au3_clink = ((_au1_f -> _fct_f_signature == 0 )|| ((*_au1_f -> _fct_f_signature )== 0 ));
_au3_gl = _au0_this -> _gen_fct_list ;
for(;;) { 
# 1409 ""
if (_au3_clink && (((((struct fct *)_au3_gl -> _name_list_f -> _expr__O4.__C4_tp ))-> _fct_f_signature == 0 )|| ((*(((struct fct *)_au3_gl -> _name_list_f -> _expr__O4.__C4_tp ))->
# 1409 ""
_fct_f_signature )== 0 )))
# 1411 ""
{ 
# 1412 ""
{ 
# 1427 ""
struct ea _au0__V62 ;

# 1412 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two%ns with c linkage", (struct ea *)( ( (((struct ea *)(& _au0__V62 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 1412 ""
_au0__V62 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_fct_sign ( _au1_f ) ;
} }
if (_au3_gl -> _name_list_l )
# 1416 ""
_au3_gl = _au3_gl -> _name_list_l ;
else 
# 1418 ""
break ;
}
_au3_gl -> _name_list_l = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ),
# 1420 ""
( (_au0__Xthis__ctor_name_list -> _name_list_f = _au1_nx ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = ((struct name_list *)0 )), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
# 1420 ""
}
else 
# 1423 ""
_au0_this -> _gen_fct_list = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list)))
# 1423 ""
), ( (_au0__Xthis__ctor_name_list -> _name_list_f = _au1_nx ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = ((struct name_list *)0 )), ((_au0__Xthis__ctor_name_list ))) ) ) )
# 1423 ""
;
_au1_nx -> _name_n_list = 0 ;
}
return _au1_nx ;
}
;

# 1428 ""
char _fct_sign (_au0_this )
# 472 ""
struct fct *_au0_this ;

# 1429 ""
{ 
# 1430 ""
char _au1_buf [256];
char *_au1_bb ;
int _au1_ll ;

# 1434 ""
char *_au1_p ;

# 1431 ""
_au1_bb = _type_signature ( (struct type *)_au0_this , _au1_buf ) ;
_au1_ll = (_au1_bb - _au1_buf );
if (255 < _au1_ll )errorFI_PC__ ( (int )'i' , (char *)"gen::add():N buffer overflow") ;
_au1_p = (((char *)_new ( (long )((sizeof (char ))* (_au1_ll + 1 ))) ));
strcpy ( _au1_p , (char *)_au1_buf ) ;
_au0_this -> _fct_f_signature = _au1_p ;
}
;

# 1438 ""
Pname _gen_find (_au0_this , _au0_f , _au0_warn )
# 484 ""
struct gen *_au0_this ;

# 1438 ""
Pfct _au0_f ;

# 1438 ""
bit _au0_warn ;
{ 
# 1440 ""
Plist _au1_gl ;

# 1440 ""
for(_au1_gl = _au0_this -> _gen_fct_list ;_au1_gl ;_au1_gl = _au1_gl -> _name_list_l ) { 
# 1441 ""
Pname _au2_n ;

# 1441 ""
_au2_n = _gen_match ( _au0_this , _au1_gl -> _name_list_f , _au0_f , _au0_warn ) ;
if (_au2_n )return _au2_n ;
}
return (struct name *)0 ;
}
;

# 1446 ""
Pname _gen_match (_au0_this , _au0_nx , _au0_f , _au0_warn )
# 484 ""
struct gen *_au0_this ;

# 1446 ""
Pname _au0_nx ;

# 1446 ""
Pfct _au0_f ;

# 1446 ""
bit _au0_warn ;
{ 
# 1448 ""
Pfct _au1_fx ;
Pname _au1_a ;

# 1449 ""
Pname _au1_ax ;
int _au1_op ;

# 1448 ""
_au1_fx = (((struct fct *)_au0_nx -> _expr__O4.__C4_tp ));

# 1450 ""
_au1_op = 0 ;
if (_au0_f -> _fct_nargs_known != _au1_fx -> _fct_nargs_known )return (struct name *)0 ;
if (_au0_f -> _fct_f_const != _au1_fx -> _fct_f_const )return (struct name *)0 ;
if (((_au1_fx -> _fct_nargs != _au0_f -> _fct_nargs )&& (_au1_fx -> _fct_nargs_known == 1 ))&& (_au0_f -> _fct_nargs_known == 1 ))
# 1455 ""
return (struct name *)0 ;
for(( (_au1_ax = _au1_fx -> _fct_argtype ), (_au1_a = _au0_f -> _fct_argtype )) ;_au1_a && _au1_ax ;( (_au1_ax = _au1_ax -> _name_n_list ), (_au1_a = _au1_a ->
# 1456 ""
_name_n_list )) ) { 
# 1457 ""
Ptype _au2_at ;
Ptype _au2_atp ;

# 1457 ""
_au2_at = _au1_ax -> _expr__O4.__C4_tp ;
_au2_atp = _au1_a -> _expr__O4.__C4_tp ;
if (_type_check ( _au2_at , _au2_atp , (unsigned char )76 ) == 0 ){ 
# 1460 ""
continue ;
}
if (_au0_warn == 0 )goto xx ;
if (const_problem ){ 
# 1464 ""
if (_type_is_ptr_or_ref ( _au2_at ) )return (struct name *)0 ;
_au1_op ++ ;
continue ;
}
aaa :
# 1469 ""
switch (_au2_atp -> _node_base ){ 
# 1470 ""
case 97 : 
# 1471 ""
_au2_atp = (((struct basetype *)_au2_atp ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto aaa ;
case 158 : 
# 1474 ""
if (_type_check ( (((struct ptr *)_au2_atp ))-> _pvtyp_typ , _au2_at , (unsigned char )0 ) == 0 ){ 
# 1475 ""
_au1_op ++
# 1475 ""
;
continue ;
}
}
atl :
# 1480 ""
switch (_au2_at -> _node_base ){ 
# 1481 ""
case 97 : 
# 1482 ""
_au2_at = (((struct basetype *)_au2_at ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto atl ;
case 158 : 
# 1485 ""
if (_type_check ( (((struct ptr *)_au2_at ))-> _pvtyp_typ , _au2_atp , (unsigned char )0 ) == 0 ){ 
# 1486 ""
_au1_op ++
# 1486 ""
;
continue ;
}
break ;
}
return (struct name *)0 ;
}
if (_au1_a || _au1_ax )return (struct name *)0 ;
if (_au1_op == 0 ){ 
# 1495 ""
if (_au0_warn && _type_check ( _au1_fx -> _fct_returns , _au0_f -> _fct_returns , (unsigned char )0 ) )
# 1496 ""
{
# 1496 ""

# 1503 ""
struct ea _au0__V63 ;

# 1503 ""
struct ea _au0__V64 ;

# 1503 ""
struct ea _au0__V65 ;

# 1496 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two different return valueTs for%n: %t and %t", (struct ea *)( ( (((struct ea *)(& _au0__V63 ))-> _ea__O1.__C1_p = ((char *)_au0_nx )), ((((struct ea *)(&
# 1496 ""
_au0__V63 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V64 ))-> _ea__O1.__C1_p = ((char *)_au1_fx -> _fct_returns )), ((((struct
# 1496 ""
ea *)(& _au0__V64 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V65 ))-> _ea__O1.__C1_p = ((char *)_au0_f -> _fct_returns )),
# 1496 ""
((((struct ea *)(& _au0__V65 ))))) ) , (struct ea *)ea0 ) ;
} return _au0_nx ;
}
xx :
# 1500 ""
if (_au0_warn && _au1_op )
# 1501 ""
{ 
# 1503 ""
struct ea _au0__V66 ;

# 1503 ""
struct ea _au0__V67 ;

# 1501 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"the overloading mechanism cannot tell a%t from a%t", (struct ea *)( ( (((struct ea *)(& _au0__V66 ))-> _ea__O1.__C1_p = ((char *)_au1_fx )), ((((struct ea *)(&
# 1501 ""
_au0__V66 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V67 ))-> _ea__O1.__C1_p = ((char *)_au0_f )), ((((struct ea *)(&
# 1501 ""
_au0__V67 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} return (struct name *)0 ;
}
;

# 1504 ""
int _name_no_of_names (_au0_this )
# 641 ""
struct name *_au0_this ;

# 1505 ""
{ 
# 1506 ""
register int _au1_i ;
register Pname _au1_n ;

# 1506 ""
_au1_i = 0 ;

# 1508 ""
for(_au1_n = _au0_this ;_au1_n ;_au1_n = _au1_n -> _name_n_list ) _au1_i ++ ;
return _au1_i ;
}
;

# 1511 ""
static Pexpr lvec [20];

# 1511 ""
static Pexpr *lll ;

# 1511 ""
static Pexpr *curr_e ;
static Pexpr list_back = 0 ;
extern char new_list (_au0_lx )Pexpr _au0_lx ;
{ 
# 1515 ""
if (_au0_lx -> _node_base != 124 )errorFI_PC__ ( (int )'i' , (char *)"IrLX") ;
lll = lvec ;
lll ++ ;
(*lll )= _au0_lx -> _expr__O5.__C5_e1 ;
}
;

# 1520 ""
extern Pexpr next_elem ()
# 1521 ""
{ 
# 1522 ""
Pexpr _au1_e ;
Pexpr _au1_lx ;
if (lll == lvec )return (struct expr *)0 ;
_au1_lx = (*lll );
if (list_back ){ 
# 1527 ""
_au1_e = list_back ;
list_back = 0 ;
return _au1_e ;
}
if (_au1_lx == 0 ){ 
# 1532 ""
lll -- ;
return (struct expr *)0 ;
}
switch (_au1_lx -> _node_base ){ 
# 1536 ""
case 140 : 
# 1537 ""
_au1_e = _au1_lx -> _expr__O5.__C5_e1 ;
curr_e = (& _au1_lx -> _expr__O5.__C5_e1 );
(*lll )= _au1_lx -> _expr__O6.__C6_e2 ;
switch (_au1_e -> _node_base ){ 
# 1541 ""
case 124 : 
# 1542 ""
lll ++ ;
(*lll )= _au1_e -> _expr__O5.__C5_e1 ;
return (((struct expr *)1 ));
case 140 : 
# 1546 ""
error ( (char *)"nestedEL") ;
return (struct expr *)0 ;
default : 
# 1549 ""
{ 
# 1550 ""
extern int need_sti ();
if (need_sti ( _au1_e , (struct table *)0 ) )errorFI_PC__ ( (int )'s' , (char *)"generalIr inIrL") ;
return _au1_e ;
}
}
case 150 : 
# 1556 ""
case 86 : 
# 1557 ""
lll -- ;
return (struct expr *)0 ;
default : 
# 1560 ""
{ 
# 1562 ""
struct ea _au0__V68 ;

# 1560 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"IrL %k", (struct ea *)( ( (((struct ea *)(& _au0__V68 ))-> _ea__O1.__C1_i = ((long )_au1_lx ->
# 1560 ""
_node_base )), ((((struct ea *)(& _au0__V68 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;

# 1563 ""
char skip_ilist ()
# 1564 ""
{ 
# 1565 ""
Pexpr _au1_e ;

# 1565 ""
_au1_e = next_elem ( ) ;
_au1_e = next_elem ( ) ;
}
;

# 1568 ""
extern char list_check (_au0_nn , _au0_t , _au0_il )Pname _au0_nn ;

# 1568 ""
Ptype _au0_t ;

# 1568 ""
Pexpr _au0_il ;
{ 
# 1570 ""
Pexpr _au1_e ;
bit _au1_lst ;
int _au1_i ;
Pclass _au1_cl ;
int _au1_tdef ;

# 1760 ""
Pptr _au2_p ;

# 1761 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1571 ""
_au1_lst = 0 ;

# 1574 ""
_au1_tdef = 0 ;
if (_au0_il == (((struct expr *)1 )))
# 1576 ""
_au1_lst = 1 ;
else if (_au0_il )
# 1578 ""
list_back = _au0_il ;
zzz :
# 1580 ""
switch (_au0_t -> _node_base ){ 
# 1581 ""
case 97 : 
# 1582 ""
_au0_t = (((struct basetype *)_au0_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
_au1_tdef = 1 ;
goto zzz ;
case 110 : 
# 1586 ""
{ Pvec _au3_v ;
Ptype _au3_vt ;

# 1627 ""
Pptr _au7_p ;

# 1628 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1586 ""
_au3_v = (((struct vec *)_au0_t ));
_au3_vt = _au3_v -> _pvtyp_typ ;
if (_au3_v -> _vec_size ){ 
# 1589 ""
if (_au3_v -> _pvtyp_typ -> _node_base == 5 ){ 
# 1590 ""
_au1_e = next_elem ( ) ;
if (_au1_e -> _node_base == 81 ){ 
# 1592 ""
int _au6_isz ;

# 1592 ""
_au6_isz = (((struct vec *)_au1_e -> _expr__O4.__C4_tp ))-> _vec_size ;
if (_au3_v -> _vec_size < _au6_isz ){ 
# 1769 ""
struct ea _au0__V69 ;

# 1769 ""
struct ea _au0__V70 ;

# 1769 ""
struct ea _au0__V71 ;

# 1593 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"Ir too long (%d characters) for%n[%d]", (struct ea *)( ( (((struct ea *)(& _au0__V69 ))-> _ea__O1.__C1_i = ((long )_au6_isz )), ((((struct ea *)(&
# 1593 ""
_au0__V69 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V70 ))-> _ea__O1.__C1_p = ((char *)_au0_nn )), ((((struct ea *)(&
# 1593 ""
_au0__V70 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V71 ))-> _ea__O1.__C1_i = ((long )_au3_v -> _vec_size )), ((((struct
# 1593 ""
ea *)(& _au0__V71 ))))) ) , (struct ea *)ea0 ) ;
} break ;
}
else 
# 1597 ""
list_back = _au1_e ;
}
for(_au1_i = 0 ;_au1_i < _au3_v -> _vec_size ;_au1_i ++ ) { 
# 1600 ""
ee :
# 1601 ""
_au1_e = next_elem ( ) ;
if (_au1_e == 0 )goto xsw ;
vtz :
# 1604 ""
switch (_au3_vt -> _node_base ){ 
# 1605 ""
case 97 : 
# 1606 ""
_au3_vt = (((struct basetype *)_au3_vt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto vtz ;
case 110 : 
# 1609 ""
case 119 : 
# 1610 ""
list_check ( _au0_nn , _au3_vt , _au1_e ) ;
break ;
case 125 : 
# 1613 ""
if (((((struct ptr *)_au3_vt ))-> _ptr_memof && ((((struct ptr *)_au3_vt ))-> _pvtyp_typ -> _node_base == 108 ))&& (_au1_e == (((struct expr *)1 ))))
# 1615 ""
{
# 1615 ""

# 1616 ""
skip_ilist ( ) ;
break ;
}
default : 
# 1620 ""
{ 
# 1621 ""
if (_au1_e == (((struct expr *)1 ))){ 
# 1622 ""
error ( (char *)"unexpectedIrL") ;
goto ee ;
}
if (_type_check ( _au3_vt , _au1_e -> _expr__O4.__C4_tp , (unsigned char )70 ) )
# 1626 ""
{ 
# 1769 ""
struct ea _au0__V72 ;

# 1769 ""
struct ea _au0__V73 ;

# 1769 ""
struct ea _au0__V74 ;

# 1626 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIrT for%n:%t (%tX)", (struct ea *)( ( (((struct ea *)(& _au0__V72 ))-> _ea__O1.__C1_p = ((char *)_au0_nn )), ((((struct ea *)(&
# 1626 ""
_au0__V72 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V73 ))-> _ea__O1.__C1_p = ((char *)_au1_e -> _expr__O4.__C4_tp )), ((((struct
# 1626 ""
ea *)(& _au0__V73 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V74 ))-> _ea__O1.__C1_p = ((char *)_au3_vt )), ((((struct
# 1626 ""
ea *)(& _au0__V74 ))))) ) , (struct ea *)ea0 ) ;
} ;
if (((_type_check ( _au3_vt , _au1_e -> _expr__O4.__C4_tp , (unsigned char )0 ) && (_au7_p = _type_is_ptr ( _au3_vt ) ))&& ((((struct
# 1628 ""
type *)_au7_p ))!= (struct type *)zero_type ))&& (_au7_p -> _pvtyp_typ != (struct type *)char_type ))
# 1632 ""
(*curr_e )= (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast =
# 1632 ""
0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au1_e , (struct expr *)0 ) )) ,
# 1632 ""
( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au3_vt )), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
}
}
if (_au1_lst && (_au1_e = next_elem ( ) ))error ( (char *)"end ofIrLX after array") ;
xsw :;
}
else { 
# 1640 ""
_au1_i = 0 ;
(_type_tsizeof ( _au3_v -> _pvtyp_typ ) );
xx :
# 1643 ""
while (_au1_e = next_elem ( ) ){ 
# 1644 ""
_au1_i ++ ;
vtzz :
# 1646 ""
switch (_au3_vt -> _node_base ){ 
# 1647 ""
case 97 : 
# 1648 ""
_au3_vt = (((struct basetype *)_au3_vt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto vtzz ;
case 110 : 
# 1651 ""
case 119 : 
# 1652 ""
list_check ( _au0_nn , _au3_vt , _au1_e ) ;
break ;
case 125 : 
# 1655 ""
if (((((struct ptr *)_au3_vt ))-> _ptr_memof && ((((struct ptr *)_au3_vt ))-> _pvtyp_typ -> _node_base == 108 ))&& (_au1_e == (((struct expr *)1 ))))
# 1657 ""
{
# 1657 ""

# 1658 ""
skip_ilist ( ) ;
break ;
}
default : 
# 1662 ""
{ if (_au1_e == (((struct expr *)1 ))){ 
# 1663 ""
error ( (char *)"unexpectedIrL") ;
goto xx ;
}
if (_type_check ( _au3_vt , _au1_e -> _expr__O4.__C4_tp , (unsigned char )70 ) )
# 1667 ""
{ 
# 1769 ""
struct ea _au0__V75 ;

# 1769 ""
struct ea _au0__V76 ;

# 1769 ""
struct ea _au0__V77 ;

# 1667 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIrT for%n:%t (%tX)", (struct ea *)( ( (((struct ea *)(& _au0__V75 ))-> _ea__O1.__C1_p = ((char *)_au0_nn )), ((((struct ea *)(&
# 1667 ""
_au0__V75 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V76 ))-> _ea__O1.__C1_p = ((char *)_au1_e -> _expr__O4.__C4_tp )), ((((struct
# 1667 ""
ea *)(& _au0__V76 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V77 ))-> _ea__O1.__C1_p = ((char *)_au3_vt )), ((((struct
# 1667 ""
ea *)(& _au0__V77 ))))) ) , (struct ea *)ea0 ) ;
} { Pptr _au7_p ;

# 1669 ""
struct cast *_au0__Xthis__ctor_cast ;
if (((_type_check ( _au3_vt , _au1_e -> _expr__O4.__C4_tp , (unsigned char )0 ) && (_au7_p = _type_is_ptr ( _au3_vt ) ))&& ((((struct
# 1669 ""
type *)_au7_p ))!= (struct type *)zero_type ))&& (_au7_p -> _pvtyp_typ != (struct type *)char_type ))
# 1673 ""
(*curr_e )= (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast =
# 1673 ""
0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au1_e , (struct expr *)0 ) )) ,
# 1673 ""
( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au3_vt )), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
}
}
}

# 1677 ""
if (_au1_tdef == 0 )_au3_v -> _vec_size = _au1_i ;
}
break ;
}
case 6 : 
# 1682 ""
_au1_cl = (((struct classdef *)_au0_t ));
goto ccc ;
case 119 : 
# 1685 ""
_au1_cl = (((struct classdef *)(((struct basetype *)_au0_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
ccc :
# 1687 ""
if (_au1_cl -> _type_defined == 0 ){ 
# 1688 ""
lll = lvec ;
return ;
}
if (_au1_cl -> _classdef_c_body == 1 )_classdef_dcl_print ( _au1_cl , (struct name *)0 ) ;
{ Ptable _au3_tbl ;
Pname _au3_m ;

# 1692 ""
_au3_tbl = _au1_cl -> _classdef_memtbl ;

# 1694 ""
if (_au1_cl -> _classdef_baselist ){ 
# 1695 ""
if (_au1_cl -> _classdef_baselist -> _basecl_next )error ( (char *)"IrL forO ofC with multipleBCs") ;
list_check ( _au0_nn , (struct type *)_au1_cl -> _classdef_baselist -> _basecl_bclass , (struct expr *)0 ) ;
}
for(_au3_m = _table_get_mem ( _au3_tbl , _au1_i = 1 ) ;_au3_m ;_au3_m = _table_get_mem ( _au3_tbl , ++ _au1_i ) ) { 
# 1699 ""
Ptype _au4_mt ;

# 1737 ""
Pptr _au6_p ;

# 1738 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1699 ""
_au4_mt = _au3_m -> _expr__O4.__C4_tp ;
switch (_au4_mt -> _node_base ){ 
# 1701 ""
case 108 : 
# 1702 ""
case 76 : 
# 1703 ""
case 6 : 
# 1704 ""
case 13 : 
# 1705 ""
continue ;
}
if (_au3_m -> _name_n_stclass == 31 )continue ;
dd :
# 1709 ""
_au1_e = next_elem ( ) ;
if (_au1_e == 0 )return ;
mtz :
# 1712 ""
switch (_au4_mt -> _node_base ){ 
# 1713 ""
case 97 : 
# 1714 ""
_au4_mt = (((struct basetype *)_au4_mt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto mtz ;
case 6 : 
# 1717 ""
case 13 : 
# 1718 ""
break ;
case 110 : 
# 1720 ""
case 119 : 
# 1721 ""
list_check ( _au0_nn , _au3_m -> _expr__O4.__C4_tp , _au1_e ) ;
break ;
case 125 : 
# 1724 ""
if (((((struct ptr *)_au4_mt ))-> _ptr_memof && ((((struct ptr *)_au4_mt ))-> _pvtyp_typ -> _node_base == 108 ))&& (_au1_e == (((struct expr *)1 ))))
# 1726 ""
{
# 1726 ""

# 1727 ""
skip_ilist ( ) ;
break ;
}
default : 
# 1731 ""
{ if (_au1_e == (((struct expr *)1 ))){ 
# 1732 ""
error ( (char *)"unexpectedIrL") ;
goto dd ;
}
if (_type_check ( _au4_mt , _au1_e -> _expr__O4.__C4_tp , (unsigned char )70 ) )
# 1736 ""
{ 
# 1769 ""
struct ea _au0__V78 ;

# 1769 ""
struct ea _au0__V79 ;

# 1769 ""
struct ea _au0__V80 ;

# 1736 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIrT for%n:%t (%tX)", (struct ea *)( ( (((struct ea *)(& _au0__V78 ))-> _ea__O1.__C1_p = ((char *)_au3_m )), ((((struct ea *)(&
# 1736 ""
_au0__V78 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V79 ))-> _ea__O1.__C1_p = ((char *)_au1_e -> _expr__O4.__C4_tp )), ((((struct
# 1736 ""
ea *)(& _au0__V79 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V80 ))-> _ea__O1.__C1_p = ((char *)_au3_m -> _expr__O4.__C4_tp )),
# 1736 ""
((((struct ea *)(& _au0__V80 ))))) ) , (struct ea *)ea0 ) ;
} ;
if (((_type_check ( _au4_mt , _au1_e -> _expr__O4.__C4_tp , (unsigned char )0 ) && (_au6_p = _type_is_ptr ( _au4_mt ) ))&& ((((struct
# 1738 ""
type *)_au6_p ))!= (struct type *)zero_type ))&& (_au6_p -> _pvtyp_typ != (struct type *)char_type ))
# 1742 ""
(*curr_e )= (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast =
# 1742 ""
0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au1_e , (struct expr *)0 ) )) ,
# 1742 ""
( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au4_mt )), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
}
}
if (_au1_lst && (_au1_e = next_elem ( ) ))error ( (char *)"end ofIrLX afterCO") ;
break ;
}
default : 
# 1750 ""
_au1_e = next_elem ( ) ;
if (_au1_e == 0 ){ 
# 1752 ""
error ( (char *)"noIr forO") ;
break ;
}
if (_au1_e == (((struct expr *)1 ))){ 
# 1756 ""
error ( (char *)"unexpectedIrL") ;
break ;
}
if (_type_check ( _au0_t , _au1_e -> _expr__O4.__C4_tp , (unsigned char )70 ) ){ 
# 1769 ""
struct ea _au0__V81 ;

# 1769 ""
struct ea _au0__V82 ;

# 1769 ""
struct ea _au0__V83 ;

# 1759 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIrT for%n:%t (%tX)", (struct ea *)( ( (((struct ea *)(& _au0__V81 ))-> _ea__O1.__C1_p = ((char *)_au0_nn )), ((((struct ea *)(&
# 1759 ""
_au0__V81 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V82 ))-> _ea__O1.__C1_p = ((char *)_au1_e -> _expr__O4.__C4_tp )), ((((struct
# 1759 ""
ea *)(& _au0__V82 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V83 ))-> _ea__O1.__C1_p = ((char *)_au0_t )), ((((struct
# 1759 ""
ea *)(& _au0__V83 ))))) ) , (struct ea *)ea0 ) ;
} ;
if (((_type_check ( _au0_t , _au1_e -> _expr__O4.__C4_tp , (unsigned char )0 ) && (_au2_p = _type_is_ptr ( _au0_t ) ))&& ((((struct
# 1761 ""
type *)_au2_p ))!= (struct type *)zero_type ))&& (_au2_p -> _pvtyp_typ != (struct type *)char_type ))
# 1765 ""
(*curr_e )= (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast =
# 1765 ""
0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au1_e , (struct expr *)0 ) )) ,
# 1765 ""
( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au0_t )), ((_au0__Xthis__ctor_cast ))) ) ) ;
if (_au1_lst && (_au1_e = next_elem ( ) ))error ( (char *)"end ofIrLX afterO") ;
break ;
}
}
;

# 1770 ""
Pname dclass (_au0_n , _au0_tbl )Pname _au0_n ;

# 1770 ""
Ptable _au0_tbl ;
{ 
# 1772 ""
Pclass _au1_cl ;
Pbase _au1_bt ;
Pname _au1_bn ;
TOK _au1_t ;
Pname _au1_nx ;

# 1776 ""
_au1_nx = _table_look ( ktbl , _au0_n -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if ((_au1_nx == 0 )|| _au0_n -> _name_lex_level ){ 
# 1778 ""
int _au2_tn ;

# 1778 ""
_au2_tn = 0 ;
_au1_t = (_au0_n -> _name_lex_level ? 183 : 159 );
for(_au1_nx = _table_look ( ktbl , _au0_n -> _expr__O5.__C5_string , _au1_t ) ;_au1_nx ;_au1_nx = _au1_nx -> _name_n_tbl_list ) { 
# 1781 ""
if (_au1_nx -> _node_n_key != _au1_t )continue
# 1781 ""
;
if (_au1_nx -> _name_lex_level != _au0_n -> _name_lex_level )continue ;
if (_au1_nx -> _expr__O4.__C4_tp -> _node_base != 119 ){ 
# 1784 ""
_au2_tn = 1 ;
continue ;
}
_au1_bt = (((struct basetype *)_au1_nx -> _expr__O4.__C4_tp ));
_au1_bn = _au1_bt -> _basetype_b_name ;
_au1_cl = (((struct classdef *)_au1_bn -> _expr__O4.__C4_tp ));
if (_au1_cl == 0 )continue ;
if (_au0_n -> _name_lex_level && ((_au1_cl -> _classdef_lcl == 0 )|| strcmp ( (char *)_au1_cl -> _classdef_lcl , (char *)(((struct classdef *)_au0_n -> _expr__O4.__C4_tp ))->
# 1791 ""
_classdef_lcl ) ))
# 1792 ""
continue ;
goto bbb ;
}
if (_au2_tn )
# 1796 ""
{ 
# 1824 ""
struct ea _au0__V84 ;

# 1796 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n redefined using typedef", (struct ea *)( ( (((struct ea *)(& _au0__V84 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 1796 ""
_au0__V84 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1798 ""
{ 
# 1824 ""
struct ea _au0__V85 ;

# 1798 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%n is not aCN", (struct ea *)( ( (((struct ea *)(& _au0__V85 ))-> _ea__O1.__C1_p = ((char *)_au0_n )),
# 1798 ""
((((struct ea *)(& _au0__V85 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else { 
# 1801 ""
_au1_bt = (((struct basetype *)_au1_nx -> _expr__O4.__C4_tp ));
if (_au1_bt -> _node_base != 119 ){ 
# 1803 ""
{ 
# 1824 ""
struct ea _au0__V86 ;

# 1803 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n redefined using typedef", (struct ea *)( ( (((struct ea *)(& _au0__V86 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 1803 ""
_au0__V86 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
{ Pname _au3_tn ;

# 1804 ""
_au3_tn = _table_look ( ktbl , _au0_n -> _expr__O5.__C5_string , (unsigned char )159 ) ;
if (_au3_tn -> _expr__O4.__C4_tp -> _node_base == 119 )
# 1806 ""
_au1_bt = (((struct basetype *)_au3_tn -> _expr__O4.__C4_tp ));
else { 
# 1824 ""
struct ea _au0__V87 ;

# 1807 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%n is not a CN", (struct ea *)( ( (((struct ea *)(& _au0__V87 ))-> _ea__O1.__C1_p = ((char *)_au0_n )),
# 1807 ""
((((struct ea *)(& _au0__V87 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
} }

# 1809 ""
_au1_bn = _au1_bt -> _basetype_b_name ;
}
bbb :
# 1812 ""
{ Pname _au1_ln ;

# 1812 ""
_au1_ln = _table_look ( _au0_tbl , _au1_bn -> _expr__O5.__C5_string , (unsigned char )0 ) ;
_au1_bn -> _name_where = _au1_nx -> _name_where ;
{ Pname _au1_bnn ;

# 1814 ""
_au1_bnn = _table_insert ( _au0_tbl , _au1_bn , (unsigned char )6 ) ;
_au1_cl = (((struct classdef *)_au1_bn -> _expr__O4.__C4_tp ));
if (_au1_cl -> _type_defined & 3)
# 1817 ""
{ 
# 1824 ""
struct ea _au0__V88 ;

# 1817 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"C%n defined twice", (struct ea *)( ( (((struct ea *)(& _au0__V88 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 1817 ""
_au0__V88 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 1819 ""
if (_au1_bn -> _name_n_scope == 136 )_au1_bn -> _name_n_scope = 139 ;
_classdef_dcl ( _au1_cl , _au1_bn , _au0_tbl ) ;
}
_au0_n -> _expr__O4.__C4_tp = (struct type *)_au1_cl ;
return _au1_bnn ;
}
}
}
;

# 1825 ""
Pname denum (_au0_n , _au0_tbl )Pname _au0_n ;

# 1825 ""
Ptable _au0_tbl ;
{ 
# 1827 ""
Pname _au1_nx ;

# 1829 ""
Pbase _au1_bt ;
Pname _au1_bn ;
Pname _au1_bnn ;
Penum _au1_en ;

# 1827 ""
_au1_nx = _table_look ( ktbl , _au0_n -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au1_nx == 0 )_au1_nx = _table_look ( ktbl , _au0_n -> _expr__O5.__C5_string , (unsigned char )159 ) ;
_au1_bt = (((struct basetype *)_au1_nx -> _expr__O4.__C4_tp ));

# 1829 ""
_au1_bn = _au1_bt -> _basetype_b_name ;

# 1829 ""
_au1_bnn = _table_insert ( _au0_tbl , _au1_bn , (unsigned char )6 ) ;

# 1829 ""
_au1_en = (((struct enumdef *)_au1_bn -> _expr__O4.__C4_tp ));

# 1833 ""
if (_au1_en -> _type_defined & 3)
# 1834 ""
{ 
# 1841 ""
struct ea _au0__V89 ;

# 1834 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"enum%n defined twice", (struct ea *)( ( (((struct ea *)(& _au0__V89 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 1834 ""
_au0__V89 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 1836 ""
if (_au1_bn -> _name_n_scope == 136 )_au1_bn -> _name_n_scope = 139 ;
_enumdef_dcl ( _au1_en , _au1_bn , _au0_tbl ) ;
}
_au0_n -> _expr__O4.__C4_tp = (struct type *)_au1_en ;
return _au1_bnn ;
}
;

# 1842 ""
char dargs (_au0__A90 , _au0_f , _au0_tbl )Pname _au0__A90 ;

# 1842 ""
Pfct _au0_f ;

# 1842 ""
Ptable _au0_tbl ;
{ 
# 1844 ""
int _au1_oo ;

# 1846 ""
Pname _au1_a ;

# 1844 ""
_au1_oo = const_save ;
const_save = 1 ;
for(_au1_a = _au0_f -> _fct_argtype ;_au1_a ;_au1_a = _au1_a -> _name_n_list ) { 
# 1847 ""
Pexpr _au2_init ;

# 1853 ""
Pname _au2_cln ;

# 1848 ""
if (_au1_a -> _expr__O4.__C4_tp == 0 ){ 
# 1849 ""
error ( (char *)"A has noT") ;
_au1_a -> _expr__O4.__C4_tp = (struct type *)any_type ;
continue ;
}
_au2_cln = _type_is_cl_obj ( _au1_a -> _expr__O4.__C4_tp ) ;
if (_au2_cln && ( (((struct classdef *)_au2_cln -> _expr__O4.__C4_tp ))-> _classdef_c_itor ) )
# 1855 ""
_au1_a -> _name_n_xref = 1 ;
else { 
# 1857 ""
Ptype _au3_t ;

# 1858 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1857 ""
_au3_t = _au1_a -> _expr__O4.__C4_tp ;
while (_au3_t -> _node_base == 97 )_au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au3_t -> _node_base == 108 )_au1_a -> _expr__O4.__C4_tp = (struct type *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long
# 1859 ""
)(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au1_a -> _expr__O4.__C4_tp ),
# 1859 ""
((_au0__Xthis__ctor_ptr ))) ) ) ) ;
}
if (_au2_init = _au1_a -> _expr__O6.__C6_n_initializer ){ 
# 1862 ""
Pptr _au3_pt ;
if (_au2_init == dummy ){ 
# 1864 ""
error ( (char *)"emptyIr") ;
_au1_a -> _expr__O6.__C6_n_initializer = 0 ;
continue ;
}
if (_au2_cln ){ 
# 1869 ""
if (_au2_init -> _node_base == 157 ){ 
# 1870 ""
switch (_au2_init -> _expr__O7.__C7_tp2 -> _node_base ){ 
# 1871 ""
case 6 : 
# 1872 ""
if ((((struct
# 1872 ""
classdef *)_au2_init -> _expr__O7.__C7_tp2 ))!= (((struct classdef *)_au2_cln -> _expr__O4.__C4_tp )))goto inin2 ;
break ;
default : 
# 1875 ""
{ Pname _au6_n2 ;

# 1875 ""
_au6_n2 = _type_is_cl_obj ( _au2_init -> _expr__O7.__C7_tp2 ) ;
if ((_au6_n2 == 0 )|| ((((struct classdef *)_au6_n2 -> _expr__O4.__C4_tp ))!= (((struct classdef *)_au2_cln -> _expr__O4.__C4_tp ))))goto inin2 ;
}
}

# 1878 ""
_au1_a -> _expr__O6.__C6_n_initializer = (_au2_init = 0 );
errorFI_PC__ ( (int )'s' , (char *)"K as defaultA") ;
}
else { 
# 1882 ""
inin2 :
# 1883 ""
if (_au2_init -> _node_base == 124 )error ( (char *)"list as AIr") ;
{ Pexpr _au5_i ;

# 1884 ""
_au5_i = _expr_typ ( _au2_init , _au0_tbl ) ;
_au2_init = class_init ( (struct expr *)_au1_a , _au1_a -> _expr__O4.__C4_tp , _au5_i , _au0_tbl ) ;
if ((_au5_i != _au2_init )&& (_au2_init -> _node_base == 111 )){ 
# 1887 ""
errorFI_PC__ ( (int )'s' , (char *)"K needed forAIr") ;
_au2_init = 0 ;
}
else { 
# 1891 ""
extern char dosimpl ();
dosimpl ( _au2_init , cc -> _dcl_context_nof ) ;
_au2_init -> _node_permanent = 2 ;
}
_au1_a -> _expr__O6.__C6_n_initializer = _au2_init ;
}
}
}
else 
# 1898 ""
if (_au3_pt = _type_is_ref ( _au1_a -> _expr__O4.__C4_tp ) ){ 
# 1899 ""
extern int ref_initializer ;
ref_initializer ++ ;
_au2_init = _expr_typ ( _au2_init , _au0_tbl ) ;
ref_initializer -- ;
{ int _au4_tcount ;

# 1903 ""
_au4_tcount = stcount ;
_au2_init = ref_init ( _au3_pt , _au2_init , _au0_tbl ) ;
if (_au4_tcount != stcount ){ 
# 1906 ""
errorFI_PC__ ( (int )'s' , (char *)"needs temporaryV to evaluateAIr") ;
_au2_init = 0 ;
}
else { 
# 1910 ""
extern char dosimpl ();
dosimpl ( _au2_init , cc -> _dcl_context_nof ) ;
_au2_init -> _node_permanent = 2 ;
}
_au1_a -> _expr__O6.__C6_n_initializer = _au2_init ;
}
}
else 
# 1916 ""
{ 
# 1917 ""
Pptr _au4_p ;

# 1917 ""
_au4_p = _type_is_ptr ( _au1_a -> _expr__O4.__C4_tp ) ;
_au2_init = _expr_typ ( _au2_init , _au0_tbl ) ;
if (_au4_p )_au2_init = ptr_init ( _au4_p , _au2_init , _au0_tbl ) ;
if (_type_check ( _au1_a -> _expr__O4.__C4_tp , _au2_init -> _expr__O4.__C4_tp , (unsigned char )136 ) ){ 
# 1921 ""
int _au5_i ;

# 1921 ""
_au5_i = can_coerce ( _au1_a -> _expr__O4.__C4_tp , _au2_init -> _expr__O4.__C4_tp ) ;
switch (_au5_i ){ 
# 1923 ""
case 1 : 
# 1924 ""
if (Ncoerce ){ 
# 1925 ""
Pname _au7_cn ;

# 1925 ""
Pname _au7_xx ;
Pref _au7_r ;

# 1927 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1925 ""
_au7_cn = _type_is_cl_obj ( _au2_init -> _expr__O4.__C4_tp ) ;

# 1925 ""
_au7_xx = (struct name *)_name__ctor ( (struct name *)0 , Ncoerce -> _expr__O5.__C5_string ) ;
_au7_r = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1926 ""
((unsigned char )45 ), _au2_init , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au7_xx )), ((_au0__Xthis__ctor_ref )))
# 1926 ""
) ) ;
_au2_init = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , (struct expr *)_au7_r , (struct expr *)0 ) ;
_au2_init = _expr_typ ( _au2_init , _au0_tbl ) ;
}
break ;
default : 
# 1932 ""
{ 
# 1955 ""
struct ea _au0__V91 ;

# 1932 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%d possible conversions for defaultA", (struct ea *)( ( (((struct ea *)(& _au0__V91 ))-> _ea__O1.__C1_i = ((long )_au5_i )), ((((struct ea *)(&
# 1932 ""
_au0__V91 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 0 : 
# 1934 ""
{ 
# 1955 ""
struct ea _au0__V92 ;

# 1955 ""
struct ea _au0__V93 ;

# 1934 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIrT%t forA%n", (struct ea *)( ( (((struct ea *)(& _au0__V92 ))-> _ea__O1.__C1_p = ((char *)_au2_init -> _expr__O4.__C4_tp )), ((((struct
# 1934 ""
ea *)(& _au0__V92 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V93 ))-> _ea__O1.__C1_p = ((char *)_au1_a )), ((((struct
# 1934 ""
ea *)(& _au0__V93 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
if (_au2_init && (_au2_init -> _node_permanent == 0 ))_expr_del ( _au2_init ) ;
_au1_a -> _expr__O6.__C6_n_initializer = (_au2_init = 0 );
} } }
}
if (_au2_init ){ 
# 1940 ""
extern char dosimpl ();
dosimpl ( _au2_init , cc -> _dcl_context_nof ) ;
_au2_init -> _node_permanent = 2 ;
_au1_a -> _expr__O6.__C6_n_initializer = _au2_init ;
Neval = 0 ;
{ long _au5_i ;

# 1945 ""
_au5_i = _expr_eval ( _au2_init ) ;
if (Neval == 0 ){ 
# 1947 ""
_au1_a -> _name_n_evaluated = 1 ;
_au1_a -> _name_n_val = _au5_i ;
}
}
}
}
}
}

# 1954 ""
const_save = _au1_oo ;
}
;

# 1956 ""
char merge_init (_au0_nn , _au0_f , _au0_nf )Pname _au0_nn ;

# 1956 ""
Pfct _au0_f ;

# 1956 ""
Pfct _au0_nf ;
{ 
# 1958 ""
Pname _au1_a1 ;
Pname _au1_a2 ;

# 1958 ""
_au1_a1 = _au0_f -> _fct_argtype ;
_au1_a2 = _au0_nf -> _fct_argtype ;
for(;_au1_a1 ;( (_au1_a1 = _au1_a1 -> _name_n_list ), (_au1_a2 = _au1_a2 -> _name_n_list )) ) { 
# 1961 ""
int _au2_i1 ;
int _au2_i2 ;

# 1961 ""
_au2_i1 = (_au1_a1 -> _expr__O6.__C6_n_initializer || _au1_a1 -> _name_n_evaluated );
_au2_i2 = (_au1_a2 -> _expr__O6.__C6_n_initializer || _au1_a2 -> _name_n_evaluated );
if (_au2_i1 && _au2_i2 ){ 
# 1975 ""
struct ea _au0__V94 ;

# 1975 ""
struct ea _au0__V95 ;

# 1963 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au1_a1 -> _name_where , (char *)"twoIrs for%nA%n", (struct ea *)( ( (((struct ea *)(& _au0__V94 ))-> _ea__O1.__C1_p = ((char
# 1963 ""
*)_au0_nn )), ((((struct ea *)(& _au0__V94 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V95 ))-> _ea__O1.__C1_p = ((char
# 1963 ""
*)_au1_a1 )), ((((struct ea *)(& _au0__V95 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au2_i1 ){ 
# 1965 ""
_au1_a2 -> _expr__O6.__C6_n_initializer = _au1_a1 -> _expr__O6.__C6_n_initializer ;
_au1_a2 -> _name_n_evaluated = _au1_a1 -> _name_n_evaluated ;
_au1_a2 -> _name_n_val = _au1_a1 -> _name_n_val ;
}
if (_au2_i2 ){ 
# 1970 ""
_au1_a1 -> _expr__O6.__C6_n_initializer = _au1_a2 -> _expr__O6.__C6_n_initializer ;
_au1_a1 -> _name_n_evaluated = _au1_a2 -> _name_n_evaluated ;
_au1_a1 -> _name_n_val = _au1_a2 -> _name_n_val ;
}
}
}
;

# 1976 ""
extern Pexpr try_to_coerce (_au0_rt , _au0_e , _au0_s , _au0_tbl )Ptype _au0_rt ;

# 1976 ""
Pexpr _au0_e ;

# 1976 ""
char *_au0_s ;

# 1976 ""
Ptable _au0_tbl ;
{ 
# 1978 ""
int _au1_i ;
Pname _au1_cn ;
if (((_au1_cn = _type_is_cl_obj ( _au0_e -> _expr__O4.__C4_tp ) )&& (_au1_i = can_coerce ( _au0_rt , _au0_e -> _expr__O4.__C4_tp ) ))&& Ncoerce ){ 
# 1981 ""
if
# 1981 ""
(1 < _au1_i ){ 
# 1990 ""
struct ea _au0__V96 ;

# 1990 ""
struct ea _au0__V97 ;

# 1981 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%d possible conversions for %s", (struct ea *)( ( (((struct ea *)(& _au0__V96 ))-> _ea__O1.__C1_i = ((long )_au1_i )), ((((struct ea *)(&
# 1981 ""
_au0__V96 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V97 ))-> _ea__O1.__C1_p = ((char *)_au0_s )), ((((struct ea *)(&
# 1981 ""
_au0__V97 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} { Pclass _au2_cl ;
Pname _au2_xx ;
Pref _au2_r ;
Pexpr _au2_c ;

# 1986 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1982 ""
_au2_cl = (((struct classdef *)_au1_cn -> _expr__O4.__C4_tp ));
_au2_xx = (struct name *)_name__ctor ( (struct name *)0 , Ncoerce -> _expr__O5.__C5_string ) ;
_au2_r = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1984 ""
((unsigned char )45 ), _au0_e , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au2_xx )), ((_au0__Xthis__ctor_ref )))
# 1984 ""
) ) ;
_au2_c = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , (struct expr *)_au2_r , (struct expr *)0 ) ;
_au2_c = _expr_typ ( _au2_c , _au0_tbl ) ;
return _au2_c ;
}
}

# 1989 ""
return (struct expr *)0 ;
}
;

# 1991 ""
int in_class_dcl = 0 ;
Pname _name_dofct (_au0_this , _au0_tbl , _au0_scope )
# 641 ""
struct name *_au0_this ;

# 1992 ""
Ptable _au0_tbl ;

# 1992 ""
TOK _au0_scope ;
{ 
# 1994 ""
Pfct _au1_f ;
Pname _au1_class_name ;
Ptable _au1_etbl ;

# 1998 ""
int _au1_just_made ;

# 2038 ""
extern Pname find_virtual ();

# 1994 ""
_au1_f = (((struct fct *)_au0_this -> _expr__O4.__C4_tp ));

# 1997 ""
in_class_dcl = (cc -> _dcl_context_not != 0 );
_au1_just_made = 0 ;
if (_au1_f -> _fct_f_inline )_au0_this -> _name_n_sto = 31 ;
if (_au0_this -> _name_n_stclass )
# 2001 ""
switch (_au0_this -> _name_n_stclass ){ 
# 2002 ""
case 14 : 
# 2003 ""
case 31 : 
# 2004 ""
case 76 : 
# 2005 ""
break ;
default : 
# 2007 ""
{ 
# 2449 ""
struct ea _au0__V98 ;

# 2449 ""
struct ea _au0__V99 ;

# 2007 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n declared%k", (struct ea *)( ( (((struct ea *)(& _au0__V98 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2007 ""
_au0__V98 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V99 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _name_n_stclass )), ((((struct
# 2007 ""
ea *)(& _au0__V99 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _name_n_stclass = 14 ;
} }
_type_dcl ( _au0_this -> _expr__O4.__C4_tp , _au0_tbl ) ;
if (_au0_this -> _name__O8.__C8_n_qualifier ){ 
# 2012 ""
if (_au1_f -> _fct_f_virtual ){ 
# 2013 ""
error ( (char *)"virtual outsideCD (ignored)") ;
_au1_f -> _fct_f_virtual = 0 ;
}
if ((_au0_this -> _name_n_sto && (_au0_this -> _name_n_sto != 18 ))&& (_au1_f -> _fct_f_inline == 0 ))
# 2018 ""
{ 
# 2019 ""
{ 
# 2449 ""
struct ea _au0__V100 ;

# 2449 ""
struct ea _au0__V101 ;

# 2019 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k specifed for QdN%n", (struct ea *)( ( (((struct ea *)(& _au0__V100 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _name_n_sto )), ((((struct
# 2019 ""
ea *)(& _au0__V100 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V101 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct
# 2019 ""
ea *)(& _au0__V101 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _name_n_sto = 0 ;
} }
_au1_class_name = (((struct basetype *)_au0_this -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))-> _basetype_b_name ;
_au1_etbl = (((struct classdef *)_au1_class_name -> _expr__O4.__C4_tp ))-> _classdef_memtbl ;
}
else { 
# 2026 ""
_au1_class_name = cc -> _dcl_context_not ;
if (_au1_class_name && (_au0_tbl != cc -> _dcl_context_cot -> _classdef_memtbl )){ 
# 2028 ""
_au1_class_name = 0 ;
in_class_dcl = 0 ;
}
if (_au1_f -> _fct_f_static && _au1_f -> _fct_f_virtual ){ 
# 2032 ""
error ( (char *)"virtual staticM") ;
_au1_f -> _fct_f_virtual = 0 ;
}
if (_au0_this -> _name_n_oper )_name_check_oper ( _au0_this , _au1_class_name ) ;
_au1_etbl = _au0_tbl ;
}
;
if (_au1_class_name ){ 
# 2040 ""
_au1_f -> _fct_memof = (((struct classdef *)_au1_class_name -> _expr__O4.__C4_tp ));
if ((_au1_f -> _fct_f_virtual == 0 )&& find_virtual ( _au1_f -> _fct_memof , _au0_this ) )
# 2042 ""
_au1_f -> _fct_f_virtual = 22222 ;
}
if ((_au1_etbl == 0 )|| (_au1_etbl -> _node_base != 142 )){ 
# 2449 ""
struct ea _au0__V102 ;

# 2044 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"N::dcl: etbl=%d", (struct ea *)( ( (((struct ea *)(& _au0__V102 ))-> _ea__O1.__C1_p = ((char *)_au1_etbl )),
# 2044 ""
((((struct ea *)(& _au0__V102 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} switch (_au0_this -> _name_n_oper ){ 
# 2046 ""
case 161 : 
# 2047 ""
if (_au1_f -> _fct_f_virtual ){ 
# 2048 ""
error ( (char *)"virtualK") ;
_au1_f -> _fct_f_virtual = 0 ;
}
break ;
case 44 : 
# 2053 ""
if (_au1_f -> _fct_argtype )
# 2054 ""
{ 
# 2449 ""
struct ea _au0__V103 ;

# 2054 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n takes no argument", (struct ea *)( ( (((struct ea *)(& _au0__V103 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2054 ""
_au0__V103 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_type_is_ptr ( _au1_f -> _fct_returns ) == 0 ){ 
# 2056 ""
Pname _au3_cn ;

# 2056 ""
_au3_cn = _type_is_cl_obj ( _au1_f -> _fct_returns ) ;
if ((_au3_cn == 0 )&& (_au1_f -> _fct_returns -> _node_base == 158 ))_au3_cn = _type_is_cl_obj ( (((struct ptr *)_au1_f -> _fct_returns ))-> _pvtyp_typ ) ;
if ((_au3_cn == 0 )|| (_classdef_has_oper ( ((struct classdef *)_au3_cn -> _expr__O4.__C4_tp ), (unsigned char )44 ) == 0 ))
# 2059 ""
{ 
# 2449 ""
struct ea _au0__V104 ;
# 2449 ""

# 2059 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n must return aP toCO, aR toCO, or aCO", (struct ea *)( ( (((struct ea *)(& _au0__V104 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2059 ""
_au0__V104 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
break ;
case 23 : 
# 2063 ""
if (_au1_f -> _fct_f_virtual )
# 2064 ""
{ 
# 2449 ""
struct ea _au0__V105 ;

# 2064 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"virtual%n (operator new() is static)", (struct ea *)( ( (((struct ea *)(& _au0__V105 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2064 ""
_au0__V105 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_class_name )_au1_f -> _fct_f_static = 1 ;
if (_au1_f -> _fct_nargs_known != 1 )
# 2067 ""
{ 
# 2449 ""
struct ea _au0__V106 ;

# 2067 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ATs must be fully specified for%n", (struct ea *)( ( (((struct ea *)(& _au0__V106 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2067 ""
_au0__V106 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au1_f -> _fct_nargs < 1 )
# 2069 ""
{ 
# 2449 ""
struct ea _au0__V107 ;

# 2069 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n requires a firstA ofT size_t", (struct ea *)( ( (((struct ea *)(& _au0__V107 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2069 ""
_au0__V107 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_type_check ( _au1_f -> _fct_argtype -> _expr__O4.__C4_tp , size_t_type , (unsigned char )0 ) ){ 
# 2071 ""
if ((strict_opt ==
# 2071 ""
0 )&& (_type_check ( _au1_f -> _fct_argtype -> _expr__O4.__C4_tp , (struct type *)long_type , (unsigned char )0 ) == 0 ))
# 2072 ""
{ 
# 2073 ""
{ 
# 2449 ""
struct
# 2449 ""
ea _au0__V108 ;

# 2073 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n firstA should be size_t", (struct ea *)( ( (((struct ea *)(& _au0__V108 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 2073 ""
((((struct ea *)(& _au0__V108 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_f -> _fct_argtype -> _expr__O4.__C4_tp = size_t_type ;
if (_au1_f -> _fct_f_signature )_fct_sign ( _au1_f ) ;
} }
else 
# 2078 ""
{ 
# 2449 ""
struct ea _au0__V109 ;

# 2078 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n requires a firstA ofT size_t", (struct ea *)( ( (((struct ea *)(& _au0__V109 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2078 ""
_au0__V109 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else { 
# 2081 ""
Ptype _au3_t ;

# 2081 ""
_au3_t = (_au1_f -> _fct_s_returns ? _au1_f -> _fct_s_returns : _au1_f -> _fct_returns );
if (_type_check ( _au3_t , Pvoid_type , (unsigned char )0 ) ){ 
# 2449 ""
struct ea _au0__V110 ;

# 2082 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad returnT for %n", (struct ea *)( ( (((struct ea *)(& _au0__V110 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2082 ""
_au0__V110 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
break ;
case 9 : 
# 2086 ""
if (_au1_f -> _fct_f_virtual )
# 2087 ""
{ 
# 2449 ""
struct ea _au0__V111 ;

# 2087 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"virtual%n (operator delete() is static)", (struct ea *)( ( (((struct ea *)(& _au0__V111 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2087 ""
_au0__V111 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_class_name )_au1_f -> _fct_f_static = 1 ;
if (_au1_f -> _fct_nargs_known != 1 )
# 2090 ""
{ 
# 2449 ""
struct ea _au0__V112 ;

# 2090 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ATs must be fully specified for%n", (struct ea *)( ( (((struct ea *)(& _au0__V112 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2090 ""
_au0__V112 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 2092 ""
Ptype _au3_t ;

# 2092 ""
_au3_t = (_au1_f -> _fct_s_returns ? _au1_f -> _fct_s_returns : _au1_f -> _fct_returns );
if (_au3_t -> _node_base != 38 )
# 2094 ""
{ 
# 2449 ""
struct ea _au0__V113 ;

# 2094 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad returnT for %n", (struct ea *)( ( (((struct ea *)(& _au0__V113 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2094 ""
_au0__V113 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 2096 ""
switch (_au1_f -> _fct_nargs ){ 
# 2097 ""
default : 
# 2098 ""
{ 
# 2449 ""
struct ea _au0__V114 ;

# 2098 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n takes 1 or 2As", (struct ea *)( ( (((struct ea *)(& _au0__V114 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2098 ""
_au0__V114 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
case 1 : 
# 2101 ""
case 2 : 
# 2102 ""
{ Pname _au6_a ;

# 2102 ""
_au6_a = _au1_f -> _fct_argtype ;
if (_type_check ( _au6_a -> _expr__O4.__C4_tp , Pvoid_type , (unsigned char )0 ) )
# 2104 ""
{ 
# 2449 ""
struct ea _au0__V115 ;

# 2104 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n's 1stA must be a void*", (struct ea *)( ( (((struct ea *)(& _au0__V115 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2104 ""
_au0__V115 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au6_a = _au6_a -> _name_n_list ){ 
# 2106 ""
if (_au1_class_name == 0 )
# 2107 ""
{ 
# 2449 ""
struct ea _au0__V116 ;

# 2107 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n takes only oneA", (struct ea *)( ( (((struct ea *)(& _au0__V116 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2107 ""
_au0__V116 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_type_check ( _au6_a -> _expr__O4.__C4_tp , size_t_type , (unsigned char )0 ) ){ 
# 2109 ""
if ((strict_opt == 0 )&&
# 2109 ""
(_type_check ( _au6_a -> _expr__O4.__C4_tp , (struct type *)long_type , (unsigned char )0 ) == 0 ))
# 2110 ""
{ 
# 2111 ""
{ 
# 2449 ""
struct ea _au0__V117 ;

# 2111 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n's 2ndA should be a size_t", (struct ea *)( ( (((struct ea *)(& _au0__V117 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 2111 ""
((((struct ea *)(& _au0__V117 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au6_a -> _expr__O4.__C4_tp = size_t_type ;
if (_au1_f -> _fct_f_signature )_fct_sign ( _au1_f ) ;
} }
else 
# 2116 ""
{ 
# 2449 ""
struct ea _au0__V118 ;

# 2116 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n's 2ndA must be a size_t", (struct ea *)( ( (((struct ea *)(& _au0__V118 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2116 ""
_au0__V118 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
} }
}
}
break ;
case 70 : 
# 2125 ""
if (_au1_class_name && (_au1_f -> _fct_nargs == 1 )){ 
# 2126 ""
Ptype _au3_t ;
Pname _au3_an ;

# 2126 ""
_au3_t = _au1_f -> _fct_argtype -> _expr__O4.__C4_tp ;
_au3_an = _type_is_cl_obj ( _au3_t ) ;
if ((_au3_an == 0 )&& (_au3_t = (struct type *)_type_is_ref ( _au3_t ) )){ 
# 2129 ""
_au3_t = (((struct ptr *)_au3_t ))-> _pvtyp_typ ;
rx1 :
# 2131 ""
switch (_au3_t -> _node_base ){ 
# 2132 ""
case 97 : _au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 2132 ""
goto rx1 ;
case 119 : _au3_an = (((struct basetype *)_au3_t ))-> _basetype_b_name ;
}
}
if (_au3_an && (_au3_an == _au1_class_name ))(((struct classdef *)_au3_an -> _expr__O4.__C4_tp ))-> _classdef_c_xref |= 4;
}
else if (_au1_f -> _fct_nargs == 2 ){ 
# 2139 ""
Ptype _au3_t ;
Pname _au3_an1 ;

# 2139 ""
_au3_t = _au1_f -> _fct_argtype -> _expr__O4.__C4_tp ;

# 2141 ""
if (_au3_t = (struct type *)_type_is_ref ( _au3_t ) ){ 
# 2142 ""
_au3_t = (((struct ptr *)_au3_t ))-> _pvtyp_typ ;
rx2 :
# 2144 ""
switch (_au3_t -> _node_base ){ 
# 2145 ""
case 97 : _au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 2145 ""
goto rx2 ;
case 119 : _au3_an1 = (((struct basetype *)_au3_t ))-> _basetype_b_name ;
}
}
_au3_t = _au1_f -> _fct_argtype -> _name_n_list -> _expr__O4.__C4_tp ;
{ Pname _au3_an2 ;

# 2150 ""
_au3_an2 = _type_is_cl_obj ( _au3_t ) ;
if ((_au3_an2 == 0 )&& (_au3_t = (struct type *)_type_is_ref ( _au3_t ) )){ 
# 2152 ""
_au3_t = (((struct ptr *)_au3_t ))-> _pvtyp_typ ;
rx3 :
# 2154 ""
switch (_au3_t -> _node_base ){ 
# 2155 ""
case 97 : _au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 2155 ""
goto rx3 ;
case 119 : _au3_an2 = (((struct basetype *)_au3_t ))-> _basetype_b_name ;
}
}
if (_au3_an1 && (_au3_an1 == _au3_an2 ))(((struct classdef *)_au3_an1 -> _expr__O4.__C4_tp ))-> _classdef_c_xref |= 4;
}
}
}

# 2162 ""
switch (_au0_scope ){ 
# 2163 ""
case 108 : 
# 2164 ""
case 136 : 
# 2165 ""
if (_au0_this -> _name_n_sto == 31 )error ( (char *)"D of staticF in aF") ;
}
{ Pname _au1_nn ;

# 2335 ""
extern int linkage ;

# 2167 ""
_au1_nn = _table_insert ( _au1_etbl , _au0_this , (unsigned char )0 ) ;
_name_assign ( _au1_nn ) ;
_au0_this -> _expr__O7.__C7_n_table = _au1_etbl ;
if (_au0_this -> _expr__O6.__C6_n_initializer ){ 
# 2171 ""
if (_au1_f -> _fct_f_virtual == 0 ){ 
# 2449 ""
struct ea _au0__V119 ;

# 2171 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"Ir for non-virtualF%n", (struct ea *)( ( (((struct ea *)(& _au0__V119 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2171 ""
_au0__V119 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _expr__O6.__C6_n_initializer != zero )error ( (char *)"virtualFIr must be 0") ;
}
if (Nold ){ 
# 2175 ""
Pfct _au2_nf ;

# 2233 ""
extern int linkage ;

# 2175 ""
_au2_nf = (((struct fct *)_au1_nn -> _expr__O4.__C4_tp ));
if ((_au2_nf -> _node_base == 141 )|| (_au1_f -> _node_base == 141 ))
# 2177 ""
;
else if (_au2_nf -> _node_base == 76 ){ 
# 2179 ""
_au0_this -> _expr__O5.__C5_string = _au1_nn -> _expr__O5.__C5_string ;
_au1_nn = _gen_add ( ((struct gen *)_au2_nf ), _au0_this ) ;
if (Nold == 0 ){ 
# 2182 ""
if (_au1_f -> _fct_body && _au0_this -> _name__O8.__C8_n_qualifier ){ 
# 2183 ""
{ 
# 2449 ""
struct ea _au0__V120 ;

# 2449 ""
struct ea _au0__V121 ;

# 2183 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badAL for %n::%s()", (struct ea *)( ( (((struct ea *)(& _au0__V120 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _name__O8.__C8_n_qualifier )), ((((struct
# 2183 ""
ea *)(& _au0__V120 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V121 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_string )),
# 2183 ""
((((struct ea *)(& _au0__V121 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct name *)0 ;
} }
goto thth ;
}
_au2_nf = (((struct fct *)_au1_nn -> _expr__O4.__C4_tp ));
if (_au1_f -> _fct_body && _au2_nf -> _fct_body ){ 
# 2190 ""
{ 
# 2449 ""
struct ea _au0__V122 ;

# 2190 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two definitions of%n", (struct ea *)( ( (((struct ea *)(& _au0__V122 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 2190 ""
_au0__V122 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct name *)0 ;
} }
if (_au1_f -> _fct_body )goto bdbd ;
goto stst ;
}
else if (_au2_nf -> _node_base != 108 ){ 
# 2197 ""
{ 
# 2449 ""
struct ea _au0__V123 ;

# 2449 ""
struct ea _au0__V124 ;

# 2197 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n declared both as%t and asF", (struct ea *)( ( (((struct ea *)(& _au0__V123 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2197 ""
_au0__V123 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V124 ))-> _ea__O1.__C1_p = ((char *)_au2_nf )), ((((struct ea *)(&
# 2197 ""
_au0__V124 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_f -> _fct_body = 0 ;
} }
else { 
# 2201 ""
if (_type_check ( (struct type *)_au2_nf , (struct type *)_au1_f , (unsigned char )76 ) || const_problem ){
# 2201 ""

# 2202 ""
if (_au1_f -> _fct_body && _au0_this -> _name__O8.__C8_n_qualifier ){ 
# 2203 ""
{ 
# 2449 ""
struct ea _au0__V125 ;

# 2449 ""
struct ea _au0__V126 ;

# 2449 ""
struct ea _au0__V127 ;

# 2203 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nT mismatch: %t and %t", (struct ea *)( ( (((struct ea *)(& _au0__V125 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 2203 ""
_au0__V125 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V126 ))-> _ea__O1.__C1_p = ((char *)_au2_nf )), ((((struct ea *)(&
# 2203 ""
_au0__V126 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V127 ))-> _ea__O1.__C1_p = ((char *)_au1_f )), ((((struct ea *)(&
# 2203 ""
_au0__V127 ))))) ) , (struct ea *)ea0 ) ;
return (struct name *)0 ;
} }
{ Pgen _au4_g ;

# 2207 ""
struct gen *_au0__Xthis__ctor_gen ;

# 2206 ""
_au4_g = (struct gen *)( (_au0__Xthis__ctor_gen = 0 ), ( (_au0__Xthis__ctor_gen = (struct gen *)_new ( (long )(sizeof (struct gen))) ), (
# 2206 ""
(_au0__Xthis__ctor_gen -> _node_base = 76 ), ((_au0__Xthis__ctor_gen ))) ) ) ;
add_first = 1 ;
{ Pname _au4_n1 ;

# 2208 ""
_au4_n1 = _gen_add ( _au4_g , _au1_nn ) ;
add_first = 0 ;
_au0_this -> _expr__O5.__C5_string = _au1_nn -> _expr__O5.__C5_string ;
{ Pname _au4_n2 ;

# 2211 ""
_au4_n2 = _gen_add ( _au4_g , _au0_this ) ;
_au1_nn -> _expr__O4.__C4_tp = (struct type *)_au4_g ;
_au1_nn = _au4_n2 ;
goto thth ;
}
}
}
}

# 2216 ""
if (in_class_dcl ){ }
else 
# 2218 ""
if ((_au2_nf -> _fct_f_static && (_au1_f -> _fct_f_inline == 0 ))&& (_au0_this -> _name_n_sto == 31 )){ 
# 2219 ""
_au0_this -> _name_n_sto =
# 2219 ""
0 ;
}
else if (_au0_this -> _name_n_sto && (_au0_this -> _name_n_sto != _au1_nn -> _name_n_scope )){ 
# 2222 ""
if ((_au0_this -> _name_n_sto == 14 )&& (_au1_nn -> _name_n_scope ==
# 2222 ""
31 ))
# 2223 ""
{ 
# 2449 ""
struct ea _au0__V128 ;

# 2223 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n declared extern after being declared static", (struct ea *)( ( (((struct ea *)(& _au0__V128 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 2223 ""
((((struct ea *)(& _au0__V128 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if ((_au2_nf -> _fct_f_inline == 0 )&& (_au1_f -> _fct_f_inline == 0 )){ 
# 2225 ""
extern Pname new_fct ;
extern Pname del_fct ;
if ((_au1_nn -> _expr__O4.__C4_tp == new_fct -> _expr__O4.__C4_tp )|| (_au1_nn -> _expr__O4.__C4_tp == del_fct -> _expr__O4.__C4_tp ))
# 2228 ""
_au1_nn -> _name_n_sto = _au0_this -> _name_n_sto ;
else 
# 2230 ""
{ 
# 2449 ""
struct ea _au0__V129 ;

# 2449 ""
struct ea _au0__V130 ;

# 2449 ""
struct ea _au0__V131 ;

# 2230 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n declared as both%k and%k", (struct ea *)( ( (((struct ea *)(& _au0__V129 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2230 ""
_au0__V129 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V130 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _name_n_sto )), ((((struct
# 2230 ""
ea *)(& _au0__V130 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V131 ))-> _ea__O1.__C1_i = ((long )(_au1_nn -> _name_n_sto ?
# 2230 ""
(((unsigned int )_au1_nn -> _name_n_sto )): (((unsigned int )14 ))))), ((((struct ea *)(& _au0__V131 ))))) ) , (struct ea *)ea0 )
# 2230 ""
;
} }
}
;
if ((linkage && _au2_nf -> _fct_f_signature )&& (_au2_nf -> _fct_f_signature [0 ]))
# 2235 ""
{ 
# 2449 ""
struct ea _au0__V132 ;

# 2235 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"inconsistent linkage specifications for%n", (struct ea *)( ( (((struct ea *)(& _au0__V132 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2235 ""
_au0__V132 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au2_nf -> _fct_body && _au1_f -> _fct_body ){ 
# 2237 ""
{ 
# 2449 ""
struct ea _au0__V133 ;

# 2237 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two definitions of%n", (struct ea *)( ( (((struct ea *)(& _au0__V133 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2237 ""
_au0__V133 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_f -> _fct_body = 0 ;
return (struct name *)0 ;
} }
if (_au1_f -> _fct_body )goto bdbd ;
goto stst ;
bdbd :
# 2244 ""
if (_au1_f -> _fct_nargs_known && _au2_nf -> _fct_nargs_known )merge_init ( _au1_nn , _au1_f , _au2_nf ) ;
_au1_f -> _fct_f_virtual = _au2_nf -> _fct_f_virtual ;
_au1_f -> _fct_f_this = _au2_nf -> _fct_f_this ;
_au1_f -> _fct_f_result = _au2_nf -> _fct_f_result ;
_au1_f -> _fct_s_returns = _au2_nf -> _fct_s_returns ;
_au1_f -> _fct_f_args = _au2_nf -> _fct_f_args ;
_au1_f -> _fct_f_signature = _au2_nf -> _fct_f_signature ;
_au1_f -> _fct_f_const = _au2_nf -> _fct_f_const ;
_au1_f -> _fct_f_static = _au2_nf -> _fct_f_static ;
_au1_nn -> _expr__O4.__C4_tp = (struct type *)_au1_f ;
if (_au1_f -> _fct_f_inline ){ 
# 2255 ""
if (_au2_nf -> _fct_f_inline == 0 ){ 
# 2256 ""
if (_au1_nn -> _name_n_used && (_au1_nn -> _name_n_sto != 31 ))
# 2257 ""
{ 
# 2449 ""
struct
# 2449 ""
ea _au0__V134 ;

# 2257 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n declared with external linkage and called before defined as inline", (struct ea *)( ( (((struct ea *)(& _au0__V134 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 2257 ""
_au0__V134 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au1_nn -> _name_n_used ){ 
# 2259 ""
( (_au1_nn -> _name_n_addr_taken ++ )) ;
if (warning_opt ){ 
# 2449 ""
struct ea _au0__V135 ;

# 2260 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n called before defined as inline", (struct ea *)( ( (((struct ea *)(& _au0__V135 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )),
# 2260 ""
((((struct ea *)(& _au0__V135 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
_au2_nf -> _fct_f_inline = 1 ;
_au1_nn -> _name_n_sto = 31 ;
}
else if (_au2_nf -> _fct_f_inline ){ 
# 2267 ""
_au1_f -> _fct_f_inline = 1 ;
}
goto stst2 ;
stst :
# 2271 ""
if (_au1_f -> _fct_nargs_known && _au2_nf -> _fct_nargs_known )merge_init ( _au1_nn , _au1_f , _au2_nf ) ;
_au1_f -> _fct_f_args = _au2_nf -> _fct_f_args ;
stst2 :
# 2274 ""
if (_au1_f -> _fct_f_inline )_au0_this -> _name_n_sto = 31 ;
if (((_au0_this -> _name_n_sto && (_au1_nn -> _name_n_scope != _au0_this -> _name_n_sto ))&& (friend_in_class == 0 ))&& (_au1_f -> _fct_f_inline == 0 ))
# 2278 ""
{ 
# 2279 ""
if (_au0_this ->
# 2279 ""
_name_n_sto == 31 )
# 2280 ""
_au1_nn -> _name_n_sto = 31 ;
else { 
# 2282 ""
{ 
# 2449 ""
struct ea _au0__V136 ;

# 2449 ""
struct ea _au0__V137 ;

# 2449 ""
struct ea _au0__V138 ;

# 2282 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n both%k and%k", (struct ea *)( ( (((struct ea *)(& _au0__V136 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2282 ""
_au0__V136 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V137 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _name_n_sto )), ((((struct
# 2282 ""
ea *)(& _au0__V137 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V138 ))-> _ea__O1.__C1_i = ((long )_au1_nn -> _name_n_scope )),
# 2282 ""
((((struct ea *)(& _au0__V138 ))))) ) , (struct ea *)ea0 ) ;
} }
}
_au0_this -> _name_n_scope = _au1_nn -> _name_n_scope ;
_au0_this -> _name_n_sto = _au1_nn -> _name_n_sto ;
}
}
else { 
# 2290 ""
thth :
# 2291 ""
_au1_just_made = 1 ;
if (_au1_f -> _fct_f_inline )
# 2293 ""
_au1_nn -> _name_n_sto = 31 ;
else if (((_au1_class_name == 0 )&& (_au0_this -> _name_n_sto == 0 ))&& (_au1_f -> _fct_body == 0 ))
# 2295 ""
_au1_nn -> _name_n_sto = 14 ;
if (_au1_f -> _fct_f_static )
# 2297 ""
switch (_au0_this -> _name_n_oper ){ 
# 2298 ""
case 161 : 
# 2299 ""
case 162 : 
# 2300 ""
case 97 : 
# 2301 ""
case 109 : 
# 2302 ""
case
# 2302 ""
111 : 
# 2303 ""
case 44 : 
# 2304 ""
{ 
# 2449 ""
struct ea _au0__V139 ;

# 2304 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n cannot be a staticMF", (struct ea *)( ( (((struct ea *)(& _au0__V139 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 2304 ""
_au0__V139 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_f -> _fct_f_static = 0 ;
} }
if ((((_au1_class_name && (_au1_f -> _fct_f_static == 0 ))&& (_au0_this -> _name_n_oper != 23 ))&& (_au0_this -> _name_n_oper != 9 ))&& (_au1_etbl != gtbl ))
# 2311 ""
{
# 2311 ""

# 2312 ""
Pname _au3_cn ;
Pname _au3_tt ;

# 2312 ""
_au3_cn = _au1_nn -> _expr__O7.__C7_n_table -> _table_t_name ;
_au3_tt = (struct name *)_name__ctor ( (struct name *)0 , "this") ;
_au3_tt -> _name_n_scope = 136 ;
_au3_tt -> _name_where = no_where ;
_au3_tt -> _expr__O4.__C4_tp = (((struct classdef *)_au1_class_name -> _expr__O4.__C4_tp ))-> _classdef_this_type ;
_au3_tt -> _node_permanent = 1 ;
(((struct fct *)_au1_nn -> _expr__O4.__C4_tp ))-> _fct_f_this = (_au1_f -> _fct_f_this = ((((struct fct *)_au1_nn -> _expr__O4.__C4_tp ))-> _fct_f_args = (_au1_f -> _fct_f_args = _au3_tt )));
_au3_tt -> _name_n_list = _au1_f -> _fct_argtype ;
if (_au1_f -> _fct_f_const ){ 
# 2321 ""
Pbase _au4_x ;
Pbase _au4_y ;

# 2323 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 2321 ""
_au4_x = (((struct basetype *)(((struct ptr *)_au3_tt -> _expr__O4.__C4_tp ))-> _pvtyp_typ ));
_au4_y = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )119 , (struct name *)0 ) ;
(*_au4_y )= (*_au4_x );
_au4_y -> _basetype_b_const = 1 ;
_au3_tt -> _expr__O4.__C4_tp = (struct type *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ),
# 2325 ""
( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)_au4_y )), ((_au0__Xthis__ctor_ptr ))) ) )
# 2325 ""
) ;
_au3_tt -> _expr__O4.__C4_tp -> _node_permanent = 1 ;
}
}
else { 
# 2330 ""
(((struct fct *)_au1_nn -> _expr__O4.__C4_tp ))-> _fct_f_args = (_au1_f -> _fct_f_args = (_au1_f -> _fct_f_result ? _au1_f -> _fct_f_result : _au1_f -> _fct_argtype ));
# 2330 ""

# 2331 ""
(((struct fct *)_au1_nn -> _expr__O4.__C4_tp ))-> _fct_f_signature = _au1_f -> _fct_f_signature ;
(((struct fct *)_au1_nn -> _expr__O4.__C4_tp ))-> _fct_f_const = _au1_f -> _fct_f_const ;
(((struct fct *)_au1_nn -> _expr__O4.__C4_tp ))-> _fct_f_static = _au1_f -> _fct_f_static ;
}
;
if ((linkage == 0 )&& ((((struct fct *)_au1_nn -> _expr__O4.__C4_tp ))-> _fct_f_signature == 0 ))_fct_sign ( ((struct fct *)_au1_nn -> _expr__O4.__C4_tp )) ;
if (_au1_f -> _fct_f_result == 0 ){ 
# 2338 ""
make_res ( _au1_f ) ;
}
else if (_au1_f -> _fct_f_this )
# 2341 ""
_au1_f -> _fct_f_this -> _name_n_list = _au1_f -> _fct_f_result ;
if ((_au1_nn -> _name_n_oper == 161 )|| (_au1_nn -> _name_n_oper == 162 ))vbase_pointers ( _au1_nn , ((struct classdef *)_au1_class_name -> _expr__O4.__C4_tp )) ;
if (_au1_f -> _fct_f_virtual ){ 
# 2344 ""
switch (_au1_nn -> _name_n_scope ){ 
# 2345 ""
default : 
# 2346 ""
{ 
# 2449 ""
struct ea _au0__V140 ;

# 2346 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"nonC virtual%n", (struct ea *)( ( (((struct ea *)(& _au0__V140 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 2346 ""
_au0__V140 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
case 0 : 
# 2349 ""
case 25 : 
# 2350 ""
cc -> _dcl_context_cot -> _classdef_virt_count = 1 ;
(((struct fct *)_au1_nn -> _expr__O4.__C4_tp ))-> _fct_f_virtual = _au1_f -> _fct_f_virtual ;
break ;
} }
}
}
if (_au1_just_made )
# 2357 ""
switch (_au0_this -> _name_n_oper ){ 
# 2358 ""
case 161 : 
# 2359 ""
switch (_au1_f -> _fct_nargs ){ 
# 2360 ""
case 0 : 
# 2361 ""
break ;
# 2361 ""

# 2362 ""
default : 
# 2363 ""
{ Pname _au4_n2 ;

# 2363 ""
_au4_n2 = _au1_f -> _fct_argtype -> _name_n_list ;
if ((_au4_n2 -> _expr__O6.__C6_n_initializer == 0 )&& (_au4_n2 -> _name_n_evaluated == 0 ))break ;
}
case 1 : 
# 2367 ""
{ 
# 2368 ""
Ptype _au4_t ;

# 2368 ""
_au4_t = _au1_f -> _fct_argtype -> _expr__O4.__C4_tp ;
clll :
# 2370 ""
switch (_au4_t -> _node_base ){ 
# 2371 ""
case 97 : 
# 2372 ""
_au4_t = (((struct basetype *)_au4_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto clll ;
case 158 : 
# 2375 ""
_au4_t = (((struct ptr *)_au4_t ))-> _pvtyp_typ ;
cxll :
# 2377 ""
switch (_au4_t -> _node_base ){ 
# 2378 ""
case 97 : 
# 2379 ""
_au4_t = (((struct basetype *)_au4_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto cxll ;
case 119 : 
# 2382 ""
if (_au1_class_name == (((struct basetype *)_au4_t ))-> _basetype_b_name )
# 2383 ""
(((struct classdef *)_au1_class_name -> _expr__O4.__C4_tp ))-> _classdef_c_itor = _au1_nn ;
}
break ;
case 119 : 
# 2387 ""
if (_au1_class_name == (((struct basetype *)_au4_t ))-> _basetype_b_name ){ 
# 2388 ""
{ 
# 2449 ""
struct ea _au0__V141 ;

# 2449 ""
struct ea _au0__V142 ;

# 2449 ""
struct ea _au0__V143 ;

# 2449 ""
struct ea _au0__V144 ;

# 2388 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badK %s(%s) use %s(%s&)", (struct ea *)( ( (((struct ea *)(& _au0__V141 ))-> _ea__O1.__C1_p = ((char *)_au1_class_name -> _expr__O5.__C5_string )), ((((struct
# 2388 ""
ea *)(& _au0__V141 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V142 ))-> _ea__O1.__C1_p = ((char *)_au1_class_name -> _expr__O5.__C5_string )),
# 2388 ""
((((struct ea *)(& _au0__V142 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V143 ))-> _ea__O1.__C1_p = ((char *)_au1_class_name ->
# 2388 ""
_expr__O5.__C5_string )), ((((struct ea *)(& _au0__V143 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V144 ))-> _ea__O1.__C1_p = ((char
# 2388 ""
*)_au1_class_name -> _expr__O5.__C5_string )), ((((struct ea *)(& _au0__V144 ))))) ) ) ;
_au1_f -> _fct_argtype -> _expr__O4.__C4_tp = (struct type *)any_type ;
} }
}
}
}
if ((((struct classdef *)_au1_class_name -> _expr__O4.__C4_tp ))-> _classdef_c_ctor == 0 )(((struct classdef *)_au1_class_name -> _expr__O4.__C4_tp ))-> _classdef_c_ctor = _au1_nn ;
break ;
case 97 : 
# 2397 ""
_au1_nn -> _name_n_list = (((struct classdef *)_au1_class_name -> _expr__O4.__C4_tp ))-> _classdef_conv ;
(((struct classdef *)_au1_class_name -> _expr__O4.__C4_tp ))-> _classdef_conv = _au1_nn ;
break ;
case 162 : 
# 2401 ""
(((struct classdef *)_au1_class_name -> _expr__O4.__C4_tp ))-> _classdef_c_dtor = _au1_nn ;
break ;
case 23 : 
# 2404 ""
case 9 : 
# 2405 ""
case 109 : 
# 2406 ""
case 0 : 
# 2407 ""
break ;
default : 
# 2409 ""
if (_au1_f -> _fct_nargs_known != 1 ){ 
# 2410 ""
{ 
# 2449 ""
struct ea _au0__V145 ;

# 2410 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ATs must be fully specified for%n", (struct ea *)( ( (((struct ea *)(& _au0__V145 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 2410 ""
_au0__V145 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else if (_au1_class_name == 0 ){ 
# 2413 ""
Pname _au3_a ;
switch (_au1_f -> _fct_nargs ){ 
# 2415 ""
case 1 : 
# 2416 ""
case 2 : 
# 2417 ""
for(_au3_a = _au1_f -> _fct_argtype ;_au3_a ;_au3_a = _au3_a -> _name_n_list ) { 
# 2418 ""
Ptype _au5_tx ;
# 2418 ""
_au5_tx = _au3_a -> _expr__O4.__C4_tp ;
while (_au5_tx -> _node_base == 97 )_au5_tx = (((struct basetype *)_au5_tx ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_type_is_ref ( _au5_tx ) )_au5_tx = (((struct ptr *)_au5_tx ))-> _pvtyp_typ ;
if (_type_is_cl_obj ( _au5_tx ) )goto cok ;
}
{ 
# 2449 ""
struct ea _au0__V146 ;

# 2423 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n must take at least oneCTA", (struct ea *)( ( (((struct ea *)(& _au0__V146 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 2423 ""
_au0__V146 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
default : 
# 2426 ""
{ 
# 2449 ""
struct ea _au0__V147 ;

# 2426 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n must take 1 or 2As", (struct ea *)( ( (((struct ea *)(& _au0__V147 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 2426 ""
_au0__V147 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} } }
}
else { 
# 2430 ""
switch (_au1_f -> _fct_nargs ){ 
# 2431 ""
case 0 : 
# 2432 ""
case 1 : 
# 2433 ""
break ;
default : 
# 2435 ""
{ 
# 2449 ""
struct ea _au0__V148 ;

# 2435 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n must take 0 or 1As", (struct ea *)( ( (((struct ea *)(& _au0__V148 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 2435 ""
_au0__V148 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
cok :;
}
{ int _au1_i ;

# 2440 ""
_au1_i = 0 ;
{ Pname _au1_a ;

# 2441 ""
_au1_a = _au1_f -> _fct_f_args ;

# 2441 ""
for(;_au1_a ;_au1_a = _au1_a -> _name_n_list ) { 
# 2442 ""
if (_au1_a -> _expr__O6.__C6_n_initializer )
# 2443 ""
_au1_i = 1 ;
else if (_au1_i )
# 2445 ""
{ 
# 2449 ""
struct ea _au0__V149 ;

# 2445 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"trailingA%n withoutIr", (struct ea *)( ( (((struct ea *)(& _au0__V149 ))-> _ea__O1.__C1_p = ((char *)_au1_a )), ((((struct ea *)(&
# 2445 ""
_au0__V149 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au1_f -> _fct_body )_fct_dcl ( _au1_f , _au1_nn ) ;
return _au1_nn ;
}
}
}
}
;

/* the end */
