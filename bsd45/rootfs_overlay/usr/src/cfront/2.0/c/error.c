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
int error_count = 0 ;
static int no_of_warnings ;
char scan_started = 0 ;
extern char emode ;
static char *abbrev_tbl [26]= { " argument", " base", " class", " declaration", " expression", " function", "G", "H", " initialize", "J",
# 835 ""
" constructor", " list", " member", " name", " object", " pointer", " qualifie", " reference", " statement", " type", " undefined", " variable", " with", " expected",
# 835 ""
"Y", "Z"} ;

# 863 ""
struct ea *ea0 = 0 ;
char error_init ()
# 865 ""
{ 
# 866 ""
static char _static_errbuf [1024];

# 867 ""
struct ea *_au0__Xthis__ctorF__ea ;
setbuf ( & (_iob [2 ]), _static_errbuf ) ;

# 868 ""
ea0 = (struct ea *)( (_au0__Xthis__ctorF__ea = 0 ), ( (_au0__Xthis__ctorF__ea = (struct ea *)_new ( (long )(sizeof (struct ea))) ), ((_au0__Xthis__ctorF__ea )))
# 868 ""
) ;
}
;

# 870 ""
extern char ext (_au0_n )int _au0_n ;
{ 
# 872 ""
int _au1_useit ;

# 872 ""
_au1_useit = _au0_n ;
exit ( error_count ? error_count : 1 ) ;
}
;

# 875 ""
char print_loc ()
# 876 ""
{ 
# 877 ""
struct loc *_au1_sl ;
struct loc *_au1_dl ;

# 877 ""
_au1_sl = (Cstmt ? (& Cstmt -> _stmt_where ): (((struct loc *)0 )));
_au1_dl = ((Cdcl && ((Cdcl -> _node_base == 85 )|| (Cdcl -> _node_base == 123 )))? (& Cdcl -> _name_where ): (((struct loc *)0 )));
if ((_au1_sl && _au1_dl )&& (_au1_sl -> _loc_file == _au1_dl -> _loc_file )){ 
# 880 ""
if (_au1_sl -> _loc_line <= _au1_dl -> _loc_line ){ 
# 881 ""
if ((curloc .
# 881 ""
_loc_file == _au1_dl -> _loc_file )&& (curloc . _loc_line < _au1_dl -> _loc_line ))
# 882 ""
_loc_put ( _au1_sl , out_file ) ;
else 
# 884 ""
_loc_put ( _au1_dl , out_file ) ;
}
else 
# 887 ""
_loc_put ( _au1_sl , out_file ) ;
}
else if (_au1_sl && (_au1_sl -> _loc_file == curr_file ))
# 890 ""
_loc_put ( _au1_sl , out_file ) ;
else if (_au1_dl && (_au1_dl -> _loc_file == curr_file ))
# 892 ""
_loc_put ( _au1_dl , out_file ) ;
else 
# 894 ""
_loc_put ( & curloc , out_file ) ;
}
;

# 896 ""
static char print_context ()
# 897 ""
{ 
# 898 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )'\n' ))))):
# 898 ""
_flsbuf ( ((unsigned int )'\n' ), out_file ) ;
}
;

# 900 ""
static char in_error = 0 ;
struct loc dummy_loc ;
extern char yyerror (_au0_s )char *_au0_s ;
{ 
# 904 ""
error ( (char *)_au0_s ) ;
}
;

# 906 ""
extern int error (_au0_s )char *_au0_s ;
{ 
# 908 ""
return errorFI_PC__ ( (int )0 , _au0_s ) ;
}
;

# 910 ""
extern int errorFI_PC__ (_au0_t , _au0_s )int _au0_t ;

# 910 ""
char *_au0_s ;
{ 
# 912 ""
return errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( _au0_t , & dummy_loc , _au0_s , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct
# 912 ""
ea *)ea0 ) ;
}
;

# 914 ""
extern int errorFPC_RCea__RCea__RCea__RCea___ (_au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 )char *_au0_s ;

# 914 ""
struct ea *_au0_a0 ;

# 914 ""
struct ea *_au0_a1 ;

# 914 ""
struct ea *_au0_a2 ;

# 914 ""
struct ea *_au0_a3 ;
{ 
# 916 ""
return errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )0 , & dummy_loc , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 ) ;
}
;

# 918 ""
extern int errorFPCloc__PC_RCea__RCea__RCea__RCea___ (_au0_lc , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 )struct loc *_au0_lc ;

# 918 ""
char *_au0_s ;

# 918 ""
struct ea *_au0_a0 ;

# 918 ""
struct ea *_au0_a1 ;

# 918 ""
struct ea *_au0_a2 ;

# 918 ""
struct ea *_au0_a3 ;
{ 
# 920 ""
return errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )0 , _au0_lc , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 ) ;
}
;

# 922 ""
extern int errorFI_PC_RCea__RCea__RCea__RCea___ (_au0_t , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 )int _au0_t ;

# 922 ""
char *_au0_s ;

# 922 ""
struct ea *_au0_a0 ;

# 922 ""
struct ea *_au0_a1 ;

# 922 ""
struct ea *_au0_a2 ;

# 922 ""
struct ea *_au0_a3 ;
{ 
# 924 ""
return errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( _au0_t , & dummy_loc , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 ) ;
}
;

# 926 ""
int suppress_error = 0 ;

# 163 ""
static struct ea *_ea__ctorF_ ();

# 927 ""
extern int errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ (_au0_t , _au0_lc , _au0_s , _au0_a0 , _au0_a1 , _au0_a2 , _au0_a3 )int _au0_t ;

# 927 ""
struct loc *_au0_lc ;

# 927 ""
char *_au0_s ;

# 927 ""
struct ea *_au0_a0 ;

# 927 ""
struct ea *_au0_a1 ;

# 927 ""
struct ea *_au0_a2 ;

# 927 ""
struct ea *_au0_a3 ;
{ 
# 937 ""
struct _iobuf *_au1_of ;

# 929 ""
if (suppress_error )return (int )0 ;
if (in_error ++ )
# 931 ""
if (_au0_t == 't' )
# 932 ""
_au0_t = 'i' ;
else if (4 < in_error ){ 
# 934 ""
fprintf ( & (_iob [2 ]), (char *)"\nOops!, error while handling error\n") ;
ext ( 13 ) ;
}
_au1_of = out_file ;
out_file = (& (_iob [2 ]));
if ((! scan_started )|| (_au0_t == 't' ))
# 940 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int
# 940 ""
)'\n' ))))): _flsbuf ( ((unsigned int )'\n' ), out_file ) ;
else if (_au0_lc != (& dummy_loc ))
# 942 ""
_loc_put ( _au0_lc , out_file ) ;
else 
# 944 ""
print_loc ( ) ;
switch (_au0_t ){ 
# 946 ""
case 0 : 
# 947 ""
fputs ( (char *)"error: ", out_file ) ;
break ;
case 'w' : 
# 950 ""
no_of_warnings ++ ;
fputs ( (char *)"warning: ", out_file ) ;
break ;
case 'l' : 
# 954 ""
fputs ( (char *)"compiler limit exceeded: ", out_file ) ;
break ;
case 's' : 
# 957 ""
fputs ( (char *)"sorry, not implemented: ", out_file ) ;
break ;
case 'i' : 
# 960 ""
if (error_count ++ ){ 
# 961 ""
fprintf ( out_file , (char *)"sorry, %s cannot recover from earlier errors\n", prog_name ) ;
ext ( 127 ) ;
}
else 
# 965 ""
fprintf ( out_file , (char *)"internal %s error: ", prog_name ) ;
}
{ struct ea _au1_argv [4];
struct ea *_au1_a ;

# 973 ""
int _au1_c ;

# 967 ""
_vec_new ( (char *)_au1_argv , (int )((sizeof (struct ea [4]))/ (sizeof (struct ea))), (int )(sizeof (struct ea)), (char *)_ea__ctorF_ )
# 967 ""
;
_au1_a = _au1_argv ;
(_au1_argv [0 ])= (*_au0_a0 );
(_au1_argv [1 ])= (*_au0_a1 );
(_au1_argv [2 ])= (*_au0_a2 );
(_au1_argv [3 ])= (*_au0_a3 );
;
while (_au1_c = (*(_au0_s ++ ))){ 
# 975 ""
if (('A' <= _au1_c )&& (_au1_c <= 'Z' ))
# 976 ""
fputs ( (char *)(abbrev_tbl [_au1_c - 'A' ]), out_file ) ;
# 976 ""
else 
# 977 ""
if (_au1_c == '%' ){ 
# 978 ""
switch (_au1_c = (*(_au0_s ++ ))){ 
# 979 ""
case 'k' : 
# 980 ""
{ TOK _au5_x ;

# 980 ""
_au5_x = (((unsigned char )_au1_a -> _ea__O1.__C1_i ));
if (((0 < _au5_x )&& (_au5_x <= 255 ))&& (keys [_au5_x ]))
# 982 ""
fprintf ( out_file , (char *)" %s", keys [_au5_x ]) ;
else 
# 984 ""
fprintf ( out_file , (char *)" token(%d)", _au5_x ) ;
break ;
}
case 't' : 
# 988 ""
{ Ptype _au5_tt ;

# 991 ""
extern int ntok ;
int _au5_nt ;

# 988 ""
_au5_tt = (((struct type *)_au1_a -> _ea__O1.__C1_p ));
if (_au5_tt == 0 )break ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int
# 990 ""
)' ' ), out_file ) ;
;

# 991 ""
_au5_nt = ntok ;

# 993 ""
emode = 1 ;
_type_dcl_print ( _au5_tt , (struct name *)0 ) ;
emode = 0 ;
ntok = _au5_nt ;
break ;
}
case 'n' : 
# 1000 ""
{ Pname _au5_nn ;

# 1000 ""
_au5_nn = (((struct name *)_au1_a -> _ea__O1.__C1_p ));
if (_au5_nn && _au5_nn -> _expr__O5.__C5_string ){ 
# 1002 ""
if ((((_au5_nn -> _expr__O5.__C5_string [0 ])== '_' )&& ((_au5_nn -> _expr__O5.__C5_string [1 ])== '_' ))&& ((_au5_nn -> _expr__O5.__C5_string [2 ])== 'C' ))
# 1004 ""
break
# 1004 ""
;
emode = 1 ;
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int
# 1006 ""
)' ' ), out_file ) ;
_name_print ( _au5_nn ) ;
emode = 0 ;
}
else 
# 1011 ""
fputs ( (char *)" ?", out_file ) ;
break ;
}
case 'p' : 
# 1015 ""
{ char *_au5_f ;

# 1015 ""
_au5_f = (" %d");
fprintf ( out_file , (char *)_au5_f , _au1_a -> _ea__O1.__C1_p ) ;
break ;
}
case 'c' : 
# 1020 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )_au1_a -> _ea__O1.__C1_i ))))):
# 1020 ""
_flsbuf ( ((unsigned int )_au1_a -> _ea__O1.__C1_i ), out_file ) ;
break ;
case 'd' : 
# 1023 ""
fprintf ( out_file , (char *)" %d", _au1_a -> _ea__O1.__C1_i ) ;
break ;
case 's' : 
# 1026 ""
{ char *_au4_s ;

# 1026 ""
_au4_s = (((char *)_au1_a -> _ea__O1.__C1_p ));
if (_au4_s )
# 1028 ""
( fputs ( (char *)(((char *)_au1_a -> _ea__O1.__C1_p )), out_file ) , (((-- out_file -> __iobuf__cnt )>= 0 )? (((int
# 1028 ""
)((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )' ' ))))): _flsbuf ( ((unsigned int )' ' ), out_file ) )) ;
break ;
}
}

# 1031 ""
_au1_a ++ ;
}
else 
# 1034 ""
((-- out_file -> __iobuf__cnt )>= 0 )? (((int )((*(out_file -> __iobuf__ptr ++ ))= (((unsigned int )_au1_c ))))): _flsbuf ( ((unsigned
# 1034 ""
int )_au1_c ), out_file ) ;
}
if ((! scan_started )&& (_au0_t != 'd' ))ext ( 4 ) ;
print_context ( ) ;
fflush ( & (_iob [2 ])) ;
out_file = _au1_of ;
switch (_au0_t ){ 
# 1041 ""
case 't' : 
# 1042 ""
if (-- in_error )return (int )0 ;
case 'i' : 
# 1044 ""
ext ( 127 ) ;
case 0 : 
# 1046 ""
case 'l' : 
# 1047 ""
case 's' : 
# 1048 ""
if (13 < (++ error_count )){ 
# 1049 ""
fprintf ( & (_iob [2 ]), (char
# 1049 ""
*)"Sorry, too many errors\n") ;
ext ( 7 ) ;
}
}
in_error = 0 ;
return (int )0 ;
}
}
;

# 163 ""
static struct ea *_ea__ctorF_ (_au0_this )
# 164 ""
struct ea *_au0_this ;

# 163 ""
{ if (_au0_this == 0 )_au0_this = (struct ea *)_new ( (long )(sizeof (struct ea))) ;
return _au0_this ;
}

/* the end */
