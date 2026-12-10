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

# 848 ""
char *chunk ();
extern int queue_toks ;
struct toknode {	/* sizeof toknode == 16 */

# 851 ""
TOK _toknode_tok ;
union _C12 _toknode_retval ;
struct toknode *_toknode_next ;
struct toknode *_toknode_last ;
};
struct toknode *_toknode__ctor ();
char _toknode__dtor ();

# 858 ""
extern struct toknode *front ;
extern struct toknode *rear ;
extern char addtok ();
extern TOK deltok ();
extern TOK tlex ();
extern TOK lalex ();
extern union _C12 yylval ;

# 866 ""

# 867 ""
static char inbuf [8184];
char *txtmax = (& (inbuf [8183]));
char *txtstart = 0 ;
char *txtfree = 0 ;
static struct buf *bufhead ;
static struct buf *freebuf ;
struct buf {	/* sizeof buf == 4092 */

# 874 ""
struct buf *_buf_next ;
char _buf_chars [4088];
};

# 877 ""
int new_buf (_au0_c )char _au0_c ;
{ 
# 879 ""
struct buf *_au1_pbuf ;

# 889 ""
char *_au1_p ;

# 880 ""
if (freebuf ){ 
# 881 ""
_au1_pbuf = freebuf ;
freebuf = freebuf -> _buf_next ;
}
else 
# 885 ""
_au1_pbuf = (((struct buf *)_new ( (long )(sizeof (struct buf ))) ));
_au1_pbuf -> _buf_next = bufhead ;
bufhead = _au1_pbuf ;
if (4088< (txtmax - txtstart ))errorFI_PC__ ( (int )'l' , (char *)"lexical token too long") ;
_au1_p = txtstart ;
txtstart = (txtfree = (& (_au1_pbuf -> _buf_chars [0 ])));
while (_au1_p < txtmax )(*(txtfree ++ ))= (*(_au1_p ++ ));
(*(txtfree ++ ))= _au0_c ;
txtmax = (& (_au1_pbuf -> _buf_chars [4087]));
return (int )0 ;
}
;

# 896 ""
char *file_name [508];
static short file_stack [127];
int curr_file = 0 ;
int linkage = 0 ;

# 901 ""
static int lvec [10];
int lcount = 0 ;
extern char set_linkage (_au0_p )char *_au0_p ;
{ 
# 905 ""
if ((_au0_p == 0 )|| ((*_au0_p )== 0 )){ 
# 906 ""
if (lcount )linkage = (lvec [-- lcount ]);
}
else { 
# 909 ""
if (10<= (++ lcount ))
# 910 ""
errorFI_PC__ ( (int )'l' , (char *)"linkage directive nested too deep") ;
if (strcmp ( (char *)_au0_p , (char *)"C") == 0 )
# 912 ""
(lvec [lcount ])= (linkage = 1 );
else if (strcmp ( (char *)_au0_p , (char *)"C++") == 0 )
# 914 ""
(lvec [lcount ])= (linkage = 0 );
else 
# 916 ""
{ 
# 918 ""
struct ea _au0__V13 ;

# 916 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s linkage", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)_au0_p )), ((((struct ea *)(&
# 916 ""
_au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
;

# 919 ""
struct loc curloc ;
struct _iobuf *out_file = (& (_iob [1 ]));
struct _iobuf *in_file = (& (_iob [0 ]));
Ptable ktbl ;
int br_level = 0 ;
int bl_level = 0 ;
static short lxmask [129];
int saved = 0 ;
static int lxtitle ();

# 929 ""

# 930 ""

# 931 ""

# 932 ""

# 933 ""
extern char ktbl_init ()
# 934 ""
{ 
# 935 ""
ktbl = (struct table *)_table__ctor ( (struct table *)0 , (short )123 , (struct table *)0 , (struct name *)0 )
# 935 ""
;
new_key ( "asm", (unsigned char )1 , (unsigned char )0 ) ;
new_key ( "auto", (unsigned char )2 , (unsigned char )97 ) ;
new_key ( "break", (unsigned char )143 , (unsigned char )3 ) ;
new_key ( "case", (unsigned char )143 , (unsigned char )4 ) ;
new_key ( "continue", (unsigned char )143 , (unsigned char )7 ) ;
new_key ( "char", (unsigned char )5 , (unsigned char )97 ) ;
new_key ( "do", (unsigned char )143 , (unsigned char )10 ) ;
new_key ( "double", (unsigned char )11 , (unsigned char )97 ) ;
new_key ( "default", (unsigned char )143 , (unsigned char )8 ) ;
new_key ( "enum", (unsigned char )13 , (unsigned char )0 ) ;
new_key ( "else", (unsigned char )143 , (unsigned char )12 ) ;
new_key ( "extern", (unsigned char )14 , (unsigned char )97 ) ;
new_key ( "float", (unsigned char )15 , (unsigned char )97 ) ;
new_key ( "for", (unsigned char )143 , (unsigned char )16 ) ;
new_key ( "goto", (unsigned char )143 , (unsigned char )19 ) ;
new_key ( "catch", (unsigned char )187 , (unsigned char )187 ) ;
new_key ( "if", (unsigned char )143 , (unsigned char )20 ) ;
new_key ( "int", (unsigned char )21 , (unsigned char )97 ) ;
new_key ( "long", (unsigned char )22 , (unsigned char )97 ) ;
new_key ( "return", (unsigned char )143 , (unsigned char )28 ) ;
new_key ( "register", (unsigned char )27 , (unsigned char )97 ) ;
new_key ( "static", (unsigned char )31 , (unsigned char )97 ) ;
new_key ( "struct", (unsigned char )32 , (unsigned char )156 ) ;
new_key ( "sizeof", (unsigned char )30 , (unsigned char )0 ) ;
new_key ( "short", (unsigned char )29 , (unsigned char )97 ) ;
new_key ( "switch", (unsigned char )143 , (unsigned char )33 ) ;
new_key ( "template", (unsigned char )185 , (unsigned char )185 ) ;
new_key ( "typedef", (unsigned char )35 , (unsigned char )97 ) ;
new_key ( "unsigned", (unsigned char )37 , (unsigned char )97 ) ;
new_key ( "union", (unsigned char )36 , (unsigned char )156 ) ;
new_key ( "void", (unsigned char )38 , (unsigned char )97 ) ;
new_key ( "while", (unsigned char )143 , (unsigned char )39 ) ;
new_key ( "class", (unsigned char )6 , (unsigned char )156 ) ;
new_key ( "const", (unsigned char )26 , (unsigned char )97 ) ;
new_key ( "delete", (unsigned char )143 , (unsigned char )9 ) ;
new_key ( "friend", (unsigned char )18 , (unsigned char )97 ) ;
new_key ( "inline", (unsigned char )75 , (unsigned char )97 ) ;
new_key ( "new", (unsigned char )23 , (unsigned char )0 ) ;
new_key ( "operator", (unsigned char )24 , (unsigned char )0 ) ;
new_key ( "overload", (unsigned char )76 , (unsigned char )97 ) ;
new_key ( "private", (unsigned char )174 , (unsigned char )175 ) ;
new_key ( "protected", (unsigned char )79 , (unsigned char )175 ) ;
new_key ( "public", (unsigned char )25 , (unsigned char )175 ) ;
new_key ( "signed", (unsigned char )171 , (unsigned char )97 ) ;
new_key ( "this", (unsigned char )34 , (unsigned char )0 ) ;
new_key ( "virtual", (unsigned char )77 , (unsigned char )97 ) ;
new_key ( "volatile", (unsigned char )170 , (unsigned char )97 ) ;
}
;

# 984 ""
extern char *src_file_name ;
extern char *line_format ;
struct loc last_line ;
char _loc_putline (_au0_this )
# 153 ""
struct loc *_au0_this ;

# 988 ""
{ 
# 989 ""
if ((_au0_this -> _loc_file == 0 )&& (_au0_this -> _loc_line == 0 ))return ;
if ((0 <= _au0_this -> _loc_file )&& (_au0_this -> _loc_file <= Nfile )){ 
# 991 ""
char *_au2_f ;

# 991 ""
_au2_f = (file_name [_au0_this -> _loc_file ]);
if (_au2_f == 0 )_au2_f = (src_file_name ? src_file_name : "");
fprintf ( out_file , (char *)line_format , _au0_this -> _loc_line , _au2_f ) ;
last_line = (*_au0_this );
}
}
;

# 997 ""
char _loc_put (_au0_this , _au0_p )
# 153 ""
struct loc *_au0_this ;

# 997 ""
struct _iobuf *_au0_p ;
{ 
# 999 ""
if ((0 <= _au0_this -> _loc_file )&& (_au0_this -> _loc_file <= Nfile )){ 
# 1000 ""
char *_au2_f ;

# 1000 ""
_au2_f = (file_name [_au0_this -> _loc_file ]);
if (_au2_f == 0 )_au2_f = (src_file_name ? src_file_name : "");
fprintf ( _au0_p , (char *)"\"%s\", line %d: ", _au2_f , _au0_this -> _loc_line ) ;
}
}
;

# 1005 ""
char lxenter (_au0_s , _au0_m )register char *_au0_s ;

# 1005 ""
short _au0_m ;
{ 
# 1007 ""
register int _au1_c ;
while (_au1_c = (*(_au0_s ++ )))(lxmask [_au1_c + 1 ])|= _au0_m ;
}
;

# 1010 ""
char lxget (_au0_c , _au0_m )register int _au0_c ;

# 1010 ""
register int _au0_m ;
{ 
# 1012 ""
(txtmax <= txtfree )? new_buf ( (char )_au0_c ) : (((int )((*(txtfree ++ ))= _au0_c )));
while (( (_au0_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )),
# 1013 ""
((lxmask [_au0_c + 1 ])& _au0_m )) )(txtmax <= txtfree )? new_buf ( (char )_au0_c ) : (((int )((*(txtfree ++ ))= _au0_c )));
ungetc ( _au0_c , in_file ) ;
(txtmax <= txtfree )? new_buf ( '\0' ) : (((int )((*(txtfree ++ ))= '\0' )));
}
;

# 1017 ""
struct LXDOPE {	/* sizeof LXDOPE == 8 */

# 1018 ""
short _LXDOPE_lxch ;
short _LXDOPE_lxact ;
TOK _LXDOPE_lxtok ;
};
struct LXDOPE lxdope [34]= { '$' , 0 , 0 , '_' , 1 , 0 , '0' , 2 , 0 , ' ' , 10 ,
# 1021 ""
0 , '\n' , 11 , 0 , '"' , 4 , 0 , '\'' , 5 , 0 , '`' , 6 , 0 , '(' ,
# 1021 ""
14 , 40 , ')' , 15 , 41 , '{' , 12 , 73 , '}' , 13 , 74 , '[' , 3 , 42 ,
# 1021 ""
']' , 3 , 43 , '*' , 26 , 50 , '?' , 3 , 68 , ':' , 28 , 69 , '+' , 27 ,
# 1021 ""
54 , '-' , 25 , 55 , '/' , 7 , 51 , '%' , 23 , 53 , '&' , 22 , 52 , '|' ,
# 1021 ""
21 , 65 , '^' , 20 , 64 , '!' , 24 , 46 , '~' , 3 , 47 , ',' , 3 , 71 ,
# 1021 ""
';' , 3 , 72 , '.' , 8 , 45 , '<' , 18 , 58 , '>' , 19 , 60 , '=' , 17 ,
# 1021 ""
70 , '#' , 29 , 0 , - 1 , 16 , 0 } ;

# 1057 ""
static struct LXDOPE *lxcp [129];
char lex_init ()
# 1059 ""
{ 
# 1060 ""
register struct LXDOPE *_au1_p ;
register int _au1_i ;
register char *_au1_cp ;
for(_au1_i = 0 ;_au1_i <= 128 ;_au1_i ++ ) (lxmask [_au1_i ])= 0 ;
lxenter ( "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_", (short )01 ) ;
lxenter ( "0123456789", (short )02 ) ;
lxenter ( "0123456789abcdefABCDEF", (short )010 ) ;
lxenter ( " \t\r\b\f\013", (short )020 ) ;
(lxmask [47])|= 040 ;
for(_au1_i = 0 ;_au1_i <= 128 ;++ _au1_i ) (lxcp [_au1_i ])= lxdope ;
for(_au1_p = lxdope ;;++ _au1_p ) { 
# 1071 ""
(lxcp [_au1_p -> _LXDOPE_lxch + 1 ])= _au1_p ;
if (_au1_p -> _LXDOPE_lxch < 0 )break ;
}
_au1_cp = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
while (*_au1_cp )(lxcp [(*(_au1_cp ++ ))+ 1 ])= (& (lxdope [1 ]));
_au1_cp = "123456789";
while (*_au1_cp )(lxcp [(*(_au1_cp ++ ))+ 1 ])= (& (lxdope [2 ]));
_au1_cp = "\t\b\r\f\013";
while (*_au1_cp )(lxcp [(*(_au1_cp ++ ))+ 1 ])= (& (lxdope [3 ]));
(file_name [0 ])= src_file_name ;
curloc . _loc_line = 1 ;
ktbl_init ( ) ;
lex_clear ( ) ;
saved = lxtitle ( ) ;
}
;

# 1086 ""
extern char lex_clear ()
# 1087 ""
{ 
# 1088 ""
struct buf *_au1_p ;

# 1088 ""
_au1_p = bufhead ;
bufhead = 0 ;
while (_au1_p ){ 
# 1091 ""
struct buf *_au2_pp ;

# 1091 ""
_au2_pp = _au1_p ;
_au1_p = _au1_p -> _buf_next ;
_au2_pp -> _buf_next = freebuf ;
freebuf = _au2_pp ;
}
txtstart = (txtfree = inbuf );
txtmax = (& (inbuf [8183]));
}
;

# 1099 ""
int int_val (_au0_hex )char _au0_hex ;
{ 
# 1101 ""
switch (_au0_hex ){ 
# 1102 ""
case '0' : case '1' : case '2' : case '3' : case '4' : 
# 1103 ""
case
# 1103 ""
'5' : case '6' : case '7' : case '8' : case '9' : 
# 1104 ""
return (_au0_hex - '0' );
case 'a' : case 'b' : case 'c' : case 'd' : case 'e' : case 'f' : 
# 1106 ""
return ((_au0_hex -
# 1106 ""
'a' )+ 10 );
case 'A' : case 'B' : case 'C' : case 'D' : case 'E' : case 'F' : 
# 1108 ""
return ((_au0_hex -
# 1108 ""
'A' )+ 10 );
}
}
;

# 1111 ""
char hex_to_oct ()
# 1112 ""
{ 
# 1113 ""
int _au1_i ;
int _au1_c ;

# 1113 ""
_au1_i = 0 ;

# 1115 ""
_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if ((lxmask [_au1_c + 1 ])& 010 ){ 
# 1117 ""
_au1_i = int_val ( (char )_au1_c ) ;
_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if ((lxmask [_au1_c + 1 ])& 010 ){ 
# 1120 ""
_au1_i = ((_au1_i << 4 )+ int_val ( (char )_au1_c ) );
_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if ((lxmask [_au1_c + 1 ])& 010 )
# 1123 ""
_au1_i = ((_au1_i << 4 )+ int_val ( (char )_au1_c ) );
else 
# 1125 ""
ungetc ( _au1_c , in_file ) ;
}
else 
# 1128 ""
ungetc ( _au1_c , in_file ) ;
}
else { 
# 1131 ""
error ( (char *)"hexadecimal digitE after \\x") ;
ungetc ( _au1_c , in_file ) ;
}
_au1_i &= 0377 ;
(txtmax <= txtfree )? new_buf ( (char )('0' + (_au1_i >> 6 ))) : (((int )((*(txtfree ++ ))= ('0' + (_au1_i >> 6 )))));
# 1135 ""

# 1136 ""
(txtmax <= txtfree )? new_buf ( (char )('0' + ((_au1_i & 070 )>> 3 ))) : (((int )((*(txtfree ++ ))= ('0' + ((_au1_i &
# 1136 ""
070 )>> 3 )))));
(txtmax <= txtfree )? new_buf ( (char )('0' + (_au1_i & 7 ))) : (((int )((*(txtfree ++ ))= ('0' + (_au1_i & 7 )))));
# 1137 ""
}
;
char *chconst ()
# 1140 ""
{ 
# 1141 ""
register int _au1_c ;
int _au1_nch ;

# 1142 ""
_au1_nch = 0 ;
(txtmax <= txtfree )? new_buf ( '\'' ) : (((int )((*(txtfree ++ ))= '\'' )));
for(;;) { 
# 1145 ""
char *_au2_p ;
char _au2_cc ;

# 1146 ""
_au2_cc = 0 ;
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
# 1148 ""
case
# 1148 ""
'\'' : 
# 1149 ""
goto ex ;
case -1: 
# 1151 ""
error ( (char *)"eof in char constant") ;
goto ex ;
case '\n' : 
# 1154 ""
error ( (char *)"newline in char constant") ;
goto ex ;
case '\\' : 
# 1157 ""
if (SZ_INT == (_au1_nch ++ ))errorFI_PC__ ( (int )'l' , (char *)"char constant too long") ;
(txtmax <= txtfree )? new_buf ( (char )_au1_c ) : (((int )((*(txtfree ++ ))= _au1_c )));
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
# 1160 ""
case
# 1160 ""
'\n' : 
# 1161 ""
++ curloc . _loc_line ;
default : 
# 1163 ""
(txtmax <= txtfree )? new_buf ( (char )_au1_c ) : (((int )((*(txtfree ++ ))= _au1_c )));
break ;
case '4' : case '5' : case '6' : case '7' : 
# 1166 ""
_au2_p = txtfree ;
_au2_cc = (_au1_c - 4 );
case '0' : case '1' : case '2' : case '3' : 
# 1169 ""
(txtmax <= txtfree )? new_buf ( (char )_au1_c ) :
# 1169 ""
(((int )((*(txtfree ++ ))= _au1_c )));
_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if (((lxmask [_au1_c + 1 ])& 02 )&& (_au1_c < '8' )){ 
# 1172 ""
(txtmax <= txtfree )? new_buf ( (char )_au1_c ) : (((int )((*(txtfree ++
# 1172 ""
))= _au1_c )));
_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if (((lxmask [_au1_c + 1 ])& 02 )&& (_au1_c < '8' )){ 
# 1175 ""
if (_au2_cc )(*_au2_p )= _au2_cc ;
(txtmax <= txtfree )? new_buf ( (char )_au1_c ) : (((int )((*(txtfree ++ ))= _au1_c )));
}
else 
# 1179 ""
ungetc ( _au1_c , in_file ) ;
}
else 
# 1182 ""
ungetc ( _au1_c , in_file ) ;
break ;
case 'x' : 
# 1185 ""
hex_to_oct ( ) ;
break ;
}

# 1187 ""
;
break ;
default : 
# 1190 ""
if (SZ_INT == (_au1_nch ++ ))errorFI_PC__ ( (int )'l' , (char *)"char constant too long") ;
(txtmax <= txtfree )? new_buf ( (char )_au1_c ) : (((int )((*(txtfree ++ ))= _au1_c )));
}
}
ex :
# 1195 ""
(txtmax <= txtfree )? new_buf ( '\'' ) : (((int )((*(txtfree ++ ))= '\'' )));
(txtmax <= txtfree )? new_buf ( '\0' ) : (((int )((*(txtfree ++ ))= '\0' )));
return txtstart ;
}
;

# 1199 ""
char lxcom ()
# 1200 ""
{ 
# 1201 ""
register int _au1_c ;
for(;;) 
# 1203 ""
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
# 1203 ""

# 1204 ""
case -1: 
# 1205 ""
errorFI_PC__ ( (int )'w' , (char *)"eof in comment") ;
return ;
case '\n' : 
# 1208 ""
curloc . _loc_line ++ ;
break ;
case '*' : 
# 1211 ""
if ((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1211 ""
))== '/' )return ;
ungetc ( _au1_c , in_file ) ;
break ;
case '/' : 
# 1215 ""
if ((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1215 ""
))== '*' )errorFI_PC__ ( (int )'w' , (char *)"``/*'' in comment") ;
ungetc ( _au1_c , in_file ) ;
break ;
}
}
;

# 1220 ""
char linecom ()
# 1221 ""
{ 
# 1222 ""
register int _au1_c ;
for(;;) 
# 1224 ""
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
# 1224 ""

# 1225 ""
case -1: 
# 1226 ""
errorFI_PC__ ( (int )'w' , (char *)"eof in comment") ;
return ;
case '\n' : 
# 1229 ""
curloc . _loc_line ++ ;
saved = lxtitle ( ) ;
return ;
}
}
;

# 1234 ""
char eat_whitespace ()
# 1235 ""
{ 
# 1236 ""
for(;;) { 
# 1237 ""
register int _au2_c ;

# 1237 ""
_au2_c = (_au2_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) ));
lx :
# 1239 ""
switch (_au2_c ){ 
# 1240 ""
case -1: 
# 1241 ""
errorFI_PC__ ( (int )'w' , (char *)"unexpected comment") ;
return (char )-1;
case '/' : 
# 1244 ""
switch (_au2_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1244 ""
)){ 
# 1245 ""
case '*' : 
# 1246 ""
lxcom ( ) ;
break ;
case '/' : 
# 1249 ""
linecom ( ) ;
break ;
default : 
# 1252 ""
ungetc ( _au2_c , in_file ) ;
return '/' ;
}
break ;
case '\n' : 
# 1257 ""
++ curloc . _loc_line ;
_au2_c = lxtitle ( ) ;
goto lx ;
case ' ' : 
# 1261 ""
case '\t' : 
# 1262 ""
break ;
default : 
# 1264 ""
return (char )_au2_c ;
}
}
}
;

# 1268 ""
char get_string ()
# 1269 ""
{ 
# 1270 ""
int _au1_lxchar ;
for(;;) 
# 1272 ""
switch (_au1_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
# 1272 ""

# 1273 ""
case '\\' : 
# 1274 ""
(txtmax <= txtfree )? new_buf ( '\\' ) : (((int )((*(txtfree ++ ))= '\\' )));
switch (_au1_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
# 1276 ""
case
# 1276 ""
'\n' : 
# 1277 ""
++ curloc . _loc_line ;
default : 
# 1279 ""
(txtmax <= txtfree )? new_buf ( (char )_au1_lxchar ) : (((int )((*(txtfree ++ ))= _au1_lxchar )));
break ;
case 'x' : 
# 1282 ""
hex_to_oct ( ) ;
break ;
}

# 1284 ""
;
break ;
case '"' : 
# 1287 ""
{ char *_au3_p ;

# 1287 ""
_au3_p = txtstart ;
if ((_au1_lxchar = eat_whitespace ( ) )== '"' ){ 
# 1289 ""
(txtmax <= txtfree )? new_buf ( '\\' ) : (((int )((*(txtfree ++ ))=
# 1289 ""
'\\' )));
(txtmax <= txtfree )? new_buf ( '\n' ) : (((int )((*(txtfree ++ ))= '\n' )));
continue ;
}

# 1292 ""
;
txtstart = _au3_p ;
ungetc ( _au1_lxchar , in_file ) ;
(txtmax <= txtfree )? new_buf ( (char )0 ) : (((int )((*(txtfree ++ ))= 0 )));
return ;
}
case '\n' : 
# 1299 ""
error ( (char *)"newline in string") ;
(txtmax <= txtfree )? new_buf ( (char )0 ) : (((int )((*(txtfree ++ ))= 0 )));
return ;
case -1: 
# 1303 ""
error ( (char *)"eof in string") ;
(txtmax <= txtfree )? new_buf ( (char )0 ) : (((int )((*(txtfree ++ ))= 0 )));
return ;
default : 
# 1307 ""
(txtmax <= txtfree )? new_buf ( (char )_au1_lxchar ) : (((int )((*(txtfree ++ ))= _au1_lxchar )));
}
}
;

# 1310 ""
extern TOK tlex ()
# 1311 ""
{ 
# 1312 ""
TOK _au1_ret ;
Pname _au1_n ;
for(;;) { 
# 1315 ""
register int _au2_lxchar ;
register struct LXDOPE *_au2_p ;

# 1317 ""
union _C12 _au1__Xy_rtFI___global ;

# 1317 ""
union _C12 _au1__Xy_rtFPV___global ;

# 1317 ""
union _C12 _au1__Xy_rt_global ;

# 1317 ""
char *_au0__Xx_rt_global ;

# 1317 ""
union _C12 _au1__Xy_rtFCloc____global ;
txtstart = txtfree ;

# 1318 ""
if (saved ){ 
# 1319 ""
_au2_lxchar = saved ;
saved = 0 ;
}
else 
# 1323 ""
_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
if ((_au2_lxchar + 1 )>= 128 )
# 1325 ""
{ 
# 1744 ""
struct ea _au0__V14 ;

# 1325 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"illegal input character enountered: %d", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_i = ((long )_au2_lxchar )), ((((struct ea *)(&
# 1325 ""
_au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} switch ((_au2_p = (lxcp [_au2_lxchar + 1 ]))-> _LXDOPE_lxact ){ 
# 1327 ""
case 3 : 
# 1328 ""
{ addtok ( _au2_p -> _LXDOPE_lxtok , ( (_au1__Xy_rtFI___global .
# 1328 ""
__C12_t = ((int )_au2_p -> _LXDOPE_lxtok )), _au1__Xy_rtFI___global ) ) ;

# 1328 ""
return _au2_p -> _LXDOPE_lxtok ;
}

# 1328 ""
;
case 16 : 
# 1330 ""
if (br_level || (bl_level + lcount ))
# 1331 ""
{ 
# 1744 ""
struct ea _au0__V15 ;

# 1331 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"'%s' missing at end of input", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)((bl_level + lcount )? "}":
# 1331 ""
")"))), ((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} { addtok ( (unsigned char )0 , ( (_au1__Xy_rtFI___global . __C12_t = ((int )0 )), _au1__Xy_rtFI___global ) ) ;
# 1332 ""
return (unsigned char )0 ;
}

# 1332 ""
;
case 29 : 
# 1334 ""
ungetc ( (int )'#' , in_file ) ;
saved = lxtitle ( ) ;
continue ;
case 0 : 
# 1338 ""
{ if ((' ' <= _au2_lxchar )&& (_au2_lxchar <= '~' ))
# 1339 ""
{ 
# 1744 ""
struct ea _au0__V16 ;

# 1339 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"illegal character '%c' (ignored)", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_i = ((long )_au2_lxchar )), ((((struct ea *)(&
# 1339 ""
_au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1341 ""
{ 
# 1744 ""
struct ea _au0__V17 ;

# 1341 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"illegal character '0%o' (ignored)", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_i = ((long )_au2_lxchar )), ((((struct ea *)(&
# 1341 ""
_au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} continue ;
}
case 1 : 
# 1345 ""
{ 
# 1346 ""
char _au4_ll ;
switch (_au4_ll = _au2_lxchar ){ 
# 1348 ""
case 'L' : 
# 1349 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))&
# 1349 ""
0377 ): _filbuf ( in_file ) )){ 
# 1350 ""
case '\'' : 
# 1351 ""
errorFI_PC__ ( (int )'s' , (char *)"wide character constant") ;
ungetc ( _au2_lxchar , in_file ) ;
continue ;
case '"' : 
# 1355 ""
errorFI_PC__ ( (int )'s' , (char *)"wide character string") ;
ungetc ( _au2_lxchar , in_file ) ;
continue ;
}
ungetc ( _au2_lxchar , in_file ) ;
_au2_lxchar = _au4_ll ;
}
}
lxget ( _au2_lxchar , 3) ;
if (_au1_n = _table_look ( ktbl , txtstart , (unsigned char )0 ) ){ 
# 1365 ""
TOK _au4_x ;

# 1366 ""
union _C12 _au1__Xy_rtFPV___global ;

# 1366 ""
union _C12 _au1__Xy_rtFCloc____global ;

# 1366 ""
union _C12 _au1__Xy_rt_global ;

# 1366 ""
union _C12 _au1__Xy_rtFI___global ;
txtfree = txtstart ;

# 1367 ""
switch (_au4_x = _au1_n -> _node_base ){ 
# 1368 ""
case 123 : 
# 1369 ""
if (bl_level > 1 ){ 
# 1370 ""
Pname _au6_nn ;

# 1370 ""
_au6_nn = _table_look ( ktbl , txtstart , (unsigned char )183 ) ;
if (_au6_nn ){ 
# 1372 ""
_au1_n = _au6_nn ;
}
}
{ addtok ( (unsigned char )123 , ( (_au1__Xy_rtFPV___global . __C12_pn = (((struct name *)((char *)(((struct node *)_au1_n )))))), _au1__Xy_rtFPV___global ) )
# 1375 ""
;

# 1375 ""
return (unsigned char )123 ;
}

# 1375 ""
;
case 143 : 
# 1377 ""
{ addtok ( (unsigned char )_au1_n -> _expr__O4.__C4_syn_class , ( (_au1__Xy_rtFCloc____global . __C12_l = curloc ), _au1__Xy_rtFCloc____global ) )
# 1377 ""
;

# 1377 ""
return (unsigned char )_au1_n -> _expr__O4.__C4_syn_class ;
}

# 1377 ""
;
case 14 : 
# 1379 ""
if ((_au2_lxchar = eat_whitespace ( ) )== '\"' ){ 
# 1380 ""
get_string ( ) ;
{ addtok ( (unsigned char )182 , ( (_au1__Xy_rt_global . __C12_s = txtstart ), _au1__Xy_rt_global ) ) ;

# 1381 ""
return (unsigned char )182 ;
}

# 1381 ""
;
}
ungetc ( _au2_lxchar , in_file ) ;
{ addtok ( (unsigned char )97 , ( (_au1__Xy_rtFI___global . __C12_t = 14 ), _au1__Xy_rtFI___global ) ) ;

# 1384 ""
return (unsigned char )97 ;
}

# 1384 ""
;
case 187 : 
# 1386 ""
case 185 : 
# 1387 ""
{ 
# 1744 ""
struct ea _au0__V18 ;

# 1387 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"%k", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_i = ((long )_au1_n ->
# 1387 ""
_expr__O4.__C4_syn_class )), ((((struct ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
continue ;
default : 
# 1390 ""
{ addtok ( (unsigned char )_au1_n -> _expr__O4.__C4_syn_class , ( (_au1__Xy_rtFI___global . __C12_t = ((int )_au4_x )), _au1__Xy_rtFI___global )
# 1390 ""
) ;

# 1390 ""
return (unsigned char )_au1_n -> _expr__O4.__C4_syn_class ;
}

# 1390 ""
;
} }
}
else 
# 1394 ""
if (bl_level && (_au1_n = _table_look ( ktbl , txtstart , (unsigned char )183 ) ))
# 1396 ""
{ 
# 1397 ""
{ addtok (
# 1397 ""
(unsigned char )123 , ( (_au1__Xy_rtFPV___global . __C12_pn = (((struct name *)((char *)(((struct node *)_au1_n )))))), _au1__Xy_rtFPV___global ) ) ;

# 1397 ""
return (unsigned char )123 ;
}

# 1397 ""
;
}
else 
# 1400 ""
{ addtok ( (unsigned char )80 , ( (_au1__Xy_rt_global . __C12_s = txtstart ), _au1__Xy_rt_global ) ) ;

# 1400 ""
return (unsigned char )80 ;
}

# 1400 ""
;
case 2 : 
# 1402 ""
_au1_ret = 82 ;
if (_au2_lxchar == '0' ){ 
# 1404 ""
(txtmax <= txtfree )? new_buf ( '0' ) : (((int )((*(txtfree ++ ))= '0' )));
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
# 1406 ""
case
# 1406 ""
'l' : 
# 1407 ""
case 'L' : 
# 1408 ""
(txtmax <= txtfree )? new_buf ( 'L' ) : (((int )((*(txtfree ++ ))= 'L' )));
(txtmax <= txtfree )? new_buf ( (char )0 ) : (((int )((*(txtfree ++ ))= 0 )));
{ addtok ( (unsigned char )82 , ( (_au1__Xy_rt_global . __C12_s = txtstart ), _au1__Xy_rt_global ) ) ;

# 1410 ""
return (unsigned char )82 ;
}

# 1410 ""
;
case 'e' : 
# 1412 ""
case 'E' : 
# 1413 ""
goto getfp2 ;
case 'x' : 
# 1415 ""
case 'X' : 
# 1416 ""
lxget ( (int )'X' , 010 ) ;
if ((txtfree - txtstart )< 4 )
# 1418 ""
error ( (char *)"hexadecimal digitX after \"0x\"") ;
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
# 1420 ""
case
# 1420 ""
'l' : 
# 1421 ""
case 'L' : 
# 1422 ""
txtfree -- ;
(txtmax <= txtfree )? new_buf ( 'L' ) : (((int )((*(txtfree ++ ))= 'L' )));
(txtmax <= txtfree )? new_buf ( (char )0 ) : (((int )((*(txtfree ++ ))= 0 )));
break ;
default : 
# 1427 ""
saved = _au2_lxchar ;
}
{ addtok ( (unsigned char )82 , ( (_au1__Xy_rt_global . __C12_s = txtstart ), _au1__Xy_rt_global ) ) ;

# 1429 ""
return (unsigned char )82 ;
}

# 1429 ""
;
case '8' : 
# 1431 ""
case '9' : 
# 1432 ""
{ { 
# 1744 ""
struct ea _au0__V19 ;

# 1432 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%c used as octal digit", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_i = ((long )_au2_lxchar )), ((((struct ea *)(&
# 1432 ""
_au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

# 1433 ""
case '0' : 
# 1434 ""
case '1' : 
# 1435 ""
case '2' : 
# 1436 ""
case '3' : 
# 1437 ""
case '4' : 
# 1438 ""
case '5' : 
# 1439 ""
case
# 1439 ""
'6' : 
# 1440 ""
case '7' : 
# 1441 ""
(txtmax <= txtfree )? new_buf ( (char )_au2_lxchar ) : (((int )((*(txtfree ++ ))= _au2_lxchar )));
ox :
# 1443 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
# 1444 ""
case
# 1444 ""
'8' : 
# 1445 ""
case '9' : 
# 1446 ""
{ { 
# 1744 ""
struct ea _au0__V20 ;

# 1446 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%c used as octal digit", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_i = ((long )_au2_lxchar )), ((((struct ea *)(&
# 1446 ""
_au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

# 1447 ""
case '0' : 
# 1448 ""
case '1' : 
# 1449 ""
case '2' : 
# 1450 ""
case '3' : 
# 1451 ""
case '4' : 
# 1452 ""
case '5' : 
# 1453 ""
case
# 1453 ""
'6' : 
# 1454 ""
case '7' : 
# 1455 ""
(txtmax <= txtfree )? new_buf ( (char )_au2_lxchar ) : (((int )((*(txtfree ++ ))= _au2_lxchar )));
goto ox ;
case 'l' : 
# 1458 ""
case 'L' : 
# 1459 ""
(txtmax <= txtfree )? new_buf ( 'L' ) : (((int )((*(txtfree ++ ))= 'L' )));
(txtmax <= txtfree )? new_buf ( (char )0 ) : (((int )((*(txtfree ++ ))= 0 )));
break ;
default : 
# 1463 ""
(txtmax <= txtfree )? new_buf ( (char )0 ) : (((int )((*(txtfree ++ ))= 0 )));
saved = _au2_lxchar ;
}
{ addtok ( (unsigned char )82 , ( (_au1__Xy_rt_global . __C12_s = txtstart ), _au1__Xy_rt_global ) ) ;

# 1466 ""
return (unsigned char )82 ;
}

# 1466 ""
;
case '.' : 
# 1468 ""
lxget ( (int )'.' , 02 ) ;
goto getfp ;
default : 
# 1471 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )86 , ( (_au1__Xy_rtFI___global . __C12_t = ((int )0 )), _au1__Xy_rtFI___global ) ) ;

# 1472 ""
return (unsigned char )86 ;
}

# 1472 ""
;
}
}
else 
# 1476 ""
lxget ( _au2_lxchar , 02 ) ;
if ((_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) ))== '.' ){
# 1477 ""

# 1478 ""
txtfree -- ;
lxget ( (int )'.' , 02 ) ;
getfp :
# 1481 ""
_au1_ret = 83 ;
_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) );
}

# 1483 ""
;
switch (_au2_lxchar ){ 
# 1485 ""
case 'f' : 
# 1486 ""
case 'F' : 
# 1487 ""
txtfree -- ;
(txtmax <= txtfree )? new_buf ( 'F' ) : (((int )((*(txtfree ++ ))= 'F' )));
break ;
case 'e' : 
# 1491 ""
case 'E' : 
# 1492 ""
txtfree -- ;
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
# 1494 ""
case
# 1494 ""
'-' : 
# 1495 ""
case '+' : 
# 1496 ""
(txtmax <= txtfree )? new_buf ( 'e' ) : (((int )((*(txtfree ++ ))= 'e' )));
break ;
default : 
# 1499 ""
ungetc ( _au2_lxchar , in_file ) ;
_au2_lxchar = 'e' ;
}

# 1501 ""
;
getfp2 :
# 1503 ""
lxget ( _au2_lxchar , 02 ) ;
_au1_ret = 83 ;
break ;
case 'u' : 
# 1507 ""
case 'U' : 
# 1508 ""
if (_au1_ret == 83 ){ 
# 1744 ""
struct ea _au0__V21 ;

# 1508 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%c suffix for floating constant", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_i = ((long )_au2_lxchar )), ((((struct ea *)(&
# 1508 ""
_au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} case 'l' : 
# 1510 ""
case 'L' : 
# 1511 ""
txtfree -- ;
(txtmax <= txtfree )? new_buf ( (char )_au2_lxchar ) : (((int )((*(txtfree ++ ))= _au2_lxchar )));
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){ 
# 1514 ""
case
# 1514 ""
'l' : 
# 1515 ""
case 'L' : 
# 1516 ""
case 'u' : 
# 1517 ""
case 'U' : 
# 1518 ""
(txtmax <= txtfree )? new_buf ( (char )_au2_lxchar ) : (((int
# 1518 ""
)((*(txtfree ++ ))= _au2_lxchar )));
break ;
default : 
# 1521 ""
saved = _au2_lxchar ;
}
break ;
default : 
# 1525 ""
saved = _au2_lxchar ;
}

# 1526 ""
;
(txtmax <= txtfree )? new_buf ( (char )0 ) : (((int )((*(txtfree ++ ))= 0 )));
{ addtok ( _au1_ret , ( (_au1__Xy_rt_global . __C12_s = txtstart ), _au1__Xy_rt_global ) ) ;

# 1528 ""
return _au1_ret ;
}

# 1528 ""
;
case 8 : 
# 1530 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1530 ""
)){ 
# 1531 ""
case '.' : 
# 1532 ""
if ((_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf (
# 1532 ""
in_file ) ))!= '.' ){ 
# 1533 ""
error ( (char *)"token .. ?") ;
saved = _au2_lxchar ;
}
{ addtok ( (unsigned char )155 , ( (_au1__Xy_rtFI___global . __C12_t = ((int )0 )), _au1__Xy_rtFI___global ) ) ;

# 1536 ""
return (unsigned char )155 ;
}

# 1536 ""
;
case '*' : 
# 1538 ""
{ addtok ( (unsigned char )180 , ( (_au1__Xy_rtFI___global . __C12_t = 45 ), _au1__Xy_rtFI___global ) ) ;
# 1538 ""
return (unsigned char )180 ;
}

# 1538 ""
;
}
if ((lxmask [_au2_lxchar + 1 ])& 02 ){ 
# 1541 ""
ungetc ( _au2_lxchar , in_file ) ;
lxget ( (int )'.' , 02 ) ;
goto getfp ;
}
saved = _au2_lxchar ;
{ addtok ( (unsigned char )45 , ( (_au1__Xy_rtFI___global . __C12_t = ((int )0 )), _au1__Xy_rtFI___global ) ) ;

# 1546 ""
return (unsigned char )45 ;
}

# 1546 ""
;
case 4 : 
# 1548 ""
get_string ( ) ;
{ addtok ( (unsigned char )81 , ( (_au1__Xy_rt_global . __C12_s = txtstart ), _au1__Xy_rt_global ) ) ;

# 1549 ""
return (unsigned char )81 ;
}

# 1549 ""
;
case 5 : 
# 1551 ""
{ addtok ( (unsigned char )84 , ( (_au0__Xx_rt_global = chconst ( ) ), ( (_au1__Xy_rt_global .
# 1551 ""
__C12_s = _au0__Xx_rt_global ), _au1__Xy_rt_global ) ) ) ;

# 1551 ""
return (unsigned char )84 ;
}

# 1551 ""
;
case 6 : 
# 1553 ""
{ 
# 1554 ""
register int _au4_i ;
int _au4_j ;

# 1556 ""
union _C12 _au1__Xy_rt_global ;
(txtmax <= txtfree )? new_buf ( '`' ) : (((int )((*(txtfree ++ ))= '`' )));

# 1557 ""
for(_au4_i = 0 ;_au4_i < 7 ;++ _au4_i ) { 
# 1558 ""
(txtmax <= txtfree )? new_buf ( (char )(_au4_j = (((-- in_file -> __iobuf__cnt )>= 0 )?
# 1558 ""
((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) ))) : (((int )((*(txtfree ++ ))= (_au4_j = (((-- in_file ->
# 1558 ""
__iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )))));
if (_au4_j == '`' )break ;
}
(txtmax <= txtfree )? new_buf ( (char )0 ) : (((int )((*(txtfree ++ ))= 0 )));
if (6 < _au4_i )
# 1563 ""
errorFI_PC__ ( (int )'l' , (char *)"bcd constant exceeds 6 characters") ;
{ addtok ( (unsigned char )84 , ( (_au1__Xy_rt_global . __C12_s = txtstart ), _au1__Xy_rt_global ) ) ;

# 1564 ""
return (unsigned char )84 ;
}

# 1564 ""
;
}
case 7 : 
# 1567 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1567 ""
)){ 
# 1568 ""
case '*' : 
# 1569 ""
lxcom ( ) ;
break ;
case '/' : 
# 1572 ""
linecom ( ) ;
break ;
case '=' : 
# 1575 ""
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFI___global . __C12_t = 129 ), _au1__Xy_rtFI___global ) ) ;
# 1575 ""
return (unsigned char )90 ;
}

# 1575 ""
;
default : 
# 1577 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )93 , ( (_au1__Xy_rtFI___global . __C12_t = 51 ), _au1__Xy_rtFI___global ) ) ;

# 1578 ""
return (unsigned char )93 ;
}

# 1578 ""
;
}
case 10 : 
# 1581 ""
continue ;
case 11 : 
# 1583 ""
++ curloc . _loc_line ;
saved = lxtitle ( ) ;
continue ;
case 12 : 
# 1587 ""
if (50 <= (bl_level ++ )){ 
# 1588 ""
errorFI_PC__ ( (int )'l' , (char *)"blocks too deeply nested") ;
ext ( 3 ) ;
}
{ addtok ( (unsigned char )73 , ( (_au1__Xy_rtFCloc____global . __C12_l = curloc ), _au1__Xy_rtFCloc____global ) ) ;

# 1591 ""
return (unsigned char )73 ;
}

# 1591 ""
;
case 13 : 
# 1593 ""
if ((lcount + (bl_level -- ))<= 0 ){ 
# 1594 ""
error ( (char *)"unexpected '}'") ;
bl_level = 0 ;
}
{ addtok ( (unsigned char )74 , ( (_au1__Xy_rtFCloc____global . __C12_l = curloc ), _au1__Xy_rtFCloc____global ) ) ;

# 1597 ""
return (unsigned char )74 ;
}

# 1597 ""
;
case 14 : 
# 1599 ""
br_level ++ ;
{ addtok ( (unsigned char )40 , ( (_au1__Xy_rtFI___global . __C12_t = ((int )0 )), _au1__Xy_rtFI___global ) ) ;

# 1600 ""
return (unsigned char )40 ;
}

# 1600 ""
;
case 15 : 
# 1602 ""
if ((br_level -- )<= 0 ){ 
# 1603 ""
error ( (char *)"unexpected ')'") ;
br_level = 0 ;
}
{ addtok ( (unsigned char )41 , ( (_au1__Xy_rtFI___global . __C12_t = ((int )0 )), _au1__Xy_rtFI___global ) ) ;

# 1606 ""
return (unsigned char )41 ;
}

# 1606 ""
;
case 17 : 
# 1608 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1608 ""
)){ 
# 1609 ""
case '=' : 
# 1610 ""
{ addtok ( (unsigned char )92 , ( (_au1__Xy_rtFI___global . __C12_t = 62 ), _au1__Xy_rtFI___global ) )
# 1610 ""
;

# 1610 ""
return (unsigned char )92 ;
}

# 1610 ""
;
default : 
# 1612 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )70 , ( (_au1__Xy_rtFI___global . __C12_t = 70 ), _au1__Xy_rtFI___global ) ) ;

# 1613 ""
return (unsigned char )70 ;
}

# 1613 ""
;
}
case 28 : 
# 1616 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1616 ""
)){ 
# 1617 ""
case ':' : 
# 1618 ""
{ addtok ( (unsigned char )160 , ( (_au1__Xy_rtFI___global . __C12_t = ((int )0 )), _au1__Xy_rtFI___global )
# 1618 ""
) ;

# 1618 ""
return (unsigned char )160 ;
}

# 1618 ""
;
case '=' : 
# 1620 ""
error ( (char *)"':=' is not a c++ operator") ;
{ addtok ( (unsigned char )70 , ( (_au1__Xy_rtFI___global . __C12_t = 70 ), _au1__Xy_rtFI___global ) ) ;

# 1621 ""
return (unsigned char )70 ;
}

# 1621 ""
;
default : 
# 1623 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )69 , ( (_au1__Xy_rtFI___global . __C12_t = 69 ), _au1__Xy_rtFI___global ) ) ;

# 1624 ""
return (unsigned char )69 ;
}

# 1624 ""
;
}
case 24 : 
# 1627 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1627 ""
)){ 
# 1628 ""
case '=' : 
# 1629 ""
{ addtok ( (unsigned char )92 , ( (_au1__Xy_rtFI___global . __C12_t = 63 ), _au1__Xy_rtFI___global ) )
# 1629 ""
;

# 1629 ""
return (unsigned char )92 ;
}

# 1629 ""
;
default : 
# 1631 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )46 , ( (_au1__Xy_rtFI___global . __C12_t = 46 ), _au1__Xy_rtFI___global ) ) ;

# 1632 ""
return (unsigned char )46 ;
}

# 1632 ""
;
}
case 19 : 
# 1635 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1635 ""
)){ 
# 1636 ""
case '>' : 
# 1637 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf (
# 1637 ""
in_file ) )){ 
# 1638 ""
case '=' : 
# 1639 ""
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFI___global . __C12_t = 135 ), _au1__Xy_rtFI___global )
# 1639 ""
) ;

# 1639 ""
return (unsigned char )90 ;
}

# 1639 ""
;
break ;
default : 
# 1642 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )94 , ( (_au1__Xy_rtFI___global . __C12_t = 57 ), _au1__Xy_rtFI___global ) ) ;

# 1643 ""
return (unsigned char )94 ;
}

# 1643 ""
;
}
case '=' : 
# 1646 ""
{ addtok ( (unsigned char )91 , ( (_au1__Xy_rtFI___global . __C12_t = 61 ), _au1__Xy_rtFI___global ) ) ;
# 1646 ""
return (unsigned char )91 ;
}

# 1646 ""
;
default : 
# 1648 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )91 , ( (_au1__Xy_rtFI___global . __C12_t = 60 ), _au1__Xy_rtFI___global ) ) ;

# 1649 ""
return (unsigned char )91 ;
}

# 1649 ""
;
}
case 18 : 
# 1652 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1652 ""
)){ 
# 1653 ""
case '<' : 
# 1654 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf (
# 1654 ""
in_file ) )){ 
# 1655 ""
case '=' : 
# 1656 ""
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFI___global . __C12_t = 134 ), _au1__Xy_rtFI___global )
# 1656 ""
) ;

# 1656 ""
return (unsigned char )90 ;
}

# 1656 ""
;
default : 
# 1658 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )94 , ( (_au1__Xy_rtFI___global . __C12_t = 56 ), _au1__Xy_rtFI___global ) ) ;

# 1659 ""
return (unsigned char )94 ;
}

# 1659 ""
;
}
case '=' : 
# 1662 ""
{ addtok ( (unsigned char )91 , ( (_au1__Xy_rtFI___global . __C12_t = 59 ), _au1__Xy_rtFI___global ) ) ;
# 1662 ""
return (unsigned char )91 ;
}

# 1662 ""
;
default : 
# 1664 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )91 , ( (_au1__Xy_rtFI___global . __C12_t = 58 ), _au1__Xy_rtFI___global ) ) ;

# 1665 ""
return (unsigned char )91 ;
}

# 1665 ""
;
}
case 22 : 
# 1668 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1668 ""
)){ 
# 1669 ""
case '&' : 
# 1670 ""
{ addtok ( (unsigned char )66 , ( (_au1__Xy_rtFI___global . __C12_t = 66 ), _au1__Xy_rtFI___global ) )
# 1670 ""
;

# 1670 ""
return (unsigned char )66 ;
}

# 1670 ""
;
case '=' : 
# 1672 ""
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFI___global . __C12_t = 131 ), _au1__Xy_rtFI___global ) ) ;
# 1672 ""
return (unsigned char )90 ;
}

# 1672 ""
;
default : 
# 1674 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )52 , ( (_au1__Xy_rtFI___global . __C12_t = 52 ), _au1__Xy_rtFI___global ) ) ;

# 1675 ""
return (unsigned char )52 ;
}

# 1675 ""
;
}
case 21 : 
# 1678 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1678 ""
)){ 
# 1679 ""
case '|' : 
# 1680 ""
{ addtok ( (unsigned char )67 , ( (_au1__Xy_rtFI___global . __C12_t = 67 ), _au1__Xy_rtFI___global ) )
# 1680 ""
;

# 1680 ""
return (unsigned char )67 ;
}

# 1680 ""
;
case '=' : 
# 1682 ""
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFI___global . __C12_t = 132 ), _au1__Xy_rtFI___global ) ) ;
# 1682 ""
return (unsigned char )90 ;
}

# 1682 ""
;
default : 
# 1684 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )65 , ( (_au1__Xy_rtFI___global . __C12_t = 65 ), _au1__Xy_rtFI___global ) ) ;

# 1685 ""
return (unsigned char )65 ;
}

# 1685 ""
;
}
case 20 : 
# 1688 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1688 ""
)){ 
# 1689 ""
case '=' : 
# 1690 ""
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFI___global . __C12_t = 133 ), _au1__Xy_rtFI___global ) )
# 1690 ""
;

# 1690 ""
return (unsigned char )90 ;
}

# 1690 ""
;
default : 
# 1692 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )64 , ( (_au1__Xy_rtFI___global . __C12_t = 64 ), _au1__Xy_rtFI___global ) ) ;

# 1693 ""
return (unsigned char )64 ;
}

# 1693 ""
;
}
case 27 : 
# 1696 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1696 ""
)){ 
# 1697 ""
case '=' : 
# 1698 ""
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFI___global . __C12_t = 126 ), _au1__Xy_rtFI___global ) )
# 1698 ""
;

# 1698 ""
return (unsigned char )90 ;
}

# 1698 ""
;
case '+' : 
# 1700 ""
{ addtok ( (unsigned char )95 , ( (_au1__Xy_rtFI___global . __C12_t = 48 ), _au1__Xy_rtFI___global ) ) ;
# 1700 ""
return (unsigned char )95 ;
}

# 1700 ""
;
default : 
# 1702 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )54 , ( (_au1__Xy_rtFI___global . __C12_t = 54 ), _au1__Xy_rtFI___global ) ) ;

# 1703 ""
return (unsigned char )54 ;
}

# 1703 ""
;
}
case 25 : 
# 1706 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1706 ""
)){ 
# 1707 ""
case '=' : 
# 1708 ""
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFI___global . __C12_t = 127 ), _au1__Xy_rtFI___global ) )
# 1708 ""
;

# 1708 ""
return (unsigned char )90 ;
}

# 1708 ""
;
case '-' : 
# 1710 ""
{ addtok ( (unsigned char )95 , ( (_au1__Xy_rtFI___global . __C12_t = 49 ), _au1__Xy_rtFI___global ) ) ;
# 1710 ""
return (unsigned char )95 ;
}

# 1710 ""
;
case '>' : 
# 1712 ""
if ((_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1712 ""
))== '*' )
# 1713 ""
{ { addtok ( (unsigned char )180 , ( (_au1__Xy_rtFI___global . __C12_t = 44 ), _au1__Xy_rtFI___global ) ) ;
# 1713 ""
return (unsigned char )180 ;
}

# 1713 ""
;
}
else saved = _au2_lxchar ;
{ addtok ( (unsigned char )44 , ( (_au1__Xy_rtFI___global . __C12_t = 44 ), _au1__Xy_rtFI___global ) ) ;

# 1716 ""
return (unsigned char )44 ;
}

# 1716 ""
;
default : 
# 1718 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )55 , ( (_au1__Xy_rtFI___global . __C12_t = 55 ), _au1__Xy_rtFI___global ) ) ;

# 1719 ""
return (unsigned char )55 ;
}

# 1719 ""
;
}
case 26 : 
# 1722 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1722 ""
)){ 
# 1723 ""
case '=' : 
# 1724 ""
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFI___global . __C12_t = 128 ), _au1__Xy_rtFI___global ) )
# 1724 ""
;

# 1724 ""
return (unsigned char )90 ;
}

# 1724 ""
;
case '/' : 
# 1726 ""
errorFI_PC__ ( (int )'w' , (char *)"*/ not as end of comment") ;
default : 
# 1728 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )50 , ( (_au1__Xy_rtFI___global . __C12_t = 50 ), _au1__Xy_rtFI___global ) ) ;

# 1729 ""
return (unsigned char )50 ;
}

# 1729 ""
;
}
case 23 : 
# 1732 ""
switch (_au2_lxchar = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1732 ""
)){ 
# 1733 ""
case '=' : 
# 1734 ""
{ addtok ( (unsigned char )90 , ( (_au1__Xy_rtFI___global . __C12_t = 130 ), _au1__Xy_rtFI___global ) )
# 1734 ""
;

# 1734 ""
return (unsigned char )90 ;
}

# 1734 ""
;
default : 
# 1736 ""
saved = _au2_lxchar ;
{ addtok ( (unsigned char )93 , ( (_au1__Xy_rtFI___global . __C12_t = 53 ), _au1__Xy_rtFI___global ) ) ;

# 1737 ""
return (unsigned char )93 ;
}

# 1737 ""
;
}
default : 
# 1740 ""
{ { 
# 1744 ""
struct ea _au0__V22 ;

# 1744 ""
struct ea _au0__V23 ;

# 1740 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"lex act==%d getc()->%d", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)_au2_p )),
# 1740 ""
((((struct ea *)(& _au0__V22 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_i = ((long )_au2_lxchar )),
# 1740 ""
((((struct ea *)(& _au0__V23 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}

# 1742 ""
errorFI_PC__ ( (int )'i' , (char *)"lex, main switch") ;
}
}
;

# 1745 ""
static int lxtitle ()
# 1746 ""
{ 
# 1747 ""
register int _au1_c ;
for(;;) 
# 1749 ""
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
# 1749 ""

# 1750 ""
default : 
# 1751 ""
return _au1_c ;
case '\n' : 
# 1753 ""
curloc . _loc_line ++ ;
ll :
# 1755 ""
break ;
case '#' : 
# 1757 ""
{ int _au3_cl ;

# 1757 ""
_au3_cl = curloc . _loc_line ;
curloc . _loc_line = 0 ;
for(;;) 
# 1760 ""
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
# 1760 ""

# 1761 ""
case '"' : 
# 1762 ""
txtstart = txtfree ;
for(;;) 
# 1764 ""
switch (_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) )){
# 1764 ""

# 1765 ""
case '"' : 
# 1766 ""
(txtmax <= txtfree )? new_buf ( '\0' ) : (((int )((*(txtfree ++ ))= '\0' )));
while ((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) ))!= '\n' );
# 1767 ""

# 1768 ""
if (*txtstart ){ 
# 1769 ""
char *_au6_fn ;
if (curr_file == 0 ){ 
# 1771 ""
if ((_au6_fn = (file_name [0 ]))&& (strcmp ( (char *)txtstart , (char *)_au6_fn ) != 0 ))
# 1772 ""
{ 
# 1773 ""
if
# 1773 ""
(508< (++ Nfile ))errorFI_PC__ ( (int )'i' , (char *)"fileN buffer overflow") ;
if (127 < (++ curr_file ))errorFI_PC__ ( (int )'i' , (char *)"fileN stack overflow") ;
(file_stack [curr_file ])= Nfile ;
{ char *_au8_p1 ;

# 1776 ""
_au8_p1 = (((char *)_new ( (long )((sizeof (char ))* (txtfree - txtstart ))) ));
(strcpy ( _au8_p1 , (char *)txtstart ) );
(file_name [Nfile ])= _au8_p1 ;
}
}
else 
# 1780 ""
{ }
}
else 
# 1783 ""
if ((_au6_fn = (file_name [file_stack [curr_file ]]))&& (strcmp ( (char *)txtstart , (char *)_au6_fn ) == 0 ))
# 1784 ""
{ }
else
# 1785 ""

# 1786 ""
if ((_au6_fn = (file_name [file_stack [curr_file - 1 ]]))&& (strcmp ( (char *)txtstart , (char *)_au6_fn ) == 0 ))
# 1787 ""
{ 
# 1788 ""
curr_file -- ;
}
else { 
# 1791 ""
if (508< (Nfile ++ ))errorFI_PC__ ( (int )'i' , (char *)"fileN buffer overflow") ;
if (127 < (curr_file ++ ))errorFI_PC__ ( (int )'i' , (char *)"fileN stack overflow") ;
(file_stack [curr_file ])= Nfile ;
{ char *_au7_p ;

# 1794 ""
_au7_p = (((char *)_new ( (long )((sizeof (char ))* (txtfree - txtstart ))) ));
(strcpy ( _au7_p , (char *)txtstart ) );
(file_name [Nfile ])= _au7_p ;
}
}
}
else 
# 1799 ""
{ 
# 1800 ""
curr_file = 0 ;
}
txtfree = txtstart ;
curloc . _loc_file = (file_stack [curr_file ]);
goto ll ;
case '\n' : 
# 1806 ""
error ( (char *)"unexpected end of line on '# line'") ;
default : 
# 1808 ""
(txtmax <= txtfree )? new_buf ( (char )_au1_c ) : (((int )((*(txtfree ++ ))= _au1_c )));
}
case ' ' : 
# 1811 ""
break ;
case '0' : 
# 1813 ""
case '1' : 
# 1814 ""
case '2' : 
# 1815 ""
case '3' : 
# 1816 ""
case '4' : 
# 1817 ""
case '5' : 
# 1818 ""
case '6' :
# 1818 ""

# 1819 ""
case '7' : 
# 1820 ""
case '8' : 
# 1821 ""
case '9' : 
# 1822 ""
curloc . _loc_line = (((curloc . _loc_line * 10 )+ _au1_c )- '0' );
break ;
case 'l' : 
# 1825 ""
if ((((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file )
# 1825 ""
))== 'i' )&& ((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) ))==
# 1825 ""
'n' ))&& ((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) ))== 'e' ))break
# 1825 ""
;
case '\n' : 
# 1827 ""
_loc_putline ( & curloc ) ;
goto ll ;
default : 
# 1830 ""
{ char *_au5_p ;

# 1830 ""
_au5_p = (txtstart + 1 );
curloc . _loc_line = _au3_cl ;
(txtmax <= txtfree )? new_buf ( '#' ) : (((int )((*(txtfree ++ ))= '#' )));
(txtmax <= txtfree )? new_buf ( (char )_au1_c ) : (((int )((*(txtfree ++ ))= _au1_c )));
while ((_au1_c = (((-- in_file -> __iobuf__cnt )>= 0 )? ((*(in_file -> __iobuf__ptr ++ ))& 0377 ): _filbuf ( in_file ) ))!= '\n' )(txtmax <=
# 1834 ""
txtfree )? new_buf ( (char )_au1_c ) : (((int )((*(txtfree ++ ))= _au1_c )));
(txtmax <= txtfree )? new_buf ( '\0' ) : (((int )((*(txtfree ++ ))= '\0' )));
if (strncmp ( (char *)_au5_p , (char *)"pragma", 6 ) == 0 ){ 
# 1837 ""
_au5_p += 6 ;
while (((*_au5_p )== ' ' )|| ((*_au5_p )== '\t' ))_au5_p ++ ;
if (strncmp ( (char *)_au5_p , (char *)"linkage", 7 ) == 0 ){ 
# 1840 ""
if (bl_level )error ( (char *)"linkage pragma inside block") ;
# 1840 ""

# 1841 ""
_au5_p += 7 ;
while (((*_au5_p )== ' ' )|| ((*_au5_p )== '\t' ))_au5_p ++ ;
set_linkage ( _au5_p ) ;
}
else 
# 1846 ""
fprintf ( out_file , (char *)"\n%s\n", txtstart ) ;
}
else 
# 1849 ""
fprintf ( out_file , (char *)"\n%s\n", txtstart ) ;
txtstart = txtfree ;
curloc . _loc_line ++ ;
goto ll ;
}
}
}
}
}
;

/* the end */
