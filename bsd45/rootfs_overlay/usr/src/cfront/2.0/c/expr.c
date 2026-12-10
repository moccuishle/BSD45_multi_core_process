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
int const_save = 0 ;
extern Ptype Pfct_type ;
Pexpr _expr_address (_au0_this )
# 557 ""
struct expr *_au0_this ;

# 834 ""
{ 
# 835 ""
extern int nin ;

# 888 ""
register Pexpr _au1_ee ;

# 889 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 836 ""
switch (_au0_this -> _node_base ){ 
# 837 ""
case 111 : 
# 838 ""
if (_au0_this -> _expr__O6.__C6_e2 == 0 )return _au0_this -> _expr__O5.__C5_e1 ;
break ;
case 68 : 
# 841 ""
_au0_this -> _expr__O5.__C5_e1 = _expr_address ( _au0_this -> _expr__O5.__C5_e1 ) ;
case 71 : 
# 843 ""
case 147 : 
# 844 ""
_au0_this -> _expr__O6.__C6_e2 = _expr_address ( _au0_this -> _expr__O6.__C6_e2 ) ;
_au0_this -> _expr__O4.__C4_tp = _au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
return _au0_this ;
case 48 : 
# 848 ""
case 49 : 
# 849 ""
if (_au0_this -> _expr__O5.__C5_e1 )break ;
nin ++ ;
if (_expr_not_simple ( _au0_this -> _expr__O6.__C6_e2 ) ){ 
# 905 ""
struct ea _au0__V12 ;

# 851 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"& of%k", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 851 ""
_node_base )), ((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} nin -- ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , _au0_this -> _node_base , (struct expr *)0 , _au0_this -> _expr__O6.__C6_e2 ) ;
_au0_this -> _expr__O6.__C6_e2 = _expr_address ( _au0_this -> _expr__O6.__C6_e2 ) ;
_au0_this -> _node_base = 147 ;
_au0_this -> _expr__O4.__C4_tp = _au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
return _au0_this ;
case 70 : 
# 859 ""
case 126 : 
# 860 ""
case 127 : 
# 861 ""
case 128 : 
# 862 ""
case 129 : 
# 863 ""
case 130 : 
# 864 ""
case 131 :
# 864 ""

# 865 ""
case 132 : 
# 866 ""
case 133 : 
# 867 ""
case 134 : 
# 868 ""
case 135 : 
# 869 ""
nin ++ ;
if (_expr_not_simple ( _au0_this -> _expr__O5.__C5_e1 ) ){ 
# 905 ""
struct ea _au0__V13 ;

# 870 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"& of%k", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 870 ""
_node_base )), ((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} nin -- ;
{ Pexpr _au2_a ;

# 872 ""
_au2_a = (struct expr *)_expr__ctor ( (struct expr *)0 , _au0_this -> _node_base , _au0_this -> _expr__O5.__C5_e1 , _au0_this -> _expr__O6.__C6_e2 ) ;
_au2_a -> _expr__O4.__C4_tp = _au2_a -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
_au0_this -> _node_base = 147 ;
_au0_this -> _expr__O5.__C5_e1 = _au2_a ;
_au0_this -> _expr__O6.__C6_e2 = _expr_address ( _au2_a -> _expr__O5.__C5_e1 ) ;
_au0_this -> _expr__O4.__C4_tp = _au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
return _au0_this ;
case 85 : 
# 880 ""
if ((((struct name *)_au0_this ))-> _name_n_stclass == 27 ){ 
# 905 ""
struct ea _au0__V14 ;

# 880 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"& register%n", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)(((struct name *)_au0_this )))), ((((struct
# 880 ""
ea *)(& _au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} ( ((((struct name *)_au0_this ))-> _name_n_addr_taken ++ )) ;
break ;
case 113 : 
# 884 ""
if (_au0_this -> _expr__O4.__C4_tp && _type_is_ptr_or_ref ( _au0_this -> _expr__O4.__C4_tp ) ){ 
# 885 ""
return _au0_this ;
}
}
}

# 888 ""
_au1_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )145 , (struct expr *)0 , _au0_this ) ;
if (_au0_this -> _expr__O4.__C4_tp ){ 
# 890 ""
_au1_ee -> _expr__O4.__C4_tp = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct
# 890 ""
ptr *)_new ( (long )(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ =
# 890 ""
_au0_this -> _expr__O4.__C4_tp ), ((_au0__Xthis__ctor_ptr ))) ) ) ) ))) ;
switch (_au0_this -> _expr__O4.__C4_tp -> _node_base ){ 
# 892 ""
case 125 : 
# 893 ""
(((struct ptr *)_au1_ee -> _expr__O4.__C4_tp ))-> _ptr_memof = (((struct ptr *)_au0_this -> _expr__O4.__C4_tp ))-> _ptr_memof ;
# 893 ""

# 894 ""
break ;
case 108 : 
# 896 ""
if ((((struct fct *)_au0_this -> _expr__O4.__C4_tp ))-> _fct_f_static == 0 )
# 897 ""
(((struct ptr *)_au1_ee -> _expr__O4.__C4_tp ))-> _ptr_memof = (((struct fct *)_au0_this -> _expr__O4.__C4_tp ))->
# 897 ""
_fct_memof ;
break ;
case 76 : 
# 900 ""
if ((((struct fct *)(((struct gen *)_au0_this -> _expr__O4.__C4_tp ))-> _gen_fct_list -> _name_list_f -> _expr__O4.__C4_tp ))-> _fct_f_static == 0 )
# 901 ""
(((struct ptr *)_au1_ee -> _expr__O4.__C4_tp ))->
# 901 ""
_ptr_memof = (((struct fct *)(((struct gen *)_au0_this -> _expr__O4.__C4_tp ))-> _gen_fct_list -> _name_list_f -> _expr__O4.__C4_tp ))-> _fct_memof ;
}
}
return _au1_ee ;
}
;

# 906 ""
Pexpr _expr_contents (_au0_this )
# 557 ""
struct expr *_au0_this ;

# 907 ""
{ 
# 917 ""
register Pexpr _au1_ee ;

# 908 ""
switch (_au0_this -> _node_base ){ 
# 909 ""
case 112 : 
# 910 ""
case 145 : 
# 911 ""
return _au0_this -> _expr__O6.__C6_e2 ;
case 140 : 
# 913 ""
_au0_this -> _expr__O5.__C5_e1 = _expr_contents ( _au0_this -> _expr__O5.__C5_e1 ) ;
_au0_this -> _expr__O4.__C4_tp = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
return _au0_this ;
}

# 916 ""
;
_au1_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au0_this , (struct expr *)0 ) ;
if (_au0_this -> _expr__O4.__C4_tp ){ 
# 919 ""
Ptype _au2_tt ;

# 922 ""
Pname _au2_cn ;

# 919 ""
_au2_tt = _au0_this -> _expr__O4.__C4_tp ;
while (_au2_tt -> _node_base == 97 )_au2_tt = (((struct basetype *)_au2_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
_au1_ee -> _expr__O4.__C4_tp = (((struct ptr *)_au2_tt ))-> _pvtyp_typ ;
_au2_cn = _type_is_cl_obj ( _au1_ee -> _expr__O4.__C4_tp ) ;
if (_au2_cn ){ 
# 924 ""
Pclass _au3_cl ;

# 924 ""
_au3_cl = (((struct classdef *)_au2_cn -> _expr__O4.__C4_tp ));
if (_au3_cl -> _classdef_c_body == 1 )_classdef_dcl_print ( _au3_cl , (struct name *)0 ) ;
}
}
return _au1_ee ;
}
;

# 930 ""
int bound = 0 ;
int chars_in_largest = 0 ;
Pexpr _expr_typ (_au0_this , _au0_tbl )
# 557 ""
struct expr *_au0_this ;

# 932 ""
Ptable _au0_tbl ;
{ 
# 934 ""
Pname _au1_n ;
Ptype _au1_t ;
Ptype _au1_t1 ;

# 936 ""
Ptype _au1_t2 ;
TOK _au1_b ;
TOK _au1_r1 ;

# 938 ""
TOK _au1_r2 ;

# 949 ""
extern Pname Ntmp ;

# 1788 ""
extern Pexpr ptof ();

# 1985 ""
extern int ignore_const ;

# 1986 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1986 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1986 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 935 ""
_au1_t = 0 ;

# 937 ""
_au1_b = _au0_this -> _node_base ;

# 939 ""
if (_au0_tbl -> _node_base != 142 ){ 
# 2164 ""
struct ea _au0__V15 ;

# 939 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"expr::typ(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_i = ((long )_au0_tbl ->
# 939 ""
_node_base )), ((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _expr__O4.__C4_tp ){ 
# 941 ""
switch (_au1_b ){ 
# 942 ""
case 85 : 
# 943 ""
break ;
case 177 : 
# 945 ""
_au0_this -> _expr__O7.__C7_mem = _expr_typ ( _au0_this -> _expr__O7.__C7_mem , _au0_tbl ) ;
}

# 946 ""
;
return _au0_this ;
}
;
switch (_au1_b ){ 
# 951 ""
case 177 : 
# 952 ""
{ 
# 2164 ""
struct ea _au0__V16 ;

# 952 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"mdot %s", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 952 ""
_expr__O6.__C6_string2 )), ((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 144 : 
# 954 ""
error ( (char *)"emptyE") ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
case 86 : 
# 958 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)zero_type ;
return _au0_this ;
case 150 : 
# 961 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)int_type ;
return _au0_this ;
case 151 : 
# 964 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)float_type ;
return _au0_this ;
case 82 : 
# 967 ""
{ int _au3_ll ;

# 967 ""
_au3_ll = strlen ( (char *)_au0_this -> _expr__O5.__C5_string ) ;
switch (_au0_this -> _expr__O5.__C5_string [_au3_ll - 1 ]){ 
# 969 ""
case 'l' : 
# 970 ""
case 'L' : 
# 971 ""
switch (_au0_this -> _expr__O5.__C5_string [_au3_ll - 2 ]){ 
# 972 ""
case 'u' :
# 972 ""

# 973 ""
case 'U' : 
# 974 ""
(_au0_this -> _expr__O5.__C5_string [_au3_ll - 2 ])= 0 ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)ulong_type ;
goto cast_n_save ;
}
lng :
# 979 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)long_type ;
goto save ;
case 'u' : 
# 982 ""
case 'U' : 
# 983 ""
switch (_au0_this -> _expr__O5.__C5_string [_au3_ll - 2 ]){ 
# 984 ""
case 'l' : 
# 985 ""
case 'L' : 
# 986 ""
(_au0_this -> _expr__O5.__C5_string [_au3_ll -
# 986 ""
2 ])= 0 ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)ulong_type ;
goto cast_n_save ;
default : 
# 990 ""
(_au0_this -> _expr__O5.__C5_string [_au3_ll - 1 ])= 0 ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)uint_type ;
goto cast_n_save ;
}
}
if ((_au0_this -> _expr__O5.__C5_string [0 ])== '0' ){ 
# 996 ""
switch (_au0_this -> _expr__O5.__C5_string [1 ]){ 
# 997 ""
case 'x' : 
# 998 ""
case 'X' : 
# 999 ""
if ((SZ_INT + SZ_INT )<
# 999 ""
(_au3_ll - 2 ))goto lng ;
goto nrm ;
default : 
# 1002 ""
if ((BI_IN_BYTE * SZ_INT )< ((_au3_ll - 1 )* 3 ))goto lng ;
goto nrm ;
}
}
else { 
# 1007 ""
if (_au3_ll < chars_in_largest ){ 
# 1008 ""
nrm :
# 1009 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)int_type ;
goto save ;
}
if (_au3_ll > chars_in_largest )goto lng ;
{ char *_au4_p ;
char *_au4_q ;

# 1013 ""
_au4_p = _au0_this -> _expr__O5.__C5_string ;
_au4_q = LARGEST_INT ;
do if ((*(_au4_p ++ ))> (*(_au4_q ++ )))goto lng ;
while (*_au4_p );
}
}

# 1017 ""
goto nrm ;
}
case 84 : 
# 1020 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)((c_strlen ( (char *)_au0_this -> _expr__O5.__C5_string ) > 1 )? char_type : int_type );
goto save ;
case 83 : 
# 1023 ""
{ int _au3_ll ;
int _au3_last ;

# 1023 ""
_au3_ll = strlen ( (char *)_au0_this -> _expr__O5.__C5_string ) ;
_au3_last = (_au0_this -> _expr__O5.__C5_string [_au3_ll - 1 ]);
_au0_this -> _expr__O4.__C4_tp = (struct type *)double_type ;
if ((_au3_last == 'F' )|| (_au3_last == 'f' )){ 
# 1027 ""
if (ansi_opt )
# 1028 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)float_type ;
else { 
# 1030 ""
(_au0_this -> _expr__O5.__C5_string [_au3_ll - 1 ])= 0 ;
if (const_save ){ 
# 1032 ""
char *_au6_p ;

# 1032 ""
_au6_p = (((char *)_new ( (long )((sizeof (char ))* _au3_ll )) ));
strcpy ( _au6_p , (char *)_au0_this -> _expr__O5.__C5_string ) ;
_au0_this -> _expr__O5.__C5_string = _au6_p ;
}
_au0_this -> _expr__O4.__C4_tp = (struct type *)float_type ;
goto cast_n_save ;
}
}
else if ((_au3_last == 'L' )|| (_au3_last == 'l' )){ 
# 1041 ""
if (ansi_opt == 0 )(_au0_this -> _expr__O5.__C5_string [_au3_ll - 1 ])= 0 ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)ldouble_type ;
}
goto save ;
}
case 81 : 
# 1047 ""
{ Pvec _au3_v ;

# 1048 ""
struct vec *_au0__Xthis__ctor_vec ;

# 1047 ""
_au3_v = (struct vec *)( (_au0__Xthis__ctor_vec = 0 ), ( (_au0__Xthis__ctor_vec = (struct vec *)_new ( (long )(sizeof (struct vec))) ), (
# 1047 ""
(_au0__Xthis__ctor_vec -> _node_base = 110 ), ( (_au0__Xthis__ctor_vec -> _pvtyp_typ = ((struct type *)char_type )), ( (_au0__Xthis__ctor_vec -> _vec_dim = ((struct expr *)0 )), ((_au0__Xthis__ctor_vec )))
# 1047 ""
) ) ) ) ;
_au3_v -> _vec_size = c_strlen ( (char *)_au0_this -> _expr__O5.__C5_string ) ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)_au3_v ;
}
save :
# 1052 ""
if (const_save ){ 
# 1053 ""
char *_au3_p ;

# 1053 ""
_au3_p = (((char *)_new ( (long )((sizeof (char ))* (strlen ( (char *)_au0_this -> _expr__O5.__C5_string ) + 1 ))) ));
# 1053 ""

# 1054 ""
strcpy ( _au3_p , (char *)_au0_this -> _expr__O5.__C5_string ) ;
_au0_this -> _expr__O5.__C5_string = _au3_p ;
}
return _au0_this ;
cast_n_save :
# 1059 ""
if (const_save ){ 
# 1060 ""
char *_au3_p ;

# 1060 ""
_au3_p = (((char *)_new ( (long )((sizeof (char ))* (strlen ( (char *)_au0_this -> _expr__O5.__C5_string ) + 1 ))) ));
# 1060 ""

# 1061 ""
strcpy ( _au3_p , (char *)_au0_this -> _expr__O5.__C5_string ) ;
_au0_this -> _expr__O5.__C5_string = _au3_p ;
}
return (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 1064 ""
(unsigned char )113 , _au0_this , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au0_this ->
# 1064 ""
_expr__O4.__C4_tp )), ((_au0__Xthis__ctor_cast ))) ) ) ;
case 34 : 
# 1066 ""
_expr__dtor ( _au0_this , 1) ;
if (cc -> _dcl_context_c_this ){ 
# 1068 ""
( (cc -> _dcl_context_c_this -> _name_n_used ++ )) ;
return (struct expr *)cc -> _dcl_context_c_this ;
}
error ( (char *)"``this'' used in nonC context") ;
_au1_n = (struct name *)_name__ctor ( (struct name *)0 , "this") ;
_au1_n -> _expr__O4.__C4_tp = (struct type *)any_type ;
return (struct expr *)_table_insert ( _au0_tbl , _au1_n , (unsigned char )0 ) ;
case 85 : 
# 1076 ""
{ 
# 1077 ""
Pname _au3_q ;
Pexpr _au3_ee ;

# 1077 ""
_au3_q = (((struct name *)_au0_this ))-> _name__O8.__C8_n_qualifier ;
_au3_ee = find_name ( ((struct name *)_au0_this ), cc -> _dcl_context_cot , _au0_tbl , (int )0 , cc -> _dcl_context_nof ) ;
if (_au3_q && ((_au3_ee -> _node_base == 44 )|| (_au3_ee -> _node_base == 45 )))
# 1080 ""
_au3_ee -> _expr__O6.__C6_n_initializer = (((struct expr *)_au3_q ));
if (_type_is_ref ( _au3_ee -> _expr__O4.__C4_tp ) )return _expr_contents ( _au3_ee ) ;
if ((_au3_ee -> _node_base == 85 )&& (((struct name *)_au3_ee ))-> _name_n_xref ){ 
# 1083 ""
_au3_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char
# 1083 ""
)111 , _au3_ee , (struct expr *)0 ) ;
_au3_ee -> _expr__O4.__C4_tp = _au3_ee -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
}
return _au3_ee ;
}
case 112 : 
# 1089 ""
case 145 : 
# 1090 ""
if (_au0_this -> _expr__O6.__C6_e2 -> _node_base == 85 )_au0_this -> _expr__O6.__C6_e2 = find_name ( ((struct name *)_au0_this -> _expr__O6.__C6_e2 ),
# 1090 ""
cc -> _dcl_context_cot , _au0_tbl , 112 , cc -> _dcl_context_nof ) ;
if ((_au0_this -> _expr__O6.__C6_e2 -> _node_base == 85 )&& (((struct name *)_au0_this -> _expr__O6.__C6_e2 ))-> _name_n_xref ){ 
# 1092 ""
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct
# 1092 ""
expr *)0 , (unsigned char )111 , _au0_this -> _expr__O6.__C6_e2 , (struct expr *)0 ) ;
_au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp = _au0_this -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
}
if (_au0_this -> _expr__O6.__C6_e2 -> _node_base == 45 ){ 
# 1096 ""
switch (_au0_this -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1097 ""
case 109 : 
# 1098 ""
case 146 :
# 1098 ""

# 1099 ""
case 157 : 
# 1100 ""
error ( (char *)"& non-lvalue") ;
}
}
break ;
case 30 : 
# 1105 ""
if (_au0_this -> _expr__O7.__C7_tp2 ){ 
# 1106 ""
_type_dcl ( _au0_this -> _expr__O7.__C7_tp2 , _au0_tbl ) ;
switch (_au0_this -> _expr__O7.__C7_tp2 -> _node_base ){ 
# 1108 ""
case 38 : 
# 1109 ""
error ( (char *)"sizeof(void)") ;
break ;
case 6 : 
# 1112 ""
{ 
# 1113 ""
Pclass _au5_cl ;

# 1113 ""
_au5_cl = (((struct classdef *)_au0_this -> _expr__O7.__C7_tp2 ));
if ((_au5_cl -> _classdef_c_body == 1 )&& ((_au5_cl -> _type_defined & 3)== 0 ))
# 1116 ""
errorFI_PC__ ( (int )'s' , (char *)"class defined within sizeof") ;
}
}
if (_au0_this -> _expr__O5.__C5_e1 && (_au0_this -> _expr__O5.__C5_e1 != dummy )){ 
# 1120 ""
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
if (_au0_this -> _expr__O5.__C5_e1 && (_au0_this -> _expr__O5.__C5_e1 -> _node_permanent == 0 ))_expr_del ( _au0_this -> _expr__O5.__C5_e1 ) ;
_au0_this -> _expr__O5.__C5_e1 = dummy ;
}
{ Pptr _au3_r ;

# 1124 ""
_au3_r = _type_is_ref ( _au0_this -> _expr__O7.__C7_tp2 ) ;
if (_au3_r )_au0_this -> _expr__O7.__C7_tp2 = _au3_r -> _pvtyp_typ ;
}
}
else 
# 1127 ""
if (_au0_this -> _expr__O5.__C5_e1 == dummy ){ 
# 1128 ""
error ( (char *)"sizeof emptyE") ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
}
else { 
# 1133 ""
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
_au0_this -> _expr__O7.__C7_tp2 = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
if (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 124 )
# 1136 ""
_au0_this -> _expr__O5.__C5_e1 = dummy ;
else if (_au0_this -> _expr__O7.__C7_tp2 == (struct type *)char_type )
# 1138 ""
_au0_this -> _expr__O5.__C5_e1 = dummy ;
}
(_type_tsizeof ( _au0_this -> _expr__O7.__C7_tp2 ) );
_au0_this -> _expr__O4.__C4_tp = size_t_type ;
return _au0_this ;
case 113 : 
# 1144 ""
{ Pexpr _au3_ee ;

# 1144 ""
_au3_ee = _expr_docast ( _au0_this , _au0_tbl ) ;
return (_type_is_ref ( _au3_ee -> _expr__O4.__C4_tp ) ? _expr_contents ( _au3_ee ) : _au3_ee );
}
case 157 : 
# 1148 ""
if (_au0_this -> _expr__O7.__C7_tp2 -> _node_base == 119 ){ 
# 1149 ""
char *_au3_s ;
Pname _au3_tn ;

# 1149 ""
_au3_s = (((struct basetype *)_au0_this -> _expr__O7.__C7_tp2 ))-> _basetype_b_name -> _expr__O5.__C5_string ;
_au3_tn = _table_look ( gtbl , _au3_s , (unsigned char )0 ) ;
if ((_au3_tn && (_au3_tn -> _name__O8.__C8_n_qualifier == 0 ))&& ((_au3_tn -> _expr__O4.__C4_tp -> _node_base == 108 )|| (_au3_tn -> _expr__O4.__C4_tp -> _node_base == 76 )))
# 1153 ""
{ 
# 1154 ""
Pexpr _au4_et ;
# 1154 ""
_au4_et = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )109 , (struct expr *)_au3_tn , _au0_this -> _expr__O5.__C5_e1 ) ;
(*_au0_this )= (*_au4_et );
_au1_b = 109 ;
break ;
}
}
return _expr_dovalue ( _au0_this , _au0_tbl ) ;
case 23 : 
# 1162 ""
case 184 : 
# 1163 ""
return _expr_donew ( _au0_this , _au0_tbl ) ;
case 9 : 
# 1165 ""
case 188 : 
# 1166 ""
{ int _au3_i ;
if (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 112 )errorFI_PC__ ( (int )'w' , (char *)"delete &E") ;
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
_au3_i = ( _type_kind ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp , ((unsigned char )9 ), (unsigned char )'P' ) ) ;
# 1169 ""

# 1170 ""
if (_au3_i != 'P' )error ( (char *)"nonP deleted") ;
if (_au0_this -> _expr__O6.__C6_e2 ){ 
# 1172 ""
_au0_this -> _expr__O6.__C6_e2 = _expr_typ ( _au0_this -> _expr__O6.__C6_e2 , _au0_tbl ) ;
( _type_kind ( _au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp , ((unsigned char )9 ), (unsigned char )'I' ) ) ;
}
_au0_this -> _expr__O4.__C4_tp = (struct type *)void_type ;
return _au0_this ;
}
case 124 : 
# 1179 ""
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
case 140 : 
# 1183 ""
{ Pexpr _au3_e ;
Pexpr _au3_ex ;
if ((_au0_this -> _expr__O5.__C5_e1 == dummy )&& (_au0_this -> _expr__O6.__C6_e2 == 0 )){ 
# 1186 ""
error ( (char *)"emptyIrL") ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
}
for(_au3_e = _au0_this ;_au3_e ;_au3_e = _au3_ex ) { 
# 1191 ""
Pexpr _au4_ee ;

# 1191 ""
_au4_ee = _au3_e -> _expr__O5.__C5_e1 ;
if (_au3_e -> _node_base != 140 ){ 
# 2164 ""
struct ea _au0__V17 ;

# 1192 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"elist%k", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_i = ((long )_au3_e ->
# 1192 ""
_node_base )), ((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_ex = _au3_e -> _expr__O6.__C6_e2 ){ 
# 1194 ""
if (_au4_ee == dummy )error ( (char *)"EX in EL") ;
if ((_au3_ex -> _expr__O5.__C5_e1 == dummy )&& (_au3_ex -> _expr__O6.__C6_e2 == 0 )){ 
# 1196 ""
if (_au3_ex && (_au3_ex -> _node_permanent == 0 ))_expr_del ( _au3_ex ) ;
# 1196 ""

# 1197 ""
_au3_e -> _expr__O6.__C6_e2 = (_au3_ex = 0 );
}
}
_au3_e -> _expr__O5.__C5_e1 = _expr_typ ( _au4_ee , _au0_tbl ) ;
_au1_t = _au3_e -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
if (_au1_t -> _node_base == 108 ){ 
# 1203 ""
_au4_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )145 , (struct expr *)0 ,
# 1203 ""
_au3_e -> _expr__O5.__C5_e1 ) ;
_au3_e -> _expr__O5.__C5_e1 = _expr_typ ( _au4_ee , _au0_tbl ) ;
_au1_t = _au3_e -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
}
}
_au0_this -> _expr__O4.__C4_tp = _au1_t ;
return _au0_this ;
}
case 45 : 
# 1212 ""
case 44 : 
# 1213 ""
{ if (_au0_this -> _expr__O6.__C6_e2 ){ 
# 1214 ""
if (_au1_b == 44 )_au1_b = (_au0_this -> _node_base = 180 );
# 1214 ""

# 1215 ""
break ;
}
{ Pbase _au3_b ;
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
_au1_t = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
if (_au0_this -> _node_base == 44 ){ 
# 1221 ""
xxx :
# 1222 ""
switch (_au1_t -> _node_base ){ 
# 1223 ""
case 97 : 
# 1224 ""
_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
# 1224 ""

# 1225 ""
goto xxx ;
case 119 : 
# 1227 ""
{ Pname _au6_n ;

# 1228 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1228 ""
struct call *_au0__Xthis__ctor_call ;

# 1228 ""
Pexpr _au1__Xaa__ctor_call ;

# 1227 ""
_au6_n = _classdef_has_oper ( ((struct classdef *)(((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ), (unsigned char )44 ) ;
if (_au6_n ){ 
# 1229 ""
_au6_n -> _name_n_used += 2 ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( (_au1__Xaa__ctor_call = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( (
# 1230 ""
(_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 )
# 1230 ""
)) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au6_n )), ((_au0__Xthis__ctor_ref ))) ) ) ), ( ( (_au0__Xthis__ctor_call =
# 1230 ""
0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ), (unsigned char )109 , _au1__Xaa__ctor_call , ((struct expr *)0 )) )) ,
# 1230 ""
((_au0__Xthis__ctor_call ))) ) ) ;
return _expr_typ ( _au0_this , _au0_tbl ) ;
}
}
default : 
# 1235 ""
{ 
# 2164 ""
struct ea _au0__V18 ;

# 1235 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"nonP ->%n", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O7.__C7_mem )), ((((struct
# 1235 ""
ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_t = (struct type *)any_type ;
case 141 : 
# 1238 ""
goto qqq ;
case 125 : 
# 1240 ""
case 110 : 
# 1241 ""
_au3_b = (((struct basetype *)(((struct ptr *)_au1_t ))-> _pvtyp_typ ));
} }
}
else { 
# 1245 ""
qqq :
# 1246 ""
switch (_au1_t -> _node_base ){ 
# 1247 ""
case 97 : _au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1247 ""
goto qqq ;
default : { 
# 2164 ""
struct ea _au0__V19 ;

# 1248 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"nonO .%n", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O7.__C7_mem )), ((((struct
# 1248 ""
ea *)(& _au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 1248 ""
_au1_t = (struct type *)any_type ;
case 141 : 
# 1250 ""
case 119 : break ;
} }
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1253 ""
case 68 : 
# 1254 ""
case 70 : 
# 1255 ""
case 48 : 
# 1256 ""
case 49 : 
# 1257 ""
case
# 1257 ""
126 : 
# 1258 ""
case 127 : 
# 1259 ""
case 128 : 
# 1260 ""
case 129 : 
# 1261 ""
case 130 : 
# 1262 ""
case 131 : 
# 1263 ""
case 132 : 
# 1264 ""
case
# 1264 ""
133 : 
# 1265 ""
case 134 : 
# 1266 ""
case 135 : 
# 1267 ""
case 71 : 
# 1268 ""
case 147 : 
# 1269 ""
_au0_this -> _node_base = 44 ;
_au0_this -> _expr__O5.__C5_e1 = _expr_address ( _au0_this -> _expr__O5.__C5_e1 ) ;
break ;
case 109 : 
# 1273 ""
case 146 : 
# 1274 ""
{ 
# 1275 ""
Pname _au6_tmp ;

# 1275 ""
_au6_tmp = make_tmp ( 'Q' , _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp , _au0_tbl ) ;
_au0_this -> _expr__O5.__C5_e1 = init_tmp ( _au6_tmp , _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
{ Pexpr _au6_aa ;

# 1277 ""
_au6_aa = _expr_address ( (struct expr *)_au6_tmp ) ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au0_this -> _expr__O5.__C5_e1 , _au6_aa ) ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp = _au6_aa -> _expr__O4.__C4_tp ;
_au0_this -> _node_base = 44 ;
break ;
}
}
}

# 1284 ""
_au3_b = (((struct basetype *)_au1_t ));
}
xxxx :
# 1287 ""
switch (_au3_b -> _node_base ){ 
# 1288 ""
case 97 : 
# 1289 ""
_au3_b = (((struct basetype *)_au3_b -> _basetype_b_name -> _expr__O4.__C4_tp ));
goto xxxx ;
default : 
# 1292 ""
{ 
# 2164 ""
struct ea _au0__V20 ;

# 2164 ""
struct ea _au0__V21 ;

# 2164 ""
struct ea _au0__V22 ;

# 2164 ""
struct ea _au0__V23 ;

# 1292 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"(%t) before %k%n (%n not aM)", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp )),
# 1292 ""
((((struct ea *)(& _au0__V20 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1292 ""
_node_base )), ((((struct ea *)(& _au0__V21 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char
# 1292 ""
*)_au0_this -> _expr__O7.__C7_mem )), ((((struct ea *)(& _au0__V22 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p =
# 1292 ""
((char *)_au0_this -> _expr__O7.__C7_mem )), ((((struct ea *)(& _au0__V23 ))))) ) ) ;
case 141 : 
# 1294 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
case 119 : 
# 1297 ""
{ Pclass _au5_cl ;

# 1297 ""
_au5_cl = (((struct classdef *)(((struct basetype *)_au3_b ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
if (_au5_cl -> _classdef_c_body == 1 )_classdef_dcl_print ( _au5_cl , (struct name *)0 ) ;
break ;
}
} }
if (_au0_this -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ){ 
# 1303 ""
_au0_this -> _expr__O4.__C4_tp = _au0_this -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ;
{ Pexpr _au4_ee ;

# 1304 ""
_au4_ee = _au0_this -> _expr__O7.__C7_mem ;

# 1304 ""
for(;_au4_ee -> _node_base == 44 ;_au4_ee = _au4_ee -> _expr__O5.__C5_e1 ) { 
# 1305 ""
if (_au4_ee -> _expr__O5.__C5_e1 == (struct expr *)cc -> _dcl_context_c_this ){ 
# 1306 ""
_au4_ee -> _expr__O5.__C5_e1 =
# 1306 ""
_au0_this -> _expr__O5.__C5_e1 ;
_au4_ee -> _node_base = _au0_this -> _node_base ;
return (_type_is_ref ( _au0_this -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ) ? _expr_contents ( _au0_this -> _expr__O7.__C7_mem ) : _au0_this -> _expr__O7.__C7_mem );
}
}
return (_type_is_ref ( _au0_this -> _expr__O4.__C4_tp ) ? _expr_contents ( _au0_this ) : _au0_this );
}
}

# 1313 ""
{ Pname _au3_q ;
Pexpr _au3_e ;

# 1313 ""
_au3_q = (((struct name *)_au0_this -> _expr__O7.__C7_mem ))-> _name__O8.__C8_n_qualifier ;
_au3_e = find_name ( ((struct name *)_au0_this -> _expr__O7.__C7_mem ), ((struct classdef *)_au3_b -> _basetype_b_name -> _expr__O4.__C4_tp ), (struct table *)0 , (int )_au0_this -> _node_base ,
# 1314 ""
cc -> _dcl_context_nof ) ;
if (_au3_q && ((_au3_e -> _node_base == 44 )|| (_au3_e -> _node_base == 45 )))
# 1316 ""
(((struct name *)_au3_e ))-> _expr__O6.__C6_n_initializer = (((struct expr *)_au3_q ));
{ Pexpr _au3_ee ;

# 1317 ""
_au3_ee = _au3_e ;

# 1317 ""
for(;_au3_ee -> _node_base == 44 ;_au3_ee = _au3_ee -> _expr__O5.__C5_e1 ) { 
# 1318 ""
if (_au3_ee -> _expr__O5.__C5_e1 == (struct expr *)cc -> _dcl_context_c_this ){ 
# 1319 ""
_au3_ee -> _expr__O5.__C5_e1 =
# 1319 ""
_au0_this -> _expr__O5.__C5_e1 ;
_au3_ee -> _node_base = _au0_this -> _node_base ;
break ;
}
}
if (_au3_e -> _node_base == 85 ){ 
# 1325 ""
switch (_au3_e -> _expr__O4.__C4_tp -> _node_base ){ 
# 1326 ""
case 108 : 
# 1327 ""
case 76 : 
# 1328 ""
_au0_this -> _expr__O7.__C7_mem =
# 1328 ""
_au3_e ;
_au0_this -> _expr__O4.__C4_tp = _au3_e -> _expr__O4.__C4_tp ;
_au3_e = _au0_this ;
}
}
return ((_au3_e -> _expr__O4.__C4_tp -> _node_base == 158 )? _expr_contents ( _au3_e ) : _au3_e );
}
}
}
}

# 1335 ""
case 109 : 
# 1336 ""
if ((_au0_this -> _expr__O5.__C5_e1 -> _node_base == 85 )&& (_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp == 0 )){ 
# 1337 ""
Pname _au3_q ;

# 1337 ""
_au3_q = (((struct name *)_au0_this -> _expr__O5.__C5_e1 ))-> _name__O8.__C8_n_qualifier ;
_au0_this -> _expr__O5.__C5_e1 = find_name ( ((struct name *)_au0_this -> _expr__O5.__C5_e1 ), cc -> _dcl_context_cot , _au0_tbl , 109 , cc -> _dcl_context_nof ) ;
if (_au3_q && ((_au0_this -> _expr__O5.__C5_e1 -> _node_base == 44 )|| (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 45 )))
# 1340 ""
_au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_n_initializer = (((struct expr *)_au3_q ));
# 1340 ""
}

# 1342 ""
if ((_au0_this -> _expr__O5.__C5_e1 -> _node_base == 85 )&& (((struct name *)_au0_this -> _expr__O5.__C5_e1 ))-> _name_n_xref ){ 
# 1343 ""
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct
# 1343 ""
expr *)0 , (unsigned char )111 , _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp = _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
}
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1347 ""
case 45 : 
# 1348 ""
case 44 : 
# 1349 ""
if ((((_au0_this -> _expr__O6.__C6_e2 == 0 )&& (((struct ref *)_au0_this ->
# 1349 ""
_expr__O5.__C5_e1 ))-> _expr__O7.__C7_mem )&& ((((struct ref *)_au0_this -> _expr__O5.__C5_e1 ))-> _expr__O7.__C7_mem -> _node_base == 85 ))&& ((((struct name *)(((struct ref *)_au0_this -> _expr__O5.__C5_e1 ))-> _expr__O7.__C7_mem ))-> _name_n_oper ==
# 1349 ""
162 ))
# 1352 ""
{ 
# 1353 ""
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
{ Pexpr _au4_ee ;

# 1354 ""
_au4_ee = call_dtor ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 , (((struct ref *)_au0_this -> _expr__O5.__C5_e1 ))-> _expr__O7.__C7_mem , (struct expr *)0 , (int )_au0_this -> _expr__O5.__C5_e1 ->
# 1354 ""
_node_base , one ) ;
_au4_ee -> _expr__O4.__C4_tp = (struct type *)void_type ;
return _au4_ee ;
}
}
}

# 1359 ""
break ;
case 68 : 
# 1361 ""
_au0_this -> _expr__O7.__C7_cond = _expr_typ ( _au0_this -> _expr__O7.__C7_cond , _au0_tbl ) ;
case 66 : 
# 1363 ""
case 67 : 
# 1364 ""
Ntmp = 0 ;
} }
if (_au0_this -> _expr__O5.__C5_e1 ){ 
# 1367 ""
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
if (_type_is_ref ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ) )_au0_this -> _expr__O5.__C5_e1 = _expr_contents ( _au0_this -> _expr__O5.__C5_e1 ) ;
_au1_t1 = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
}
else 
# 1372 ""
_au1_t1 = 0 ;
if (_au0_this -> _expr__O6.__C6_e2 ){ 
# 1374 ""
_au0_this -> _expr__O6.__C6_e2 = _expr_typ ( _au0_this -> _expr__O6.__C6_e2 , _au0_tbl ) ;
if (_type_is_ref ( _au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ) )_au0_this -> _expr__O6.__C6_e2 = _expr_contents ( _au0_this -> _expr__O6.__C6_e2 ) ;
_au1_t2 = _au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
}
else 
# 1379 ""
_au1_t2 = 0 ;
switch (_au1_b ){ 
# 1381 ""
default : 
# 1382 ""
{ Pexpr _au3_x ;

# 1382 ""
_au3_x = _expr_try_to_overload ( _au0_this , _au0_tbl ) ;
if (_au3_x )return _au3_x ;
}
case 45 : 
# 1386 ""
case 147 : 
# 1387 ""
case 145 : 
# 1388 ""
case 146 : 
# 1389 ""
case 68 : 
# 1390 ""
break ;
}
switch (_au1_b ){ 
# 1393 ""
case 68 : 
# 1394 ""
case 66 : 
# 1395 ""
case 67 : 
# 1396 ""
if (Ntmp ){ 
# 2164 ""
struct ea _au0__V24 ;

# 2164 ""
struct ea _au0__V25 ;

# 1396 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"temporary ofC%n with destructor needed in%kE", (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)Ntmp )),
# 1396 ""
((((struct ea *)(& _au0__V24 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_i = ((long )_au1_b )),
# 1396 ""
((((struct ea *)(& _au0__V25 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au1_t = ((_au1_t1 == 0 )? _au1_t2 : ((_au1_t2 == 0 )? _au1_t1 : (((struct type *)0 ))));
switch (_au1_b ){ 
# 1400 ""
case 180 : 
# 1401 ""
_au0_this -> _node_base = 44 ;
case 45 : 
# 1403 ""
{ 
# 1404 ""
Pexpr _au3_a ;
Ptype _au3_at ;

# 1406 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1404 ""
_au3_a = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
_au3_at = _au3_a -> _expr__O4.__C4_tp ;
if (_au0_this -> _node_base == 45 ){ 
# 1407 ""
_au3_a = _expr_address ( _au3_a ) ;
_au3_at = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 1408 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au3_at ), ((_au0__Xthis__ctor_ptr ))) ) )
# 1408 ""
) ))) ;
}
while (_au3_at -> _node_base == 97 )_au3_at = (((struct basetype *)_au3_at ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
{ Pname _au3_cn ;
Pclass _au3_mm ;
Pexpr _au3_p ;
Ptype _au3_pt ;
Pname _au3_pcn ;

# 1411 ""
_au3_cn = _type_is_cl_obj ( (((struct ptr *)_au3_at ))-> _pvtyp_typ ) ;
_au3_mm = (_au3_cn ? (((struct classdef *)_au3_cn -> _expr__O4.__C4_tp )): (((struct classdef *)0 )));
_au3_p = _expr_typ ( _au0_this -> _expr__O6.__C6_e2 , _au0_tbl ) ;
_au3_pt = _au3_p -> _expr__O4.__C4_tp ;
_au3_pcn = _type_is_cl_obj ( _au3_pt ) ;
if (_au3_pcn ){ 
# 1417 ""
Pclass _au4_cl ;
Pname _au4_found ;

# 1417 ""
_au4_cl = (((struct classdef *)_au3_pcn -> _expr__O4.__C4_tp ));
_au4_found = 0 ;
{ Pname _au4_on ;

# 1420 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1420 ""
struct call *_au0__Xthis__ctor_call ;

# 1419 ""
_au4_on = _au4_cl -> _classdef_conv ;

# 1419 ""
for(;_au4_on ;_au4_on = _au4_on -> _name_n_list ) { 
# 1420 ""
Pfct _au5_f ;
Pptr _au5_frt ;

# 1420 ""
_au5_f = (((struct fct *)_au4_on -> _expr__O4.__C4_tp ));
_au5_frt = (((struct ptr *)_au5_f -> _fct_returns ));
while (_au5_frt -> _node_base == 97 )_au5_frt = (((struct ptr *)(((struct basetype *)_au5_frt ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
if ((_au5_frt -> _node_base != 125 )|| ((((struct ptr *)_au5_frt ))-> _ptr_memof == 0 ))break ;
if (((((struct ptr *)_au5_frt ))-> _ptr_memof == _au3_mm )|| _classdef_has_base ( _au3_mm , (((struct ptr *)_au5_frt ))-> _ptr_memof ) ){ 
# 1425 ""
if (_au4_found )
# 1426 ""
{ 
# 2164 ""
struct
# 2164 ""
ea _au0__V26 ;

# 2164 ""
struct ea _au0__V27 ;

# 1426 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two possible conversions forP toM: %n and %n", (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char *)_au4_found )), ((((struct ea *)(&
# 1426 ""
_au0__V26 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char *)_au4_on )), ((((struct ea *)(&
# 1426 ""
_au0__V27 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1428 ""
_au4_found = _au4_on ;
}
}
if (_au4_found ){ 
# 1432 ""
_au3_p = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor (
# 1432 ""
((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), _au3_p , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct
# 1432 ""
expr *)_au4_found )), ((_au0__Xthis__ctor_ref ))) ) ) ;
_au3_p = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
# 1433 ""
(unsigned char )109 , _au3_p , ((struct expr *)0 )) )) , ((_au0__Xthis__ctor_call ))) ) ;
_au3_p = _expr_typ ( _au3_p , _au0_tbl ) ;
_au3_pt = _au3_p -> _expr__O4.__C4_tp ;
}
}
}

# 1438 ""
while (_au3_pt -> _node_base == 97 )_au3_pt = (((struct basetype *)_au3_pt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if ((_au3_pt -> _node_base != 125 )|| ((((struct ptr *)_au3_pt ))-> _ptr_memof == 0 )){ 
# 1440 ""
{ 
# 2164 ""
struct ea _au0__V28 ;

# 1440 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"P toMX in .*E: %t", (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_p = ((char *)_au3_pt )), ((((struct ea *)(&
# 1440 ""
_au0__V28 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
_au0_this -> _node_base = 144 ;
return _au0_this ;
} }
{ Pclass _au3_pm ;

# 1446 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1445 ""
_au3_pm = (((struct ptr *)_au3_pt ))-> _ptr_memof ;
if (_au3_mm != _au3_pm ){ 
# 1447 ""
if (_classdef_has_base ( _au3_mm , _au3_pm ) == 0 ){ 
# 1448 ""
{ 
# 2164 ""
struct ea _au0__V29 ;

# 2164 ""
struct ea _au0__V30 ;

# 1448 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badOT in .*E: %t (%s*X)", (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_p = ((char *)_au3_a -> _expr__O4.__C4_tp )), ((((struct
# 1448 ""
ea *)(& _au0__V29 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_p = ((char *)_au3_pm -> _classdef_string )),
# 1448 ""
((((struct ea *)(& _au0__V30 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
} }
_au3_a = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
# 1452 ""
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )113 ), _au3_a , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au3_pm -> _classdef_this_type ),
# 1452 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
_au0_this -> _expr__O5.__C5_e1 = (_au3_a = _expr_typ ( _au3_a , _au0_tbl ) );
}
{ Ptype _au3_tpx ;

# 1456 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1455 ""
_au3_tpx = (((struct ptr *)_au3_pt ))-> _pvtyp_typ ;
while (_au3_tpx -> _node_base == 97 )_au3_tpx = (((struct basetype *)_au3_tpx ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au3_tpx -> _node_base == 108 ){ 
# 1458 ""
_au0_this -> _node_base = 173 ;
_au0_this -> _expr__O7.__C7_tp2 = (struct type *)_au3_mm ;
_au0_this -> _expr__O5.__C5_e1 = _au3_a ;
_au0_this -> _expr__O6.__C6_e2 = _au3_p ;
}
else { 
# 1464 ""
_au3_a = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor (
# 1464 ""
((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au3_a , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast ->
# 1464 ""
_expr__O7.__C7_tp2 = Pchar_type )), ((_au0__Xthis__ctor_cast ))) ) ) ;
_au3_p = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 1465 ""
(unsigned char )113 , _au3_p , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = ((struct
# 1465 ""
type *)int_type ))), ((_au0__Xthis__ctor_cast ))) ) ) ;
_au3_p = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )55 , _au3_p , one ) ;
_au3_p -> _expr__O4.__C4_tp = (struct type *)int_type ;
{ Pexpr _au4_pl ;

# 1469 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1469 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1468 ""
_au4_pl = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )54 , _au3_a , _au3_p ) ;
_au4_pl -> _expr__O4.__C4_tp = Pchar_type ;
_au0_this -> _node_base = 111 ;
_au3_pt = (struct type *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), (
# 1471 ""
(_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au3_tpx ), ((_au0__Xthis__ctor_ptr ))) ) ) ) ;
# 1471 ""

# 1472 ""
(((struct ptr *)_au3_pt ))-> _ptr_rdo = (((struct ptr *)_au3_tpx ))-> _ptr_rdo ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct
# 1473 ""
expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au4_pl , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 =
# 1473 ""
_au3_pt )), ((_au0__Xthis__ctor_cast ))) ) ) ;
_au0_this -> _expr__O6.__C6_e2 = 0 ;
}
}

# 1476 ""
_au0_this -> _expr__O4.__C4_tp = _au3_tpx ;
return (_type_is_ref ( _au0_this -> _expr__O4.__C4_tp ) ? _expr_contents ( _au0_this ) : _au0_this );
}
}
}
}

# 1479 ""
case 146 : 
# 1480 ""
case 109 : 
# 1481 ""
_au0_this -> _expr__O4.__C4_tp = _expr_call_fct ( _au0_this , _au0_tbl ) ;
if (_type_is_ref ( _au0_this -> _expr__O4.__C4_tp ) )return _expr_contents ( _au0_this ) ;
return _au0_this ;
case 111 : 
# 1485 ""
if (_au0_this -> _expr__O5.__C5_e1 == dummy )error ( (char *)"O missing before []\n") ;
if (_au0_this -> _expr__O6.__C6_e2 == dummy )error ( (char *)"subscriptE missing") ;
if (_au1_t ){ 
# 1488 ""
while (_au1_t -> _node_base == 97 )_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if ((_au1_t -> _node_base == 125 )&& (((struct ptr *)_au1_t ))-> _ptr_memof )error ( (char *)"P toM deRd") ;
_au0_this -> _expr__O4.__C4_tp = _type_deref ( _au1_t ) ;
}
else { 
# 1493 ""
if (_type_vec_type ( _au1_t1 ) ){ 
# 1494 ""
switch (_au1_t2 -> _node_base ){ 
# 1495 ""
case 5 : 
# 1496 ""
case 29 : 
# 1497 ""
case
# 1497 ""
21 : 
# 1498 ""
case 22 : 
# 1499 ""
case 121 : 
# 1500 ""
break ;
default : 
# 1502 ""
{ Pname _au6_cn ;

# 1502 ""
_au6_cn = _type_is_cl_obj ( _au1_t2 ) ;
if (_au6_cn )
# 1504 ""
_au0_this -> _expr__O6.__C6_e2 = check_cond ( _au0_this -> _expr__O6.__C6_e2 , (unsigned char )111 , _au0_tbl ) ;
else 
# 1506 ""
( _type_kind ( _au1_t2 , ((unsigned char )111 ), (unsigned char )'I' ) ) ;
}
}
while (_au1_t1 -> _node_base == 97 )_au1_t1 = (((struct basetype *)_au1_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if ((_au1_t1 -> _node_base == 125 )&& (((struct ptr *)_au1_t1 ))-> _ptr_memof )error ( (char *)"P toM deRd") ;
_au0_this -> _expr__O4.__C4_tp = _type_deref ( _au1_t1 ) ;
(_type_tsizeof ( _au0_this -> _expr__O4.__C4_tp ) );
}
else if (_type_vec_type ( _au1_t2 ) ){ 
# 1515 ""
( _type_kind ( _au1_t1 , ((unsigned char )111 ), (unsigned char )'I' )
# 1515 ""
) ;
while (_au1_t2 -> _node_base == 97 )_au1_t2 = (((struct basetype *)_au1_t2 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if ((_au1_t2 -> _node_base == 125 )&& (((struct ptr *)_au1_t2 ))-> _ptr_memof )error ( (char *)"P toM deRd") ;
_au0_this -> _expr__O4.__C4_tp = _type_deref ( _au1_t2 ) ;
(_type_tsizeof ( _au0_this -> _expr__O4.__C4_tp ) );
}
else { 
# 1522 ""
{ 
# 2164 ""
struct ea _au0__V31 ;

# 2164 ""
struct ea _au0__V32 ;

# 1522 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"[] applied to nonPT:%t[%t]", (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_p = ((char *)_au1_t1 )), ((((struct ea *)(&
# 1522 ""
_au0__V31 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)_au1_t2 )), ((((struct ea *)(&
# 1522 ""
_au0__V32 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
} }
}
if (_type_is_ref ( _au0_this -> _expr__O4.__C4_tp ) )return _expr_contents ( _au0_this ) ;
return _au0_this ;
case 145 : 
# 1529 ""
case 112 : 
# 1530 ""
switch (_au0_this -> _expr__O6.__C6_e2 -> _node_base ){ 
# 1531 ""
case 147 : 
# 1532 ""
if ((_au0_this -> _node_base == 112 )&&
# 1532 ""
(_au0_this -> _expr__O6.__C6_e2 -> _expr__O6.__C6_e2 -> _node_base == 85 )){ 
# 1533 ""
char *_au4_s ;

# 1533 ""
_au4_s = _au0_this -> _expr__O6.__C6_e2 -> _expr__O6.__C6_e2 -> _expr__O5.__C5_string ;
if ((((_au4_s [0 ])== '_' )&& (_au4_s [1 ]))&& ((_au4_s [1 ])== '_' )){ 
# 1535 ""
if ((_au4_s [2 ])&& (((_au4_s [2 ])== 'R' )|| ((_au4_s [2 ])== 'V' ))){ 
# 1536 ""
error ( (char
# 1536 ""
*)"address of non-lvalue") ;
break ;
}
}
}
case 71 : 
# 1542 ""
{ 
# 1543 ""
Pexpr _au4_ee ;

# 1543 ""
_au4_ee = _au0_this -> _expr__O6.__C6_e2 ;
_au4_ee -> _expr__O4.__C4_tp = 0 ;
_au4_ee -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , _au0_this -> _node_base , (struct expr *)0 , _au4_ee -> _expr__O6.__C6_e2 ) ;
_expr__dtor ( _au0_this , 1) ;
return _expr_typ ( _au4_ee , _au0_tbl ) ;
}
case 68 : 
# 1550 ""
{ 
# 1551 ""
Pexpr _au4_ee ;

# 1551 ""
_au4_ee = _au0_this -> _expr__O6.__C6_e2 ;
_au4_ee -> _expr__O4.__C4_tp = 0 ;
_au4_ee -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , _au0_this -> _node_base , (struct expr *)0 , _au4_ee -> _expr__O5.__C5_e1 ) ;
_au4_ee -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , _au0_this -> _node_base , (struct expr *)0 , _au4_ee -> _expr__O6.__C6_e2 ) ;
_expr__dtor ( _au0_this , 1) ;
return _expr_typ ( _au4_ee , _au0_tbl ) ;
}
case 48 : 
# 1559 ""
case 49 : 
# 1560 ""
if (_au0_this -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 )break ;
case 70 : 
# 1562 ""
case 126 : 
# 1563 ""
case 127 : 
# 1564 ""
case 128 : 
# 1565 ""
case 129 : 
# 1566 ""
case 130 : 
# 1567 ""
case 131 :
# 1567 ""

# 1568 ""
case 132 : 
# 1569 ""
case 133 : 
# 1570 ""
case 134 : 
# 1571 ""
case 135 : 
# 1572 ""
return _expr_address ( _au0_this -> _expr__O6.__C6_e2 ) ;
}
if (_expr_lval ( _au0_this -> _expr__O6.__C6_e2 , (unsigned char )112 ) == 0 ){ 
# 1575 ""
if (error_count ){ 
# 1576 ""
_au0_this -> _expr__O4.__C4_tp = (struct
# 1576 ""
type *)any_type ;
return _au0_this ;
}
}
_au0_this -> _expr__O4.__C4_tp = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof
# 1580 ""
(struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au1_t ), ((_au0__Xthis__ctor_ptr ))) )
# 1580 ""
) ) ))) ;
if (_au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp -> _node_base == 110 ){ 
# 1582 ""
_au0_this -> _node_base = 113 ;
_au0_this -> _expr__O7.__C7_tp2 = _au0_this -> _expr__O4.__C4_tp ;
_au0_this -> _expr__O5.__C5_e1 = _au0_this -> _expr__O6.__C6_e2 ;
_au0_this -> _expr__O6.__C6_e2 = 0 ;
return _au0_this ;
}
if (_au1_t -> _node_base == 108 )(((struct ptr *)_au0_this -> _expr__O4.__C4_tp ))-> _ptr_memof = (((struct fct *)_au1_t ))-> _fct_memof ;
switch (_au0_this -> _expr__O6.__C6_e2 -> _node_base ){ 
# 1590 ""
case 85 : 
# 1591 ""
mname :
# 1592 ""
{ Pname _au4_n2 ;
Pname _au4_cn ;

# 1594 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1594 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1592 ""
_au4_n2 = (((struct name *)_au0_this -> _expr__O6.__C6_e2 ));
_au4_cn = ((_au4_n2 -> _expr__O7.__C7_n_table && (_au4_n2 -> _expr__O7.__C7_n_table != gtbl ))? _au4_n2 -> _expr__O7.__C7_n_table -> _table_t_name : (((struct name *)0 )));
if (_au4_cn == 0 )break ;
if ((_au1_t -> _node_base == 108 )&& ((((struct fct *)_au1_t ))-> _fct_f_this == 0 )){ 
# 1596 ""
(((struct ptr *)_au0_this -> _expr__O4.__C4_tp ))-> _ptr_memof = 0 ;
break ;
}
switch (_au1_t -> _node_base ){ 
# 1600 ""
case 76 : 
# 1601 ""
return _au0_this -> _expr__O6.__C6_e2 ;
case 108 : 
# 1603 ""
(((struct ptr *)_au0_this -> _expr__O4.__C4_tp ))-> _ptr_memof = (((struct classdef *)_au4_cn -> _expr__O4.__C4_tp ));
if ((((struct fct *)_au1_t ))-> _fct_f_virtual ){ 
# 1605 ""
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ),
# 1605 ""
(_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) ,
# 1605 ""
( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long )(((struct fct *)_au1_t ))-> _fct_f_virtual )), ((_au0__Xthis__ctor_ival ))) ) ) ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , zero , _au0_this -> _expr__O5.__C5_e1 ) ;
_au0_this -> _expr__O6.__C6_e2 = zero ;
_au0_this -> _node_base = 124 ;
return _au0_this ;
}
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct
# 1611 ""
expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long
# 1611 ""
)-1)), ((_au0__Xthis__ctor_ival ))) ) ) ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , zero , _au0_this -> _expr__O5.__C5_e1 ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct
# 1613 ""
expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au0_this -> _expr__O6.__C6_e2 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast ->
# 1613 ""
_expr__O7.__C7_tp2 = Pfct_type )), ((_au0__Xthis__ctor_cast ))) ) ) ;
_au0_this -> _node_base = 124 ;
return _au0_this ;
default : 
# 1617 ""
if (_au4_n2 -> _name_n_stclass != 31 ){ 
# 1618 ""
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( (
# 1618 ""
(_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 )
# 1618 ""
)) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long )(_au4_n2 -> _name_n_offset + 1 ))), ((_au0__Xthis__ctor_ival ))) ) ) ;
(((struct ptr *)_au0_this -> _expr__O4.__C4_tp ))-> _ptr_memof = (((struct classdef *)_au4_cn -> _expr__O4.__C4_tp ));
}
else 
# 1622 ""
return _au0_this ;
}
_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au0_this -> _expr__O6.__C6_e2 = 0 ;
_au0_this -> _expr__O7.__C7_tp2 = _au0_this -> _expr__O4.__C4_tp ;
_au0_this -> _node_base = 113 ;
return _au0_this ;
}
case 45 : 
# 1631 ""
case 44 : 
# 1632 ""
{ 
# 1633 ""
Pname _au4_m ;
Pfct _au4_f ;

# 1633 ""
_au4_m = ((_au0_this -> _expr__O6.__C6_e2 -> _expr__O7.__C7_mem -> _node_base == 177 )? (((struct name *)_au0_this -> _expr__O6.__C6_e2 -> _expr__O7.__C7_mem -> _expr__O7.__C7_mem )): (((struct name *)_au0_this -> _expr__O6.__C6_e2 ->
# 1633 ""
_expr__O7.__C7_mem )));
_au4_f = (((struct fct *)_au4_m -> _expr__O4.__C4_tp ));
if (_au4_f -> _node_base == 108 ){ 
# 1636 ""
Pexpr _au5_q ;

# 1636 ""
_au5_q = (((struct name *)_au0_this -> _expr__O6.__C6_e2 ))-> _expr__O6.__C6_n_initializer ;
if ((_au5_q && (bound == 0 ))&& (_au0_this -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 == (struct expr *)cc -> _dcl_context_c_this )){ 
# 1638 ""
if (_au0_this -> _expr__O6.__C6_e2 && (_au0_this ->
# 1638 ""
_expr__O6.__C6_e2 -> _node_permanent == 0 ))_expr_del ( _au0_this -> _expr__O6.__C6_e2 ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_au4_m ;
goto mname ;
}
bound = 1 ;
{ 
# 2164 ""
struct ea _au0__V33 ;

# 2164 ""
struct ea _au0__V34 ;

# 2164 ""
struct ea _au0__V35 ;

# 1643 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"address of boundF (try using ``%s::*'' forPT and ``&%s::%s'' for address)", (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_p = ((char *)_au4_m ->
# 1643 ""
_expr__O7.__C7_n_table -> _table_t_name -> _expr__O5.__C5_string )), ((((struct ea *)(& _au0__V33 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V34 ))->
# 1643 ""
_ea__O1.__C1_p = ((char *)_au4_m -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O5.__C5_string )), ((((struct ea *)(& _au0__V34 ))))) ) , (struct ea *)( (
# 1643 ""
(((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_p = ((char *)_au4_m -> _expr__O5.__C5_string )), ((((struct ea *)(& _au0__V35 ))))) ) , (struct ea *)ea0 )
# 1643 ""
;
if (_au5_q || (_au4_f -> _fct_f_virtual == 0 )){ 
# 1645 ""
if (_au0_this -> _expr__O6.__C6_e2 && (_au0_this -> _expr__O6.__C6_e2 -> _node_permanent == 0 ))_expr_del ( _au0_this -> _expr__O6.__C6_e2 )
# 1645 ""
;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_au4_m ;
}
} }
break ;
}
case 173 : 
# 1652 ""
error ( (char *)"& .* E") ;
}
return _au0_this ;
case 107 : 
# 1656 ""
( _type_kind ( _au1_t , ((unsigned char )107 ), (unsigned char )'N' ) ) ;
_au0_this -> _expr__O4.__C4_tp = _au1_t ;
return _au0_this ;
case 172 : 
# 1660 ""
( _type_kind ( _au1_t , ((unsigned char )172 ), (unsigned char )'P' ) ) ;
_au0_this -> _expr__O4.__C4_tp = _au1_t ;
_au0_this -> _node_base = 54 ;
_au0_this -> _expr__O5.__C5_e1 = zero ;
return _au0_this ;
case 46 : 
# 1666 ""
_au0_this -> _expr__O6.__C6_e2 = check_cond ( _au0_this -> _expr__O6.__C6_e2 , (unsigned char )46 , _au0_tbl ) ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)int_type ;
return _au0_this ;
case 47 : 
# 1670 ""
( _type_kind ( _au1_t , ((unsigned char )47 ), (unsigned char )'I' ) ) ;
_au0_this -> _expr__O4.__C4_tp = _au1_t ;
return _au0_this ;
case 48 : 
# 1674 ""
case 49 : 
# 1675 ""
if (_au0_this -> _expr__O5.__C5_e1 )_expr_lval ( _au0_this -> _expr__O5.__C5_e1 , _au1_b ) ;
if (_au0_this -> _expr__O6.__C6_e2 ){ 
# 1677 ""
switch (_au0_this -> _expr__O6.__C6_e2 -> _node_base ){ 
# 1678 ""
case 68 : 
# 1679 ""
case 71 : 
# 1680 ""
case 147 : 
# 1681 ""
case
# 1681 ""
48 : 
# 1682 ""
case 49 : 
# 1683 ""
case 70 : 
# 1684 ""
case 126 : 
# 1685 ""
case 127 : 
# 1686 ""
case 128 : 
# 1687 ""
case 129 : 
# 1688 ""
case
# 1688 ""
130 : 
# 1689 ""
case 131 : 
# 1690 ""
case 132 : 
# 1691 ""
case 133 : 
# 1692 ""
case 134 : 
# 1693 ""
case 135 : 
# 1694 ""
{ 
# 2164 ""
struct ea _au0__V36 ;
# 2164 ""

# 1694 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"++ of %k", (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1694 ""
_expr__O6.__C6_e2 -> _node_base )), ((((struct ea *)(& _au0__V36 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
# 1694 ""

# 1695 ""
break ;
default : 
# 1697 ""
_expr_lval ( _au0_this -> _expr__O6.__C6_e2 , _au1_b ) ;
} }
}
_au1_r1 = ( _type_kind ( _au1_t , _au1_b , (unsigned char )'P' ) ) ;
if (_au1_r1 = ('P' && (_type_check ( _au1_t , Pvoid_type , (unsigned char )0 ) == 0 ))){ 
# 2164 ""
struct ea _au0__V37 ;

# 1701 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k of void*", (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_i = ((long )_au1_b )), ((((struct ea *)(&
# 1701 ""
_au0__V37 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_this -> _expr__O4.__C4_tp = _au1_t ;
return _au0_this ;
}
if ((((_au0_this -> _expr__O5.__C5_e1 == dummy )|| (_au0_this -> _expr__O6.__C6_e2 == dummy ))|| (_au0_this -> _expr__O5.__C5_e1 == 0 ))|| (_au0_this -> _expr__O6.__C6_e2 == 0 )){ 
# 2164 ""
struct
# 2164 ""
ea _au0__V38 ;

# 1705 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"operand missing for%k", (struct ea *)( ( (((struct ea *)(& _au0__V38 ))-> _ea__O1.__C1_i = ((long )_au1_b )), ((((struct ea *)(&
# 1705 ""
_au0__V38 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} switch (_au1_b ){ 
# 1707 ""
case 50 : 
# 1708 ""
case 51 : 
# 1709 ""
_au1_r1 = ( _type_kind ( _au1_t1 , _au1_b , (unsigned char
# 1709 ""
)'N' ) ) ;
_au1_r2 = ( _type_kind ( _au1_t2 , _au1_b , (unsigned char )'N' ) ) ;
_au1_t = np_promote ( _au1_b , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )1 ) ;
break ;
case 54 : 
# 1714 ""
_au1_r2 = ( _type_kind ( _au1_t2 , ((unsigned char )54 ), (unsigned char )'P' ) ) ;
# 1714 ""

# 1715 ""
_au1_r1 = ( _type_kind ( _au1_t1 , ((unsigned char )54 ), (unsigned char )'P' ) ) ;
if ((_au1_r1 == 'P' )&& (_au1_r2 == 'P' ))error ( (char *)"P +P") ;
_au1_t = np_promote ( (unsigned char )54 , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )1 ) ;
goto void_check ;
case 55 : 
# 1720 ""
_au1_r2 = ( _type_kind ( _au1_t2 , ((unsigned char )55 ), (unsigned char )'P' ) ) ;
# 1720 ""

# 1721 ""
_au1_r1 = ( _type_kind ( _au1_t1 , ((unsigned char )55 ), (unsigned char )'P' ) ) ;
if (((_au1_r2 == 'P' )&& (_au1_r1 != 'P' ))&& (_au1_r1 != 'A' ))error ( (char *)"P - nonP") ;
_au1_t = np_promote ( (unsigned char )55 , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )1 ) ;
void_check :
# 1725 ""
if ((_au1_r1 = ('P' && (_type_check ( _au1_t1 , Pvoid_type , (unsigned char )0 ) == 0 )))|| (_au1_r2 = ('P' && (_type_check (
# 1725 ""
_au1_t2 , Pvoid_type , (unsigned char )0 ) == 0 ))))
# 1727 ""
{ 
# 2164 ""
struct ea _au0__V39 ;

# 1727 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k of void*", (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_i = ((long )_au1_b )), ((((struct ea *)(&
# 1727 ""
_au0__V39 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_this -> _expr__O4.__C4_tp = _au1_t ;
break ;
case 56 : 
# 1731 ""
case 57 : 
# 1732 ""
case 52 : 
# 1733 ""
case 65 : 
# 1734 ""
case 64 : 
# 1735 ""
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){
# 1735 ""

# 1736 ""
case 58 : 
# 1737 ""
case 59 : 
# 1738 ""
case 60 : 
# 1739 ""
case 61 : 
# 1740 ""
case 62 : 
# 1741 ""
case 63 : 
# 1742 ""
{ 
# 2164 ""
struct
# 2164 ""
ea _au0__V40 ;

# 2164 ""
struct ea _au0__V41 ;

# 1742 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%kE as operand for%k", (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1742 ""
_expr__O5.__C5_e1 -> _node_base )), ((((struct ea *)(& _au0__V40 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_i =
# 1742 ""
((long )_au1_b )), ((((struct ea *)(& _au0__V41 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
switch (_au0_this -> _expr__O6.__C6_e2 -> _node_base ){ 
# 1745 ""
case 58 : 
# 1746 ""
case 59 : 
# 1747 ""
case 60 : 
# 1748 ""
case 61 : 
# 1749 ""
case
# 1749 ""
62 : 
# 1750 ""
case 63 : 
# 1751 ""
{ 
# 2164 ""
struct ea _au0__V42 ;

# 2164 ""
struct ea _au0__V43 ;

# 1751 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%kE as operand for%k", (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1751 ""
_expr__O6.__C6_e2 -> _node_base )), ((((struct ea *)(& _au0__V42 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V43 ))-> _ea__O1.__C1_i =
# 1751 ""
((long )_au1_b )), ((((struct ea *)(& _au0__V43 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
case 53 : 
# 1754 ""
_au1_r1 = ( _type_kind ( _au1_t1 , _au1_b , (unsigned char )'I' ) ) ;
_au1_r2 = ( _type_kind ( _au1_t2 , _au1_b , (unsigned char )'I' ) ) ;
_au1_t = np_promote ( _au1_b , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )1 ) ;
break ;
case 58 : 
# 1759 ""
case 59 : 
# 1760 ""
case 60 : 
# 1761 ""
case 61 : 
# 1762 ""
case 62 : 
# 1763 ""
case 63 : 
# 1764 ""
_au1_r1 = (
# 1764 ""
_type_kind ( _au1_t1 , _au1_b , (unsigned char )'P' ) ) ;
_au1_r2 = ( _type_kind ( _au1_t2 , _au1_b , (unsigned char )'P' ) ) ;
if ((_au1_r1 == 'P' )&& (_au1_r2 == 'I' )){ 
# 1767 ""
Neval = 0 ;
{ long _au3_i ;

# 1768 ""
_au3_i = _expr_eval ( _au0_this -> _expr__O6.__C6_e2 ) ;
if ((Neval == 0 )&& (_au3_i == 0 )){ 
# 1770 ""
if (_au0_this -> _expr__O6.__C6_e2 && (_au0_this -> _expr__O6.__C6_e2 -> _node_permanent == 0 ))_expr_del ( _au0_this -> _expr__O6.__C6_e2 )
# 1770 ""
;
_au0_this -> _expr__O6.__C6_e2 = zero ;
_au1_r2 = 'Z' ;
}
}
}
else 
# 1775 ""
if ((_au1_r2 == 'P' )&& (_au1_r1 == 'I' )){ 
# 1776 ""
Neval = 0 ;
{ long _au3_i ;

# 1777 ""
_au3_i = _expr_eval ( _au0_this -> _expr__O5.__C5_e1 ) ;
if ((Neval == 0 )&& (_au3_i == 0 )){ 
# 1779 ""
if (_au0_this -> _expr__O5.__C5_e1 && (_au0_this -> _expr__O5.__C5_e1 -> _node_permanent == 0 ))_expr_del ( _au0_this -> _expr__O5.__C5_e1 )
# 1779 ""
;
_au0_this -> _expr__O5.__C5_e1 = zero ;
_au1_r1 = 'Z' ;
}
}
}

# 1784 ""
if ((_au1_b != 62 )&& (_au1_b != 63 )){ 
# 1785 ""
if ((_au1_r1 == 'P' )&& (_au1_r2 == 'Z' )){ 
# 2164 ""
struct ea _au0__V44 ;

# 1785 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"P%k 0", (struct ea *)( ( (((struct ea *)(& _au0__V44 ))-> _ea__O1.__C1_i = ((long )_au1_b )), ((((struct ea *)(&
# 1785 ""
_au0__V44 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if ((_au1_r2 == 'P' )&& (_au1_r1 == 'Z' )){ 
# 2164 ""
struct ea _au0__V45 ;

# 1786 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"P%k 0", (struct ea *)( ( (((struct ea *)(& _au0__V45 ))-> _ea__O1.__C1_i = ((long )_au1_b )), ((((struct ea *)(&
# 1786 ""
_au0__V45 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
;
if (_au1_r1 == 108 )_au0_this -> _expr__O5.__C5_e1 = ptof ( (struct fct *)0 , _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
if (_au1_r2 == 108 )_au0_this -> _expr__O6.__C6_e2 = ptof ( (struct fct *)0 , _au0_this -> _expr__O6.__C6_e2 , _au0_tbl ) ;
(np_promote ( _au1_b , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )0 ) );
if (_au1_r1 == 'P' ){ 
# 1793 ""
Pptr _au3_p1 ;
Pptr _au3_p2 ;
Pname _au3_cn ;
Pname _au3_cn2 ;

# 1793 ""
_au3_p1 = _type_is_ptr ( _au1_t1 ) ;
_au3_p2 = _type_is_ptr ( _au1_t2 ) ;
_au3_cn = (_au3_p1 ? _type_is_cl_obj ( _au3_p1 -> _pvtyp_typ ) : (((struct name *)0 )));
_au3_cn2 = (_au3_p2 ? _type_is_cl_obj ( _au3_p2 -> _pvtyp_typ ) : (((struct name *)0 )));
if (_au3_cn && _au3_cn2 ){ 
# 1798 ""
Pclass _au4_cl ;
Pclass _au4_cl2 ;

# 1800 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1798 ""
_au4_cl = (((struct classdef *)_au3_cn -> _expr__O4.__C4_tp ));
_au4_cl2 = (((struct classdef *)_au3_cn2 -> _expr__O4.__C4_tp ));
if (_classdef_has_base ( _au4_cl , _au4_cl2 ) ){ 
# 1801 ""
_au0_this -> _expr__O5.__C5_e1 = cast_cptr ( _au4_cl2 , _au0_this -> _expr__O5.__C5_e1 , _au0_tbl , (int )0 )
# 1801 ""
;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct
# 1802 ""
expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast ->
# 1802 ""
_expr__O7.__C7_tp2 = ((struct type *)_au3_p2 ))), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
else if (_classdef_has_base ( _au4_cl2 , _au4_cl ) ){ 
# 1805 ""
_au0_this -> _expr__O6.__C6_e2 = cast_cptr ( _au4_cl , _au0_this -> _expr__O6.__C6_e2 , _au0_tbl , (int
# 1805 ""
)0 ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct
# 1806 ""
expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au0_this -> _expr__O6.__C6_e2 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast ->
# 1806 ""
_expr__O7.__C7_tp2 = ((struct type *)_au3_p1 ))), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
}
}
if ((_au1_r1 == 'P' )&& _type_memptr ( _au1_t1 ) ){ 
# 1811 ""
mpmp :
# 1812 ""
if (_au1_r2 == 'Z' ){ 
# 1813 ""
_au0_this -> _expr__O6.__C6_e2 = zero ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct
# 1814 ""
expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "i"),
# 1814 ""
( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_this -> _expr__O5.__C5_e1 ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_i1 = 9 ;
}
else if ((_au1_r2 == 'P' )&& _type_memptr ( _au1_t2 ) ){ 
# 1818 ""
Pexpr _au4_i1 ;
Pexpr _au4_i2 ;

# 1820 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1818 ""
_au4_i1 = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1818 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "i"), (
# 1818 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_this -> _expr__O5.__C5_e1 ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;

# 1820 ""
_au4_i1 -> _expr__O5.__C5_i1 = 9 ;
_au4_i2 = _au0_this -> _expr__O6.__C6_e2 ;
while (_au4_i2 -> _node_base == 113 )
# 1823 ""
_au4_i2 = _au4_i2 -> _expr__O5.__C5_e1 ;
if (_au4_i2 -> _node_base == 124 )
# 1825 ""
_au0_this -> _expr__O6.__C6_e2 = _au4_i2 ;
if (_au0_this -> _expr__O6.__C6_e2 -> _node_base == 124 )
# 1827 ""
_au4_i2 = _au0_this -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 ;
else { 
# 1829 ""
_au4_i2 = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor (
# 1829 ""
((struct expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 =
# 1829 ""
"i"), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_this -> _expr__O6.__C6_e2 ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au4_i2 -> _expr__O5.__C5_i1 = 9 ;
}
{ Pexpr _au4_f1 ;
Pexpr _au4_f2 ;

# 1834 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1832 ""
_au4_f1 = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1832 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "f"), (
# 1832 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_this -> _expr__O5.__C5_e1 ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;

# 1834 ""
_au4_f1 -> _expr__O5.__C5_i1 = 9 ;
if (_au0_this -> _expr__O6.__C6_e2 -> _node_base == 124 )
# 1836 ""
_au4_f2 = _au0_this -> _expr__O6.__C6_e2 -> _expr__O6.__C6_e2 ;
else { 
# 1838 ""
_au4_f2 = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor (
# 1838 ""
((struct expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 =
# 1838 ""
"f"), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_this -> _expr__O6.__C6_e2 ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au4_f2 -> _expr__O5.__C5_i1 = 9 ;
}
{ Pexpr _au4_ei ;
Pexpr _au4_fi ;

# 1841 ""
_au4_ei = (struct expr *)_expr__ctor ( (struct expr *)0 , _au0_this -> _node_base , _au4_i1 , _au4_i2 ) ;
_au4_fi = (struct expr *)_expr__ctor ( (struct expr *)0 , _au0_this -> _node_base , _au4_f1 , _au4_f2 ) ;
_au0_this -> _node_base = 66 ;
_au0_this -> _expr__O5.__C5_e1 = _au4_ei ;
_au0_this -> _expr__O6.__C6_e2 = _au4_fi ;
}
}
}
else 
# 1846 ""
if (_au1_r2 == 'P' ){ 
# 1847 ""
{ 
# 2164 ""
struct ea _au0__V46 ;

# 2164 ""
struct ea _au0__V47 ;

# 2164 ""
struct ea _au0__V48 ;

# 1847 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"%t %k %t", (struct ea *)( ( (((struct ea *)(& _au0__V46 ))-> _ea__O1.__C1_p = ((char *)_au1_t1 )),
# 1847 ""
((((struct ea *)(& _au0__V46 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V47 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1847 ""
_node_base )), ((((struct ea *)(& _au0__V47 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V48 ))-> _ea__O1.__C1_p = ((char
# 1847 ""
*)_au1_t2 )), ((((struct ea *)(& _au0__V48 ))))) ) , (struct ea *)ea0 ) ;
} }
}
else if ((_au1_r2 == 'P' )&& _type_memptr ( _au1_t2 ) ){ 
# 1851 ""
Pexpr _au3_ee ;

# 1851 ""
_au3_ee = _au0_this -> _expr__O5.__C5_e1 ;
_au0_this -> _expr__O5.__C5_e1 = _au0_this -> _expr__O6.__C6_e2 ;
_au0_this -> _expr__O6.__C6_e2 = _au3_ee ;
{ int _au3_rr ;

# 1854 ""
_au3_rr = _au1_r1 ;
_au1_r1 = _au1_r2 ;
_au1_r2 = _au3_rr ;
{ Ptype _au3_tt ;

# 1857 ""
_au3_tt = _au1_t1 ;
_au1_t1 = _au1_t2 ;
_au1_t2 = _au3_tt ;
goto mpmp ;
}
}
}

# 1862 ""
_au1_t = (struct type *)int_type ;
break ;
case 66 : 
# 1865 ""
case 67 : 
# 1866 ""
_au0_this -> _expr__O5.__C5_e1 = check_cond ( _au0_this -> _expr__O5.__C5_e1 , _au1_b , _au0_tbl ) ;
_au0_this -> _expr__O6.__C6_e2 = check_cond ( _au0_this -> _expr__O6.__C6_e2 , _au1_b , _au0_tbl ) ;
_au1_t = (struct type *)int_type ;
break ;
case 68 : 
# 1871 ""
{ 
# 1872 ""
Pname _au3_c1 ;

# 1872 ""
Pname _au3_c2 ;
_au0_this -> _expr__O7.__C7_cond = check_cond ( _au0_this -> _expr__O7.__C7_cond , _au1_b , _au0_tbl ) ;
{ bit _au3_MPTR ;
extern int suppress_error ;

# 1876 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1874 ""
_au3_MPTR = 0 ;

# 1876 ""
suppress_error ++ ;
_au1_r1 = ( _type_kind ( _au1_t1 , _au1_b , (unsigned char )'P' ) ) ;
_au1_r2 = ( _type_kind ( _au1_t2 , _au1_b , (unsigned char )'P' ) ) ;
suppress_error -- ;
if ((((_au1_r1 == 'P' )&& (_au1_r2 == 'P' ))&& _type_memptr ( _au1_t1 ) )&& _type_memptr ( _au1_t2 ) ){ 
# 1881 ""
++ _au3_MPTR ;
{ Pexpr _au4_tt ;

# 1882 ""
_au4_tt = _au0_this -> _expr__O5.__C5_e1 ;
while (_au4_tt -> _node_base == 113 )_au4_tt = _au4_tt -> _expr__O5.__C5_e1 ;
if (_au4_tt -> _node_base == 124 )_au0_this -> _expr__O5.__C5_e1 = _au4_tt ;
_au4_tt = _au0_this -> _expr__O6.__C6_e2 ;
while (_au4_tt -> _node_base == 113 )_au4_tt = _au4_tt -> _expr__O5.__C5_e1 ;
if (_au4_tt -> _node_base == 124 )_au0_this -> _expr__O6.__C6_e2 = _au4_tt ;
{ extern Pbase mptr_type ;
extern Pexpr mptr_assign ();
Pname _au4_temp ;

# 1890 ""
_au4_temp = make_tmp ( 'A' , (struct type *)mptr_type , _au0_tbl ) ;
_au0_this -> _expr__O5.__C5_e1 = mptr_assign ( (struct expr *)_au4_temp , _au0_this -> _expr__O5.__C5_e1 ) ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au0_this -> _expr__O5.__C5_e1 , (struct expr *)_au4_temp ) ;
# 1892 ""

# 1893 ""
_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp = _au4_temp -> _expr__O4.__C4_tp ;
_au0_this -> _expr__O6.__C6_e2 = mptr_assign ( (struct expr *)_au4_temp , _au0_this -> _expr__O6.__C6_e2 ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au0_this -> _expr__O6.__C6_e2 , (struct expr *)_au4_temp ) ;
# 1895 ""

# 1896 ""
_au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp = _au4_temp -> _expr__O4.__C4_tp ;
}
}
}

# 1898 ""
if ((_au1_t1 == _au1_t2 )|| (((_au3_c1 = _type_is_cl_obj ( _au1_t1 ) )&& (_au3_c2 = _type_is_cl_obj ( _au1_t2 ) ))&& (_au3_c1 -> _expr__O4.__C4_tp == _au3_c2 ->
# 1898 ""
_expr__O4.__C4_tp )))
# 1903 ""
_au1_t = _au1_t1 ;
else { 
# 1905 ""
_au1_r1 = ( _type_kind ( _au1_t1 , _au1_b , (unsigned char )'P' ) ) ;
_au1_r2 = ( _type_kind ( _au1_t2 , _au1_b , (unsigned char )'P' ) ) ;
if ((_au1_r1 == 'P' )&& (_au1_r2 == 'P' )){ 
# 1908 ""
Pptr _au5_p1 ;
Pptr _au5_p2 ;

# 1908 ""
_au5_p1 = _type_is_ptr ( _au1_t1 ) ;
_au5_p2 = _type_is_ptr ( _au1_t2 ) ;
if ((_au3_c1 = _type_is_cl_obj ( _au5_p1 -> _pvtyp_typ ) )&& (_au3_c2 = _type_is_cl_obj ( _au5_p2 -> _pvtyp_typ ) ))
# 1911 ""
{ 
# 1912 ""
Pclass _au6_cl1 ;
Pclass _au6_cl2 ;

# 1912 ""
_au6_cl1 = (((struct classdef *)_au3_c1 -> _expr__O4.__C4_tp ));
_au6_cl2 = (((struct classdef *)_au3_c2 -> _expr__O4.__C4_tp ));
if ((_au6_cl1 == _au6_cl2 )|| _classdef_has_base ( _au6_cl2 , _au6_cl1 ) ){ 
# 1915 ""
_au1_t = _au1_t1 ;
goto caca ;
}
else if (_classdef_has_base ( _au6_cl1 , _au6_cl2 ) ){ 
# 1919 ""
_au1_t = _au1_t2 ;
goto caca ;
}
}
}
if ((_au1_r1 == 108 )&& (_au1_r2 == 108 )){ 
# 1925 ""
if (_type_check ( _au1_t1 , _au1_t2 , (unsigned char )70 ) )
# 1926 ""
{ 
# 2164 ""
struct
# 2164 ""
ea _au0__V49 ;

# 2164 ""
struct ea _au0__V50 ;

# 1926 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badTs in ?:E: %t and %t", (struct ea *)( ( (((struct ea *)(& _au0__V49 ))-> _ea__O1.__C1_p = ((char *)_au1_t1 )), ((((struct ea *)(&
# 1926 ""
_au0__V49 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V50 ))-> _ea__O1.__C1_p = ((char *)_au1_t2 )), ((((struct ea *)(&
# 1926 ""
_au0__V50 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if ((((struct fct *)_au1_t1 ))-> _fct_memof ){ 
# 2164 ""
struct ea _au0__V51 ;

# 1927 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"conditionalE with%t", (struct ea *)( ( (((struct ea *)(& _au0__V51 ))-> _ea__O1.__C1_p = ((char *)_au1_t1 )),
# 1927 ""
((((struct ea *)(& _au0__V51 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_t = _au1_t1 ;
}
else 
# 1931 ""
_au1_t = np_promote ( _au1_b , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )1 ) ;
caca :
# 1933 ""
if ((_au1_t != _au1_t1 )&& _type_check ( _au1_t , _au1_t1 , (unsigned char )0 ) ){ 
# 1934 ""
_au1_t -> _node_permanent = 1 ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct
# 1935 ""
expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast ->
# 1935 ""
_expr__O7.__C7_tp2 = _au1_t )), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
if ((_au1_t != _au1_t2 )&& _type_check ( _au1_t , _au1_t2 , (unsigned char )0 ) ){ 
# 1938 ""
_au1_t -> _node_permanent = 1 ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct
# 1939 ""
expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au0_this -> _expr__O6.__C6_e2 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast ->
# 1939 ""
_expr__O7.__C7_tp2 = _au1_t )), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
{ Pptr _au4_pt ;

# 1941 ""
_au4_pt = _type_is_ptr ( _au1_t ) ;
if (((_au4_pt && (_au4_pt -> _node_base == 125 ))&& _au4_pt -> _ptr_memof )&& (_au3_MPTR == 0 )){ 
# 2164 ""
struct ea _au0__V52 ;

# 1942 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"conditionalE with%t", (struct ea *)( ( (((struct ea *)(& _au0__V52 ))-> _ea__O1.__C1_p = ((char *)_au1_t )),
# 1942 ""
((((struct ea *)(& _au0__V52 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
}

# 1945 ""
break ;
case 126 : 
# 1947 ""
_au1_r1 = ( _type_kind ( _au1_t1 , ((unsigned char )126 ), (unsigned char )'P' ) ) ;
# 1947 ""

# 1948 ""
_au1_r2 = ( _type_kind ( _au1_t2 , ((unsigned char )126 ), (unsigned char )'P' ) ) ;
if ((_au1_r1 == 'P' )&& (_au1_r2 == 'P' ))error ( (char *)"P +=P") ;
_au1_t = np_promote ( (unsigned char )126 , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )1 ) ;
goto ass ;
case 127 : 
# 1953 ""
_au1_r1 = ( _type_kind ( _au1_t1 , ((unsigned char )127 ), (unsigned char )'P' ) ) ;
# 1953 ""

# 1954 ""
_au1_r2 = ( _type_kind ( _au1_t2 , ((unsigned char )127 ), (unsigned char )'P' ) ) ;
if (((_au1_r2 == 'P' )&& (_au1_r1 != 'P' ))&& (_au1_r1 != 'A' ))error ( (char *)"P -= nonP") ;
_au1_t = np_promote ( (unsigned char )127 , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )1 ) ;
goto ass ;
case 128 : 
# 1959 ""
case 129 : 
# 1960 ""
_au1_r1 = ( _type_kind ( _au1_t1 , _au1_b , (unsigned char )'N' ) ) ;
# 1960 ""

# 1961 ""
_au1_r2 = ( _type_kind ( _au1_t1 , _au1_b , (unsigned char )'N' ) ) ;
_au1_t = np_promote ( _au1_b , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )1 ) ;
goto ass ;
case 130 : 
# 1965 ""
_au1_r1 = ( _type_kind ( _au1_t1 , ((unsigned char )130 ), (unsigned char )'I' ) ) ;
# 1965 ""

# 1966 ""
_au1_r2 = ( _type_kind ( _au1_t2 , ((unsigned char )130 ), (unsigned char )'I' ) ) ;
_au1_t = np_promote ( (unsigned char )130 , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )1 ) ;
goto ass ;
case 131 : 
# 1970 ""
case 132 : 
# 1971 ""
case 133 : 
# 1972 ""
case 134 : 
# 1973 ""
case 135 : 
# 1974 ""
_au1_r1 = ( _type_kind ( _au1_t1 ,
# 1974 ""
_au1_b , (unsigned char )'I' ) ) ;
_au1_r2 = ( _type_kind ( _au1_t2 , _au1_b , (unsigned char )'I' ) ) ;
(np_promote ( _au1_b , _au1_r1 , _au1_r2 , _au1_t1 , _au1_t2 , (unsigned char )0 ) );
_au1_t = (struct type *)int_type ;
goto ass ;
ass :
# 1980 ""
if (_au1_r1 = ('P' && (_type_check ( _au1_t1 , Pvoid_type , (unsigned char )0 ) == 0 ))){ 
# 2164 ""
struct ea _au0__V53 ;

# 1980 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k of void*", (struct ea *)( ( (((struct ea *)(& _au0__V53 ))-> _ea__O1.__C1_i = ((long )_au1_b )), ((((struct ea *)(&
# 1980 ""
_au0__V53 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_this -> _expr__O4.__C4_tp = _au1_t ;
_au0_this -> _expr__O7.__C7_as_type = _au1_t ;
_au1_t2 = _au1_t ;
case 70 : 
# 1985 ""
;
if (ignore_const ){ 
# 1987 ""
_au0_this -> _expr__O4.__C4_tp = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
return _au0_this ;
}
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1991 ""
case 147 : 
# 1992 ""
case 71 : 
# 1993 ""
{ 
# 1994 ""
_au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor (
# 1994 ""
(struct expr *)0 , (unsigned char )145 , (struct expr *)0 , _au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 ) ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp = 0 ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) ;
# 1996 ""

# 1997 ""
return _expr_typ ( _au0_this , _au0_tbl ) ;
}
case 68 : 
# 2000 ""
{ 
# 2001 ""
_au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )145 , (struct
# 2001 ""
expr *)0 , _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ) ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )145 , (struct expr *)0 , _au0_this -> _expr__O5.__C5_e1 ->
# 2002 ""
_expr__O6.__C6_e2 ) ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp = 0 ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) ;
# 2004 ""

# 2005 ""
return _expr_typ ( _au0_this , _au0_tbl ) ;
}
case 70 : 
# 2008 ""
case 126 : 
# 2009 ""
case 127 : 
# 2010 ""
case 128 : 
# 2011 ""
case 129 : 
# 2012 ""
case 130 : 
# 2013 ""
case 131 :
# 2013 ""

# 2014 ""
case 132 : 
# 2015 ""
case 133 : 
# 2016 ""
case 134 : 
# 2017 ""
case 135 : 
# 2018 ""
{ 
# 2019 ""
extern int nin ;
_au0_this -> _node_base = 147 ;
nin ++ ;
if (_expr_not_simple ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ) ){ 
# 2164 ""
struct ea _au0__V54 ;

# 2022 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"lvalue %k too complicated", (struct ea *)( ( (((struct ea *)(& _au0__V54 ))-> _ea__O1.__C1_i = ((long )_au1_b )),
# 2022 ""
((((struct ea *)(& _au0__V54 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} nin -- ;
{ Pexpr _au4_aa ;
Pexpr _au4_bb ;

# 2024 ""
_au4_aa = (struct expr *)_expr__ctor ( (struct expr *)0 , _au0_this -> _expr__O5.__C5_e1 -> _node_base , _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 , _au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 )
# 2024 ""
;
_au4_bb = (struct expr *)_expr__ctor ( (struct expr *)0 , _au1_b , _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 , _au0_this -> _expr__O6.__C6_e2 ) ;
_au0_this -> _expr__O5.__C5_e1 = _au4_aa ;
_au0_this -> _expr__O6.__C6_e2 = _au4_bb ;
return _expr_typ ( _au0_this , _au0_tbl ) ;
}
}

# 2030 ""
case 48 : 
# 2031 ""
case 49 : 
# 2032 ""
{ 
# 2033 ""
extern int nin ;
_au0_this -> _node_base = 147 ;
nin ++ ;
if (_expr_not_simple ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 ) ){ 
# 2164 ""
struct ea _au0__V55 ;

# 2036 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"lvalue %k too complicated", (struct ea *)( ( (((struct ea *)(& _au0__V55 ))-> _ea__O1.__C1_i = ((long )_au1_b )),
# 2036 ""
((((struct ea *)(& _au0__V55 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} nin -- ;
{ Pexpr _au4_aa ;
Pexpr _au4_bb ;

# 2038 ""
_au4_aa = (struct expr *)_expr__ctor ( (struct expr *)0 , _au0_this -> _expr__O5.__C5_e1 -> _node_base , (struct expr *)0 , _au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 ) ;
# 2038 ""

# 2039 ""
_au4_bb = (struct expr *)_expr__ctor ( (struct expr *)0 , _au1_b , _au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 , _au0_this -> _expr__O6.__C6_e2 ) ;
_au0_this -> _expr__O5.__C5_e1 = _au4_aa ;
_au0_this -> _expr__O6.__C6_e2 = _au4_bb ;
return _expr_typ ( _au0_this , _au0_tbl ) ;
}
}

# 2044 ""
case 44 : 
# 2045 ""
{ 
# 2046 ""
Pexpr _au4_r ;

# 2046 ""
_au4_r = _au0_this -> _expr__O5.__C5_e1 ;
if (((_au4_r -> _expr__O5.__C5_e1 -> _node_base == 147 )&& (_au4_r -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 -> _node_base == 145 ))&& (_au4_r -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 -> _expr__O6.__C6_e2 ->
# 2047 ""
_node_base == 85 ))
# 2049 ""
{ 
# 2050 ""
char *_au5_s ;

# 2050 ""
_au5_s = _au4_r -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 -> _expr__O6.__C6_e2 -> _expr__O5.__C5_string ;
if (((_au5_s [0 ])== '_' )&& ((_au5_s [1 ])== '_' ))
# 2052 ""
error ( (char *)"left hand side not lvalue") ;
}
}
}
if (_expr_lval ( _au0_this -> _expr__O5.__C5_e1 , _au1_b ) == 0 ){ 
# 2057 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
}
lkj :
# 2061 ""
switch (_au1_t1 -> _node_base ){ 
# 2062 ""
case 97 : 
# 2063 ""
_au1_t1 = (((struct basetype *)_au1_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto lkj ;
case 21 : 
# 2066 ""
case 5 : 
# 2067 ""
case 29 : 
# 2068 ""
{ Ptype _au4_t ;

# 2068 ""
_au4_t = _au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
csi :
# 2070 ""
switch (_au4_t -> _node_base ){ 
# 2071 ""
case 97 : 
# 2072 ""
_au4_t = (((struct basetype *)_au4_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 2072 ""
goto csi ;
case 22 : 
# 2074 ""
case 15 : 
# 2075 ""
case 11 : 
# 2076 ""
case 181 : 
# 2077 ""
{ 
# 2164 ""
struct ea _au0__V56 ;

# 2164 ""
struct ea _au0__V57 ;

# 2077 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%t assigned to %t", (struct ea *)( ( (((struct ea *)(& _au0__V56 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 2077 ""
_expr__O6.__C6_e2 -> _expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V56 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V57 ))-> _ea__O1.__C1_p =
# 2077 ""
((char *)_au1_t1 )), ((((struct ea *)(& _au0__V57 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
case 22 : 
# 2081 ""
if ((((_au1_b == 70 )&& (((struct basetype *)_au1_t1 ))-> _basetype_b_unsigned )&& (_au0_this -> _expr__O6.__C6_e2 -> _node_base == 107 ))&& (_au0_this ->
# 2081 ""
_expr__O6.__C6_e2 -> _expr__O6.__C6_e2 -> _node_base == 82 ))
# 2085 ""
errorFI_PC__ ( (int )'w' , (char *)"negative assigned to unsigned") ;
break ;
case 125 : 
# 2088 ""
if (_au1_b == 70 ){ 
# 2089 ""
_au0_this -> _expr__O6.__C6_e2 = ptr_init ( ((struct ptr *)_au1_t1 ), _au0_this -> _expr__O6.__C6_e2 , _au0_tbl ) ;
# 2089 ""

# 2090 ""
if (Pchecked ){ 
# 2091 ""
_au1_t2 = _au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
_au0_this -> _expr__O4.__C4_tp = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
return _au0_this ;
}
}
break ;
case 119 : 
# 2098 ""
{ Pname _au4_c1 ;

# 2098 ""
_au4_c1 = _type_is_cl_obj ( _au1_t1 ) ;
if (_au4_c1 && _au4_c1 -> _expr__O4.__C4_tp )
# 2101 ""
{ 
# 2102 ""
Pname _au5_c2 ;

# 2103 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2102 ""
_au5_c2 = _type_is_cl_obj ( _au1_t2 ) ;
if (_au4_c1 != _au5_c2 ){ 
# 2104 ""
if ((((_au5_c2 && _au5_c2 -> _expr__O4.__C4_tp )&& (can_coerce ( _au1_t1 , _au1_t2 ) == 0 ))&& ( (
# 2104 ""
_clist_clear ( vcllist ) , (vcllist = 0 )) , (1 < is_unique_base ( ((struct classdef *)_au5_c2 -> _expr__O4.__C4_tp ), _au4_c1 -> _expr__O5.__C5_string , (int
# 2104 ""
)0 , (int )0 ) )) )&& ((((struct classdef *)_au4_c1 -> _expr__O4.__C4_tp ))-> _classdef_c_xref & 13))
# 2108 ""
{ 
# 2109 ""
if (make_assignment ( _au4_c1 ) )return
# 2109 ""
_expr_try_to_overload ( _au0_this , _au0_tbl ) ;
}
else { 
# 2112 ""
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_this -> _expr__O6.__C6_e2 , (struct
# 2112 ""
expr *)0 ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
# 2113 ""
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), _au0_this -> _expr__O6.__C6_e2 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au1_t1 ),
# 2113 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
if (( (((struct classdef *)_au4_c1 -> _expr__O4.__C4_tp ))-> _classdef_c_dtor ) == 0 ){ 
# 2115 ""
_au0_this -> _expr__O6.__C6_e2 -> _expr__O6.__C6_e2 = _au0_this -> _expr__O5.__C5_e1 ;
_au0_this -> _expr__O6.__C6_e2 = _expr_typ ( _au0_this -> _expr__O6.__C6_e2 , _au0_tbl ) ;
if (((_au0_this -> _expr__O6.__C6_e2 -> _node_base == 111 )&& (_au0_this -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 -> _node_base == 146 ))|| ((_au0_this -> _expr__O6.__C6_e2 -> _node_base == 70 )&&
# 2117 ""
(_au0_this -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 == _au0_this -> _expr__O5.__C5_e1 )))
# 2118 ""
{ 
# 2119 ""
(*_au0_this )= (*_au0_this -> _expr__O6.__C6_e2 );
}
_au0_this -> _expr__O4.__C4_tp = _au1_t1 ;
return _au0_this ;
}
return _expr_typ ( _au0_this , _au0_tbl ) ;
}
}
else if (_au4_c1 -> _expr__O4.__C4_tp && ((((struct classdef *)_au4_c1 -> _expr__O4.__C4_tp ))-> _classdef_c_xref & 13)){ 
# 2128 ""
if (make_assignment ( _au4_c1 ) )return _expr_try_to_overload (
# 2128 ""
_au0_this , _au0_tbl ) ;
}
}
(_type_tsizeof ( _au1_t1 ) );
break ;
}
}
{ Pexpr _au3_x ;

# 2135 ""
_au3_x = try_to_coerce ( _au1_t1 , _au0_this -> _expr__O6.__C6_e2 , "assignment", _au0_tbl ) ;
if (_au3_x )
# 2137 ""
_au0_this -> _expr__O6.__C6_e2 = _au3_x ;
else if (_type_check ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp , _au1_t2 , (unsigned char )70 ) )
# 2139 ""
{ 
# 2164 ""
struct ea _au0__V58 ;

# 2164 ""
struct ea _au0__V59 ;

# 2139 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad assignmentT:%t =%t", (struct ea *)( ( (((struct ea *)(& _au0__V58 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp )),
# 2139 ""
((((struct ea *)(& _au0__V58 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V59 ))-> _ea__O1.__C1_p = ((char *)_au1_t2 )),
# 2139 ""
((((struct ea *)(& _au0__V59 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if ((_au1_t1 = (struct type *)_type_is_ptr ( _au1_t1 ) )&& _type_memptr ( _au1_t1 ) ){ 
# 2141 ""
if (_au1_t2 == (struct
# 2141 ""
type *)zero_type ){ 
# 2142 ""
Pexpr _au5_ee ;

# 2142 ""
_au5_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , zero , zero ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )124 , _au5_ee , zero ) ;
}
else if ((_au1_t2 -> _node_base == 125 )&& _type_memptr ( _au1_t2 ) ){ }
else 
# 2147 ""
{ 
# 2148 ""
Pexpr _au5_x ;

# 2148 ""
_au5_x = ptr_init ( ((struct ptr *)_au1_t1 ), _au0_this -> _expr__O6.__C6_e2 , _au0_tbl ) ;
if (_au5_x != _au0_this -> _expr__O6.__C6_e2 )_au0_this -> _expr__O6.__C6_e2 = _au5_x ;
}
}
}
_au1_t = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
break ;
case 71 : 
# 2156 ""
case 147 : 
# 2157 ""
_au1_t = _au1_t2 ;
break ;
default : 
# 2160 ""
{ 
# 2164 ""
struct ea _au0__V60 ;

# 2160 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"unknown operator%k", (struct ea *)( ( (((struct ea *)(& _au0__V60 ))-> _ea__O1.__C1_i = ((long )_au1_b )),
# 2160 ""
((((struct ea *)(& _au0__V60 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au0_this -> _expr__O4.__C4_tp = _au1_t ;
return _au0_this ;
}
;

/* the end */
