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
Pname new_fct ;
Pname del_fct ;
Pname vec_new_fct ;
Pname vec_del_fct ;
Pstmt del_list ;
Pstmt break_del_list ;
Pstmt continue_del_list ;
Pname curr_fct ;
Pexpr init_list ;
Pexpr one ;
Ptype Pfct_type ;
Ptype Pvptr_type ;
Pbase mptr_type ;
Ptype size_t_type ;
Pexpr cdvec ();
Pstmt trim_tail ();
Pname find_vptr ();
char *get_classname ();
char *drop_classname ();
struct loc no_where ;
int imeasure = 0 ;
static Pclass topclass ;
char simpl_init ()
# 826 ""
{ 
# 827 ""
char *_au1_ns ;
char *_au1_ds ;

# 830 ""
Pname _au1_nw ;

# 832 ""
Pname _au1_a ;

# 837 ""
Pname _au1_dl ;

# 844 ""
Pname _au1_vn ;
Pname _au1_vd ;

# 848 ""
Pname _au1_al ;

# 908 ""
Pname _au1_b ;

# 909 ""
struct ival *_au0__Xthis__ctor_ival ;

# 909 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 827 ""
_au1_ns = oper_name ( (unsigned char )23 ) ;
_au1_ds = oper_name ( (unsigned char )9 ) ;
size_t_type = (struct type *)((_type_tsizeof ( Pvoid_type ) > _type_tsizeof ( (struct type *)uint_type ) )? ulong_type : uint_type );
_au1_nw = (struct name *)_name__ctor ( (struct name *)0 , _au1_ns ) ;
_au1_nw -> _name_n_oper = 23 ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = size_t_type ;
_au1_nw -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , Pvoid_type , _au1_a , (unsigned char )1 ) ;
new_fct = _name_dcl ( _au1_nw , gtbl , (unsigned char )14 ) ;
_name__dtor ( _au1_nw , 1) ;
_au1_dl = (struct name *)_name__ctor ( (struct name *)0 , _au1_ds ) ;
_au1_dl -> _name_n_oper = 9 ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = Pvoid_type ;
_au1_dl -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)void_type , _au1_a , (unsigned char )1 ) ;
del_fct = _name_dcl ( _au1_dl , gtbl , (unsigned char )14 ) ;
_name__dtor ( _au1_dl , 1) ;
_au1_vn = (struct name *)_name__ctor ( (struct name *)0 , "__vec_new") ;

# 844 ""
_au1_vd = (struct name *)_name__ctor ( (struct name *)0 , "__vec_delete") ;

# 846 ""
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = Pvoid_type ;
_au1_al = _au1_a ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au1_a -> _name_n_list = _au1_al ;
_au1_al = _au1_a ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au1_a -> _name_n_list = _au1_al ;
_au1_al = _au1_a ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = Pvoid_type ;
_au1_a -> _name_n_list = _au1_al ;
_au1_al = _au1_a ;
vec_new_fct = _table_insert ( gtbl , _au1_vn , (unsigned char )0 ) ;
_name__dtor ( _au1_vn , 1) ;
vec_new_fct -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , Pvoid_type , _au1_al , (unsigned char )1 ) ;
vec_new_fct -> _name_n_scope = 14 ;
vec_new_fct -> _node_permanent = 1 ;
vec_new_fct -> _expr__O4.__C4_tp -> _node_permanent = 1 ;
( (vec_new_fct -> _name_n_used ++ )) ;
_name_dcl_print ( vec_new_fct , (unsigned char )0 ) ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au1_al = _au1_a ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au1_a -> _name_n_list = _au1_al ;
_au1_al = _au1_a ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = Pvoid_type ;
_au1_a -> _name_n_list = _au1_al ;
_au1_al = _au1_a ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au1_a -> _name_n_list = _au1_al ;
_au1_al = _au1_a ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au1_a -> _name_n_list = _au1_al ;
_au1_al = _au1_a ;
_au1_a = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au1_a -> _expr__O4.__C4_tp = Pvoid_type ;
_au1_a -> _name_n_list = _au1_al ;
_au1_al = _au1_a ;
vec_del_fct = _table_insert ( gtbl , _au1_vd , (unsigned char )0 ) ;
_name__dtor ( _au1_vd , 1) ;
vec_del_fct -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)void_type , _au1_al , (unsigned char )1 ) ;
vec_del_fct -> _name_n_scope = 14 ;
vec_del_fct -> _node_permanent = 1 ;
vec_del_fct -> _expr__O4.__C4_tp -> _node_permanent = 1 ;
( (vec_del_fct -> _name_n_used ++ )) ;
_name_dcl_print ( vec_del_fct , (unsigned char )0 ) ;
one = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ),
# 900 ""
(unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long )1 )),
# 900 ""
((_au0__Xthis__ctor_ival ))) ) ) ;
one -> _expr__O4.__C4_tp = (struct type *)int_type ;
one -> _node_permanent = 1 ;
Pfct_type = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)int_type , (struct name *)0 , (unsigned char )1 ) ;
Pfct_type = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 904 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = Pfct_type ), ((_au0__Xthis__ctor_ptr ))) ) )
# 904 ""
) ))) ;
Pfct_type -> _node_permanent = 1 ;
fputs ( (char *)"typedef int (*__vptp)();\n", out_file ) ;
fputs ( (char *)"struct __mptr {short d; short i; __vptp f; };\n", out_file ) ;
_au1_b = (struct name *)_name__ctor ( (struct name *)0 , "__mptr") ;
_au1_b -> _expr__O4.__C4_tp = (struct type *)_classdef__ctor ( (struct classdef *)0 , (unsigned char )32 ) ;
_au1_b -> _expr__O4.__C4_tp -> _type_defined = 1 ;
(((struct classdef *)_au1_b -> _expr__O4.__C4_tp ))-> _classdef_obj_size = 8 ;
mptr_type = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )119 , _au1_b ) ;
mptr_type -> _node_permanent = 1 ;
Pvptr_type = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 914 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)mptr_type )), ((_au0__Xthis__ctor_ptr ))) )
# 914 ""
) ) ))) ;
Pvptr_type -> _node_permanent = 1 ;
}
;

# 917 ""
Ptable scope ;
Pname expand_fn ;
Ptable expand_tbl ;
Pname _classdef_has_oper (_au0_this , _au0_op )
# 378 ""
struct classdef *_au0_this ;

# 920 ""
TOK _au0_op ;
{ 
# 922 ""
Pexpr _au1_n ;

# 922 ""
_au1_n = _classdef_find_name ( _au0_this , oper_name ( _au0_op ) , (struct classdef *)0 ) ;
if (_au1_n == 0 )return (struct name *)0 ;
while ((_au1_n -> _node_base == 44 )|| (_au1_n -> _node_base == 177 )){ 
# 925 ""
Pexpr _au2_e ;

# 925 ""
_au2_e = (((struct expr *)_au1_n ));
_au1_n = (struct expr *)(((struct name *)_au1_n -> _expr__O7.__C7_mem ));
_expr__dtor ( _au2_e , 1) ;
}
if ((_au1_n -> _expr__O4.__C4_tp -> _node_base == 108 )&& ((((struct name *)_au1_n ))-> _name_n_dcl_printed == 0 ))_name_dcl_print ( ((struct name *)_au1_n ), (unsigned char )0 )
# 929 ""
;
return (((struct name *)_au1_n ));
}
;

# 932 ""
int is_expr (_au0_s )Pstmt _au0_s ;
{ 
# 934 ""
int _au1_i ;

# 939 ""
Pstmt _au1_ss ;

# 934 ""
_au1_i = 0 ;
if (_au0_s -> _node_base == 116 ){ 
# 936 ""
if (_au0_s -> _stmt_s == 0 )return 1 ;
_au0_s = _au0_s -> _stmt_s ;
}
for(_au1_ss = _au0_s ;_au1_ss ;_au1_ss = _au1_ss -> _stmt_s_list ) { 
# 940 ""
switch (_au1_ss -> _node_base ){ 
# 941 ""
case 116 : 
# 942 ""
if ((((struct block *)_au1_ss ))-> _stmt_memtbl ||
# 942 ""
(is_expr ( _au1_ss -> _stmt_s ) == 0 ))return (int )0 ;
case 72 : 
# 944 ""
if (_au1_ss -> _stmt__O10.__C10_e && (_au1_ss -> _stmt__O10.__C10_e -> _node_base == 168 )){ 
# 945 ""
Pname _au4_fn ;
Pfct _au4_f ;

# 945 ""
_au4_fn = _au1_ss -> _stmt__O10.__C10_e -> _expr__O7.__C7_il -> _iline_fct_name ;
_au4_f = (((struct fct *)_au4_fn -> _expr__O4.__C4_tp ));
if (_au4_f -> _fct_f_expr == 0 )return (int )0 ;
}
break ;
case 20 : 
# 951 ""
if (is_expr ( _au1_ss -> _stmt_s ) == 0 )return (int )0 ;
if (_au1_ss -> _stmt__O11.__C11_else_stmt && (is_expr ( _au1_ss -> _stmt__O11.__C11_else_stmt ) == 0 ))return (int )0 ;
break ;
default : 
# 955 ""
return (int )0 ;
}
_au1_i ++ ;
}
return _au1_i ;
}
;

# 961 ""
int no_of_returns = 0 ;
char _name_simpl (_au0_this )
# 641 ""
struct name *_au0_this ;

# 963 ""
{ 
# 964 ""
if (_au0_this -> _node_base == 25 )return ;
if (_au0_this -> _expr__O4.__C4_tp == 0 ){ 
# 1055 ""
struct ea _au0__V12 ;

# 965 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%n->N::simple(tp==0)", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 965 ""
((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} switch (_au0_this -> _expr__O4.__C4_tp -> _node_base ){ 
# 967 ""
case 0 : 
# 968 ""
{ 
# 1055 ""
struct ea _au0__V13 ;

# 968 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%n->N::simpl(tp->B==0)", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 968 ""
((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 76 : 
# 970 ""
{ { Plist _au3_gl ;

# 970 ""
_au3_gl = (((struct gen *)_au0_this -> _expr__O4.__C4_tp ))-> _gen_fct_list ;

# 970 ""
for(;_au3_gl ;_au3_gl = _au3_gl -> _name_list_l ) _name_simpl ( _au3_gl -> _name_list_f ) ;
break ;
}
}

# 973 ""
case 108 : 
# 974 ""
{ Pfct _au3_f ;
Pname _au3_n ;
Pname _au3_th ;

# 974 ""
_au3_f = (((struct fct *)_au0_this -> _expr__O4.__C4_tp ));

# 976 ""
_au3_th = _au3_f -> _fct_f_this ;
if (_au3_th ){ 
# 978 ""
if (_au3_th -> _name_n_addr_taken )error ( (char *)"&this") ;
_au3_th -> _name_n_stclass = ((2 < _au3_th -> _name_n_used )? 27 : 2 );
if ((warning_opt && _au3_th -> _name_n_assigned_to )&& (_au3_th -> _name_n_assigned_to != 11111 ))
# 983 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'w' , & _au0_this -> _name_where , (char *)"assignment to this",
# 983 ""
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
}
if (ansi_opt && (_au3_f -> _fct_body == 0 )){ 
# 986 ""
{ Pname _au4_n ;

# 986 ""
_au4_n = _au3_f -> _fct_f_args ;

# 986 ""
for(;_au4_n ;_au4_n = _au4_n -> _name_n_list ) { 
# 987 ""
_au4_n -> _name_n_scope = 136 ;
if (_au4_n -> _expr__O5.__C5_string ){ 
# 989 ""
char *_au6_ps ;

# 989 ""
_au6_ps = (((char *)_new ( (long )((sizeof (char ))* (strlen ( (char *)_au4_n -> _expr__O5.__C5_string ) + 1 ))) ));
# 989 ""

# 990 ""
strcpy ( _au6_ps , (char *)_au4_n -> _expr__O5.__C5_string ) ;
_au4_n -> _expr__O5.__C5_string = _au6_ps ;
}
}
}
}

# 995 ""
if (_au0_this -> _expr__O4.__C4_tp -> _type_defined & -2)return ;
for(_au3_n = _au3_f -> _fct_f_args ;_au3_n ;_au3_n = _au3_n -> _name_n_list ) _name_simpl ( _au3_n ) ;
if (_au3_f -> _fct_body ){ 
# 998 ""
Ptable _au4_oscope ;
Pname _au4_ocurr ;
int _au4_oim ;

# 998 ""
_au4_oscope = scope ;
_au4_ocurr = curr_fct ;
_au4_oim = imeasure ;
scope = _au3_f -> _fct_body -> _stmt_memtbl ;
if (scope == 0 ){ 
# 1055 ""
struct ea _au0__V14 ;

# 1002 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"%n memtbl missing", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 1002 ""
((((struct ea *)(& _au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} curr_fct = _au0_this ;
_fct_simpl ( _au3_f ) ;
if ((_au3_f -> _fct_f_inline == 0 )|| debug_opt )
# 1006 ""
_au3_f -> _fct_f_imeasure = 0 ;
else { 
# 1008 ""
if (12 < _au3_f -> _fct_f_imeasure ){ 
# 1009 ""
_au3_f -> _fct_f_inline = 0 ;
_au0_this -> _expr__O4.__C4_tp -> _type_defined |= 02 ;
return ;
}
{ int _au5_i ;

# 1013 ""
_au5_i = 0 ;
for(_au3_n = _au3_f -> _fct_f_args ;_au3_n ;_au3_n = _au3_n -> _name_n_list ) { 
# 1015 ""
_au3_n -> _node_base = 169 ;
_au3_n -> _name_n_val = (_au5_i ++ );
}
expand_tbl = (((_au3_f -> _fct_returns -> _node_base != 38 )|| (_au0_this -> _name_n_oper == 161 ))? scope : (((struct table *)0 )));
expand_fn = _au0_this ;
if (expand_tbl ){ 
# 1021 ""
genlab :
# 1022 ""
{ Pexpr _au6_ee ;
Ptype _au6_t ;

# 1024 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1022 ""
_au6_ee = (((struct expr *)_stmt_expand ( (struct stmt *)_au3_f -> _fct_body ) ));
_au6_t = 0 ;
if (_au3_f -> _fct_s_returns ){ 
# 1025 ""
if (_au6_ee -> _expr__O4.__C4_tp != _au3_f -> _fct_s_returns )_au6_t = _au3_f -> _fct_s_returns ;
}
else if (_au6_ee -> _expr__O4.__C4_tp != _au3_f -> _fct_returns )
# 1028 ""
_au6_t = _au3_f -> _fct_returns ;
if (_au6_t && (_au6_t == (struct type *)void_type ))
# 1030 ""
_au6_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au6_ee , (struct
# 1030 ""
expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char
# 1030 ""
)113 , zero , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = ((struct type *)char_type ))), ((_au0__Xthis__ctor_cast )))
# 1030 ""
) ) ) ;
_au3_f -> _fct_f_expr = ((_au6_ee -> _node_base == 71 )? _au6_ee : _expr__ctor ( (struct expr *)0 , (unsigned char )71 , zero , _au6_ee )
# 1031 ""
);
}
}
else 
# 1033 ""
{ 
# 1034 ""
if (is_expr ( (struct stmt *)_au3_f -> _fct_body ) ){ 
# 1035 ""
expand_tbl = scope ;
goto genlab ;
}
_au3_f -> _fct_f_expr = 0 ;
_au3_f -> _fct_body = (((struct block *)_stmt_expand ( (struct stmt *)_au3_f -> _fct_body ) ));
}
expand_fn = 0 ;
expand_tbl = 0 ;
}
}

# 1044 ""
scope = _au4_oscope ;
curr_fct = _au4_ocurr ;
imeasure = _au4_oim ;
}
break ;
}
case 6 : 
# 1051 ""
_classdef_simpl ( ((struct classdef *)_au0_this -> _expr__O4.__C4_tp )) ;
} }
if (_au0_this -> _expr__O6.__C6_n_initializer )_expr_simpl ( _au0_this -> _expr__O6.__C6_n_initializer ) ;
_au0_this -> _expr__O4.__C4_tp -> _type_defined |= 02 ;
}
;

# 1056 ""
extern Pexpr call_ctor (_au0_tbl , _au0_p , _au0_ctor , _au0_args , _au0_d , _au0_vb_args )Ptable _au0_tbl ;

# 1056 ""
Pexpr _au0_p ;

# 1056 ""
Pexpr _au0_ctor ;

# 1056 ""
Pexpr _au0_args ;

# 1056 ""
int _au0_d ;

# 1056 ""
Pexpr _au0_vb_args ;
{ 
# 1058 ""
Pexpr _au1_ee ;

# 1062 ""
Pname _au1_n ;

# 1063 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1058 ""
_au1_ee = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1058 ""
((unsigned char )_au0_d ), _au0_p , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = _au0_ctor ), ((_au0__Xthis__ctor_ref ))) )
# 1058 ""
) ;
if ((_au0_p == 0 )|| (_au0_tbl == 0 ))_au1_ee -> _expr__O4.__C4_tp = _au0_ctor -> _expr__O4.__C4_tp ;
if (_au0_args && (_au0_args -> _node_base != 140 ))_au0_args = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_args , (struct
# 1060 ""
expr *)0 ) ;
_au1_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , _au1_ee , _au0_args ) ;
_au1_n = (((struct name *)_au0_ctor ));
while (_au1_n -> _node_base == 177 )_au1_n = (((struct name *)_au1_n -> _expr__O7.__C7_mem ));
if (_au1_n -> _expr__O4.__C4_tp -> _node_base == 108 )_au1_ee -> _expr__O7.__C7_fct_name = _au1_n ;
if (_au0_tbl )
# 1066 ""
_au1_ee = _expr_typ ( _au1_ee , _au0_tbl ) ;
else if (_au1_n -> _expr__O4.__C4_tp -> _node_base == 108 )
# 1068 ""
_au1_ee -> _expr__O4.__C4_tp = (((struct fct *)_au1_n -> _expr__O4.__C4_tp ))-> _fct_s_returns ;
if (_au1_ee -> _expr__O4.__C4_tp == (struct type *)any_type )return _au1_ee ;
_au0_args = _au1_ee -> _expr__O6.__C6_e2 ;
if (_au0_vb_args == 0 ){ 
# 1072 ""
Pfct _au2_f ;
Pname _au2_nn ;

# 1072 ""
_au2_f = (((struct fct *)_au1_ee -> _expr__O7.__C7_fct_name -> _expr__O4.__C4_tp ));
for(_au2_nn = _au2_f -> _fct_f_args -> _name_n_list ;_au2_nn && (_au2_nn != _au2_f -> _fct_argtype );_au2_nn = _au2_nn -> _name_n_list ) 
# 1074 ""
_au0_args = (struct expr *)_expr__ctor ( (struct expr *)0 ,
# 1074 ""
(unsigned char )140 , zero , _au0_args ) ;
}
else { 
# 1077 ""
if (_au0_args ){ 
# 1078 ""
{ Pexpr _au3_d ;

# 1078 ""
_au3_d = _au0_vb_args ;

# 1078 ""
for(;_au3_d -> _expr__O6.__C6_e2 ;_au3_d = _au3_d -> _expr__O6.__C6_e2 ) ;
_au3_d -> _expr__O6.__C6_e2 = _au0_args ;
}
}

# 1081 ""
_au0_args = _au0_vb_args ;
}
_au1_ee -> _expr__O6.__C6_e2 = _au0_args ;
return _au1_ee ;
}
;

# 1086 ""
extern Pexpr call_dtor (_au0_p , _au0_dtor , _au0_arg , _au0_d , _au0_vb_args )Pexpr _au0_p ;

# 1086 ""
Pexpr _au0_dtor ;

# 1086 ""
Pexpr _au0_arg ;

# 1086 ""
int _au0_d ;

# 1086 ""
Pexpr _au0_vb_args ;
{ 
# 1088 ""
Pexpr _au1_r ;

# 1099 ""
Pexpr _au1_aa ;
Pfct _au1_f ;
Pexpr _au1_ee ;

# 1102 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1102 ""
struct call *_au0__Xthis__ctor_call ;

# 1102 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1088 ""
_au1_r = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1088 ""
((unsigned char )_au0_d ), _au0_p , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = _au0_dtor ), ((_au0__Xthis__ctor_ref ))) )
# 1088 ""
) ;
if (_au0_arg && _au0_vb_args ){ 
# 1090 ""
_au0_arg = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct
# 1090 ""
ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival ->
# 1090 ""
_expr__O5.__C5_i1 = ((long )3 )), ((_au0__Xthis__ctor_ival ))) ) ) ;
_au0_arg -> _expr__O4.__C4_tp = (struct type *)int_type ;
}
else if (_au0_vb_args ){ 
# 1094 ""
_au0_arg = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct
# 1094 ""
ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival ->
# 1094 ""
_expr__O5.__C5_i1 = ((long )2 )), ((_au0__Xthis__ctor_ival ))) ) ) ;
_au0_arg -> _expr__O4.__C4_tp = (struct type *)int_type ;
}
else if (_au0_arg == 0 )
# 1098 ""
_au0_arg = zero ;
_au1_aa = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_arg , (struct expr *)0 ) ;

# 1099 ""
_au1_f = (((struct fct *)_au0_dtor -> _expr__O4.__C4_tp ));

# 1099 ""
_au1_ee = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
# 1099 ""
(unsigned char )109 , _au1_r , _au1_aa ) )) , ((_au0__Xthis__ctor_call ))) ) ;

# 1102 ""
while (_au0_dtor -> _node_base == 177 )_au0_dtor = _au0_dtor -> _expr__O7.__C7_mem ;
if (_au0_d == 44 )
# 1104 ""
_au1_ee -> _expr__O7.__C7_fct_name = (((struct name *)_au0_dtor ));
else { 
# 1106 ""
_au1_r -> _expr__O6.__C6_n_initializer = _au0_dtor ;
_au1_ee -> _expr__O7.__C7_fct_name = 0 ;
}
_au1_ee -> _node_base = 146 ;
_au1_ee -> _expr__O4.__C4_tp = (struct type *)void_type ;
if (_au1_f -> _fct_memof -> _classdef_c_body == 1 )_classdef_dcl_print ( _au1_f -> _fct_memof , (struct name *)0 ) ;
if ((((struct name *)_au0_dtor ))-> _name_n_dcl_printed == 0 )_name_dcl_print ( ((struct name *)_au0_dtor ), (unsigned char )0 ) ;
return _au1_ee ;
}
;

# 1115 ""
Pstmt _fct_dtor_simpl (_au0_this , _au0_cl , _au0_th )
# 472 ""
struct fct *_au0_this ;

# 1115 ""
Pclass _au0_cl ;

# 1115 ""
Pexpr _au0_th ;
{ 
# 1117 ""
Pstmt _au1_dtail ;
Pname _au1_fa ;

# 1120 ""
Pname _au1_free_arg ;

# 1123 ""
Pname _au1_a ;

# 1125 ""
Pname _au1_p ;

# 1133 ""
Ptable _au1_tbl ;
int _au1_i ;
Pname _au1_m ;

# 1169 ""
Pexpr _au1_ee ;
Pbcl _au1_b ;
Pbcl _au1_t ;
Pbcl _au1_l ;

# 1191 ""
Pexpr _au1_ve ;

# 1216 ""
Pstmt _au1_es ;

# 1218 ""
Pname _au1_n ;
Pexpr _au1_del ;

# 1227 ""
Pstmt _au1_ess ;

# 1228 ""
struct basecl *_au0__Xthis__ctor_basecl ;

# 1228 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1228 ""
struct call *_au0__Xthis__ctor_call ;

# 1228 ""
struct ifstmt *_au0__Xthis__ctor_ifstmt ;

# 1228 ""
Pexpr _au1__Xee__ctor_ifstmt ;

# 1117 ""
_au1_dtail = 0 ;
_au1_fa = (struct name *)_name__ctor ( (struct name *)0 , "__free") ;
_au1_fa -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au1_free_arg = _name_dcl ( _au1_fa , _au0_this -> _fct_body -> _stmt_memtbl , (unsigned char )136 ) ;
_au1_free_arg -> _name_where = no_where ;
_name__dtor ( _au1_fa , 1) ;
_au1_a = _au0_this -> _fct_f_args ;
if ((_au1_a == 0 )|| (_au1_a -> _name_n_list == 0 )){ 
# 1242 ""
struct ea _au0__V15 ;

# 1124 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"__freeA missing in destructor for %t", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)_au0_cl )),
# 1124 ""
((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_p = 0 ;
for(;;( (_au1_p = _au1_a ), (_au1_a = _au1_a -> _name_n_list )) ) { 
# 1127 ""
if (_au1_a -> _name_n_list == 0 ){ 
# 1128 ""
if (_au1_p ->
# 1128 ""
_name_n_list && (_au1_p -> _name_n_list -> _node_permanent == 0 ))_name_del ( _au1_p -> _name_n_list ) ;
_au1_p -> _name_n_list = _au1_free_arg ;
break ;
}
}
_au1_tbl = _au0_cl -> _classdef_memtbl ;

# 1133 ""
_au1_i = 1 ;

# 1135 ""
for(_au1_m = _table_get_mem ( _au1_tbl , _au1_i ) ;_au1_m ;_au1_m = _table_get_mem ( _au1_tbl , ++ _au1_i ) ) { 
# 1136 ""
if (_au1_m -> _name_n_stclass ==
# 1136 ""
31 )continue ;
{ Ptype _au2_t ;
Pexpr _au2_ee ;
Pname _au2_cn ;
Pname _au2_dtor ;

# 1137 ""
_au2_t = _au1_m -> _expr__O4.__C4_tp ;
_au2_ee = 0 ;

# 1141 ""
if (_au2_cn = _type_is_cl_obj ( _au2_t ) ){ 
# 1142 ""
Pclass _au3_cl ;

# 1143 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1142 ""
_au3_cl = (((struct classdef *)_au2_cn -> _expr__O4.__C4_tp ));
if (_au2_dtor = ( _au3_cl -> _classdef_c_dtor ) ){ 
# 1144 ""
_au2_ee = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref =
# 1144 ""
0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )44 ), _au0_th , (struct expr *)0 ) )) ,
# 1144 ""
( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au1_m )), ((_au0__Xthis__ctor_ref ))) ) ) ;
_au2_ee -> _expr__O4.__C4_tp = _au1_m -> _expr__O4.__C4_tp ;
_au2_ee = call_dtor ( _au2_ee , (struct expr *)_au2_dtor , (struct expr *)0 , 45 , one ) ;
check_visibility ( _au2_dtor , (struct name *)0 , ((struct classdef *)_au2_dtor -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ), _au1_tbl , curr_fct ) ;
}
}
else if (cl_obj_vec ){ 
# 1151 ""
Pclass _au3_cl ;

# 1151 ""
_au3_cl = (((struct classdef *)cl_obj_vec -> _expr__O4.__C4_tp ));
if (_au2_dtor = ( _au3_cl -> _classdef_c_dtor ) ){ 
# 1153 ""
Pfct _au4_f ;
int _au4_i ;
Pname _au4_nn ;

# 1156 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1156 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1153 ""
_au4_f = (((struct fct *)_au2_dtor -> _expr__O4.__C4_tp ));
_au4_i = 0 ;
for(_au4_nn = _au4_f -> _fct_f_args -> _name_n_list ;_au4_nn && _au4_nn -> _name_n_list ;_au4_nn = _au4_nn -> _name_n_list ) _au4_i ++ ;
_au2_ee = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1156 ""
((unsigned char )44 ), _au0_th , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au1_m )), ((_au0__Xthis__ctor_ref )))
# 1156 ""
) ) ;
_au2_ee -> _expr__O4.__C4_tp = _au1_m -> _expr__O4.__C4_tp ;
_au2_ee = cdvec ( vec_del_fct , _au2_ee , _au3_cl , _au2_dtor , (int )0 , (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( (
# 1158 ""
(_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 )
# 1158 ""
)) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long )_au4_i )), ((_au0__Xthis__ctor_ival ))) ) ) ) ;
check_visibility ( _au2_dtor , (struct name *)0 , ((struct classdef *)_au2_dtor -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ), _au1_tbl , curr_fct ) ;
}
}
if (_au2_ee ){ 
# 1163 ""
Pstmt _au3_es ;

# 1164 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1163 ""
_au3_es = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1163 ""
((unsigned char )72 ), curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au2_ee ), ((_au0__Xthis__ctor_estmt ))) )
# 1163 ""
) ;
_au3_es -> _stmt_s_list = del_list ;
del_list = _au3_es ;
if (_au1_dtail == 0 )_au1_dtail = _au3_es ;
}
}
}

# 1169 ""
_au1_ee = 0 ;

# 1169 ""
_au1_b = 0 ;

# 1169 ""
_au1_t = 0 ;

# 1172 ""
for(_au1_l = _au0_cl -> _classdef_baselist ;_au1_l ;_au1_l = _au1_l -> _basecl_next ) { 
# 1173 ""
if (_au1_l -> _node_base != 77 ){ 
# 1174 ""
Pbcl _au3_x ;

# 1175 ""
struct basecl *_au0__Xthis__ctor_basecl ;

# 1174 ""
_au3_x = (struct basecl *)( (_au0__Xthis__ctor_basecl = 0 ), ( (_au0__Xthis__ctor_basecl = (struct basecl *)_new ( (long )(sizeof (struct basecl))) ), (
# 1174 ""
(_au0__Xthis__ctor_basecl -> _basecl_bclass = _au1_l -> _basecl_bclass ), ( (_au0__Xthis__ctor_basecl -> _basecl_next = ((struct basecl *)0 )), ( (_au0__Xthis__ctor_basecl -> _basecl_promoted = 0 ), ((_au0__Xthis__ctor_basecl )))
# 1174 ""
) ) ) ) ;
if (_au1_t == 0 )
# 1176 ""
_au1_b = _au3_x ;
else 
# 1178 ""
_au1_t -> _basecl_next = _au3_x ;
_au1_t = _au3_x ;
_au3_x -> _node_base = _au1_l -> _node_base ;
_au3_x -> _basecl_obj_offset = _au1_l -> _basecl_obj_offset ;
}
}
for(_au1_l = _au0_cl -> _classdef_baselist ;_au1_l ;_au1_l = _au1_l -> _basecl_next ) { 
# 1185 ""
if (_au1_l -> _node_base == 77 ){ 
# 1186 ""
_au1_b = (struct basecl *)( (_au0__Xthis__ctor_basecl =
# 1186 ""
0 ), ( (_au0__Xthis__ctor_basecl = (struct basecl *)_new ( (long )(sizeof (struct basecl))) ), ( (_au0__Xthis__ctor_basecl -> _basecl_bclass = _au1_l -> _basecl_bclass ),
# 1186 ""
( (_au0__Xthis__ctor_basecl -> _basecl_next = _au1_b ), ( (_au0__Xthis__ctor_basecl -> _basecl_promoted = 0 ), ((_au0__Xthis__ctor_basecl ))) ) ) ) ) ;
# 1186 ""

# 1187 ""
_au1_b -> _node_base = _au1_l -> _node_base ;
_au1_b -> _basecl_obj_offset = _au1_l -> _basecl_obj_offset ;
}
}
_au1_ve = 0 ;
for(;_au1_b ;_au1_b = _au1_l ) { 
# 1193 ""
Pclass _au2_bcl ;

# 1195 ""
Pname _au2_dtor ;

# 1193 ""
_au2_bcl = _au1_b -> _basecl_bclass ;
_au1_l = _au1_b -> _basecl_next ;
_au2_dtor = ( _au2_bcl -> _classdef_c_dtor ) ;
if (_au2_dtor ){ 
# 1197 ""
Pexpr _au3_val ;

# 1199 ""
Pexpr _au3_e ;

# 1197 ""
_au3_val = rptr ( _au2_bcl -> _classdef_this_type , _au0_th , _au1_b -> _basecl_obj_offset ) ;
_au3_val = _expr_contents ( _au3_val ) ;
_au3_e = call_dtor ( _au3_val , (struct expr *)_au2_dtor , (struct expr *)0 , 45 , (struct expr *)0 ) ;
if (_au1_b -> _node_base == 77 ){ 
# 1201 ""
{ Pname _au4_dd ;

# 1208 ""
Pexpr _au4_two ;

# 1209 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1201 ""
_au4_dd = _au0_this -> _fct_f_this -> _name_n_list ;

# 1201 ""
for(;_au4_dd != _au0_this -> _fct_argtype ;_au4_dd = _au4_dd -> _name_n_list ) 
# 1202 ""
if (strcmp ( (char *)_au4_dd -> _expr__O5.__C5_string , (char *)_au2_bcl -> _classdef_string ) ==
# 1202 ""
0 )break ;
if (ansi_opt ){ 
# 1204 ""
_au3_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au3_e , zero ) ;
_au3_e -> _expr__O4.__C4_tp = (struct type *)zero_type ;
}
_au3_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )68 , _au3_e , zero ) ;
_au4_two = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ),
# 1208 ""
(unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long )2 )),
# 1208 ""
((_au0__Xthis__ctor_ival ))) ) ) ;
_au4_two -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au3_e -> _expr__O7.__C7_cond = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )52 , (struct expr *)_au1_free_arg , _au4_two ) ;
}
}

# 1212 ""
_au1_ee = (_au1_ee ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au3_e , _au1_ee ) : _au3_e );
}
_delete ( (char *)_au1_b ) ;
}
_au1_es = (struct stmt *)(_au1_ee ? ( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct
# 1216 ""
stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au1_ee ), ((_au0__Xthis__ctor_estmt )))
# 1216 ""
) ) : (((struct estmt *)0 )));
_au1_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_th , (struct expr *)0 ) ;
_au1_n = (struct name *)_name__ctor ( (struct name *)0 , oper_name ( (unsigned char )9 ) ) ;

# 1218 ""
_au1_del = find_name ( _au1_n , _au0_cl , scope , 109 , curr_fct ) ;

# 1220 ""
if ((_au1_del -> _expr__O4.__C4_tp -> _node_base == 76 )|| ((((struct fct *)_au1_del -> _expr__O4.__C4_tp ))-> _fct_nargs == 2 )){ 
# 1221 ""
Pexpr _au2_ss ;

# 1222 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1221 ""
_au2_ss = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 1221 ""
((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au0_cl )),
# 1221 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
_au2_ss -> _expr__O4.__C4_tp = (struct type *)uint_type ;
_au1_ee -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au2_ss , (struct expr *)0 ) ;
}
_au1_ee = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
# 1225 ""
(unsigned char )109 , _au1_del , _au1_ee ) )) , ((_au0__Xthis__ctor_call ))) ) ;
_au1_ee -> _expr__O4.__C4_tp = _expr_call_fct ( _au1_ee , scope ) ;
_au1_ess = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1227 ""
((unsigned char )72 ), curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au1_ee ), ((_au0__Xthis__ctor_estmt ))) )
# 1227 ""
) ;
_au1_ess = (struct stmt *)( (_au0__Xthis__ctor_ifstmt = 0 ), ( (_au1__Xee__ctor_ifstmt = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )52 ,
# 1228 ""
(struct expr *)_au1_free_arg , one ) ), ( ( (_au0__Xthis__ctor_ifstmt = 0 ), (_au0__Xthis__ctor_ifstmt = (struct ifstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_ifstmt ), (unsigned
# 1228 ""
char )20 , curloc , _au1_ess ) )) , ( (_au0__Xthis__ctor_ifstmt -> _stmt__O10.__C10_e = _au1__Xee__ctor_ifstmt ), ( (_au0__Xthis__ctor_ifstmt -> _stmt__O11.__C11_else_stmt = ((struct
# 1228 ""
stmt *)0 )), ((_au0__Xthis__ctor_ifstmt ))) ) ) ) ) ;
if (_au1_es )
# 1230 ""
_au1_es -> _stmt_s_list = _au1_ess ;
else 
# 1232 ""
_au1_es = _au1_ess ;
( (_au1_free_arg -> _name_n_used ++ )) ;
( ((((struct name *)_au0_th ))-> _name_n_used ++ )) ;
if (_au1_dtail )
# 1236 ""
_au1_dtail -> _stmt_s_list = _au1_es ;
else 
# 1238 ""
del_list = _au1_es ;
del_list = (struct stmt *)( (_au0__Xthis__ctor_ifstmt = 0 ), ( ( (_au0__Xthis__ctor_ifstmt = 0 ), (_au0__Xthis__ctor_ifstmt = (struct ifstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_ifstmt ),
# 1239 ""
(unsigned char )20 , curloc , del_list ) )) , ( (_au0__Xthis__ctor_ifstmt -> _stmt__O10.__C10_e = _au0_th ), ( (_au0__Xthis__ctor_ifstmt -> _stmt__O11.__C11_else_stmt =
# 1239 ""
((struct stmt *)0 )), ((_au0__Xthis__ctor_ifstmt ))) ) ) ) ;
if (del_list )_stmt_simpl ( del_list ) ;
return _au1_dtail ;
}
;

# 1243 ""
Pclass find_vbase_ptr (_au0_cl , _au0_vbase )Pclass _au0_cl ;

# 1243 ""
Pclass _au0_vbase ;
{ 
# 1245 ""
Pbcl _au1_bb ;

# 1245 ""
for(_au1_bb = _au0_cl -> _classdef_baselist ;_au1_bb ;_au1_bb = _au1_bb -> _basecl_next ) { 
# 1246 ""
if ((_au1_bb -> _basecl_bclass == _au0_vbase )&& _au1_bb -> _basecl_ptr_offset )return _au0_cl ;
{ Pclass _au2_f ;

# 1247 ""
_au2_f = find_vbase_ptr ( _au1_bb -> _basecl_bclass , _au0_vbase ) ;
if (_au2_f )return _au2_f ;
}
}

# 1250 ""
return (struct classdef *)0 ;
}
;

# 1252 ""
Pclass second_base (_au0_cl , _au0_base )Pclass _au0_cl ;

# 1252 ""
Pclass _au0_base ;
{ 
# 1254 ""
Pbcl _au1_b ;

# 1254 ""
for(_au1_b = _au0_cl -> _classdef_baselist ;_au1_b && (_au1_b -> _node_base == 85 );_au1_b = _au1_b -> _basecl_next ) { 
# 1255 ""
if (_au1_b -> _basecl_bclass == _au0_base ){ 
# 1256 ""
if
# 1256 ""
(_au1_b == _au0_cl -> _classdef_baselist )return (struct classdef *)0 ;
return _au0_base ;
}
{ Pclass _au2_bb ;

# 1259 ""
_au2_bb = second_base ( _au1_b -> _basecl_bclass , _au0_base ) ;
if (_au2_bb == (((struct classdef *)-1)))continue ;
if (_au2_bb ){ 
# 1262 ""
if (_au1_b != _au0_cl -> _classdef_baselist )errorFI_PC__ ( (int )'s' , (char *)"C hierarchy too complicated") ;
return _au2_bb ;
}
if (_au1_b == _au0_cl -> _classdef_baselist )return (struct classdef *)0 ;
return _au1_b -> _basecl_bclass ;
}
}

# 1268 ""
return (((struct classdef *)-1));
}
;

# 1270 ""
Pexpr _classdef_get_vptr_exp (_au0_this , _au0_s )
# 378 ""
struct classdef *_au0_this ;

# 1270 ""
char *_au0_s ;
{ 
# 1275 ""
Pbcl _au1_b ;
Pexpr _au1_vp ;

# 1277 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1272 ""
if (_au0_this -> _classdef_c_body == 1 )_classdef_dcl_print ( _au0_this , (struct name *)0 ) ;
if (_au0_this -> _classdef_c_body == 3 )_classdef_print_all_vtbls ( _au0_this , _au0_this ) ;
if (_au0_s == 0 )return (struct expr *)find_vptr ( _au0_this ) ;
_au1_b = _classdef_get_base ( _au0_this , get_classname ( _au0_s ) ) ;

# 1275 ""
_au1_vp = _classdef_get_vptr_exp ( _au1_b -> _basecl_bclass , drop_classname ( _au0_s ) ) ;

# 1277 ""
if ((_au1_b == _au0_this -> _classdef_baselist )&& (_au1_b -> _node_base != 77 ))return _au1_vp ;
_au1_vp = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1278 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = _au1_b -> _basecl_bclass ->
# 1278 ""
_classdef_string ), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au1_vp ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
if (_au0_this -> _classdef_c_body == 1 )_classdef_dcl_print ( _au1_b -> _basecl_bclass , (struct name *)0 ) ;
if (_au0_this -> _classdef_c_body == 3 )_classdef_print_all_vtbls ( _au1_b -> _basecl_bclass , _au1_b -> _basecl_bclass ) ;
if (_au1_b -> _node_base == 77 ){ 
# 1282 ""
_au1_vp -> _expr__O5.__C5_i1 = 1 ;
if (_au1_b -> _basecl_ptr_offset == 0 ){ 
# 1284 ""
Pclass _au3_bb ;
Pclass _au3_sb ;

# 1286 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1284 ""
_au3_bb = find_vbase_ptr ( _au0_this , _au1_b -> _basecl_bclass ) ;
_au3_sb = second_base ( topclass , _au3_bb ) ;
if (_au3_sb && (_au3_sb != (((struct classdef *)-1))))_au1_vp = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot =
# 1286 ""
(struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , (
# 1286 ""
(_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = _au3_sb -> _classdef_string ), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au1_vp ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
}
}
return _au1_vp ;
}
;

# 1291 ""
int _fct_ctor_simpl (_au0_this , _au0_cl , _au0_th )
# 472 ""
struct fct *_au0_this ;

# 1291 ""
Pclass _au0_cl ;

# 1291 ""
Pexpr _au0_th ;
{ 
# 1293 ""
Ptable _au1_tbl ;
int _au1_ass_count ;

# 1296 ""
Pbcl _au1_l ;

# 1366 ""
Pvirt _au1_blist ;

# 1378 ""
int _au1_i ;
Pname _au1_m ;

# 1293 ""
_au1_tbl = _au0_cl -> _classdef_memtbl ;
_au1_ass_count = 0 ;
init_list = 0 ;
for(_au1_l = _au0_cl -> _classdef_baselist ;_au1_l ;_au1_l = _au1_l -> _basecl_next ) { 
# 1297 ""
Pexpr _au2_i ;

# 1300 ""
Pclass _au2_bc ;
Pexpr _au2_dp ;
Pname _au2_dd ;

# 1304 ""
int _au2_off ;
Pexpr _au2_val ;

# 1326 ""
Pname _au2_a ;

# 1332 ""
Pbcl _au2_ll ;

# 1297 ""
_au2_i = _au1_l -> _basecl_init ;
if (_au1_l -> _node_base != 77 )continue ;
_au1_l -> _basecl_init = 0 ;
_au2_bc = _au1_l -> _basecl_bclass ;

# 1300 ""
_au2_dp = 0 ;

# 1302 ""
for(_au2_dd = _au0_this -> _fct_f_this -> _name_n_list ;_au2_dd != _au0_this -> _fct_argtype ;_au2_dd = _au2_dd -> _name_n_list ) 
# 1303 ""
if (strcmp ( (char *)_au2_dd -> _expr__O5.__C5_string , (char
# 1303 ""
*)_au2_bc -> _classdef_string ) == 0 )break ;
_au2_off = _au1_l -> _basecl_obj_offset ;

# 1304 ""
_au2_val = rptr ( _au2_bc -> _classdef_this_type , _au0_th , _au2_off ) ;

# 1306 ""
_au2_dp = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au2_dd , _au2_val ) ;
_name_assign ( _au2_dd ) ;
if (_au2_i ){ 
# 1309 ""
switch (_au2_i -> _node_base ){ 
# 1310 ""
case 70 : 
# 1311 ""
case 71 : 
# 1312 ""
break ;
case 109 : 
# 1314 ""
case 146 : 
# 1315 ""
{ Pcall _au5_cc ;
Pname _au5_bn ;

# 1315 ""
_au5_cc = (((struct call *)_au2_i ));
_au5_bn = _au5_cc -> _expr__O7.__C7_fct_name ;
_au1_ass_count = (((struct fct *)_au5_bn -> _expr__O4.__C4_tp ))-> _fct_f_this -> _name_n_assigned_to ;
_call_simpl ( _au5_cc ) ;
break ;
}
default : 
# 1322 ""
{ 
# 1436 ""
struct ea _au0__V16 ;

# 1322 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badBCIr %k", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_i = ((long )_au2_i ->
# 1322 ""
_node_base )), ((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au2_dp = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_dp , _au2_i ) ;
}
for(_au2_a = _au0_this -> _fct_f_args -> _name_n_list ;_au2_a ;_au2_a = _au2_a -> _name_n_list ) 
# 1327 ""
if (strcmp ( (char *)_au2_bc -> _classdef_string , (char *)_au2_a -> _expr__O5.__C5_string )
# 1327 ""
== 0 ){ 
# 1328 ""
_au2_dp = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )68 , _au2_dp , (struct expr *)_au2_a ) ;
# 1328 ""

# 1329 ""
_au2_dp -> _expr__O7.__C7_cond = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )62 , (struct expr *)_au2_a , zero ) ;
break ;
}
for(_au2_ll = _au0_cl -> _classdef_baselist ;_au2_ll ;_au2_ll = _au2_ll -> _basecl_next ) { 
# 1333 ""
if ((_au2_ll -> _basecl_bclass == _au2_bc )&& _au2_ll -> _basecl_ptr_offset ){ 
# 1334 ""
Pexpr _au4_dpp ;

# 1335 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1334 ""
_au4_dpp = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1334 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = _au2_bc -> _classdef_string ),
# 1334 ""
( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_th ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au4_dpp -> _expr__O5.__C5_i1 = 3 ;
_au2_dp = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au4_dpp , _au2_dp ) ;
break ;
}
}
if (_au2_dp )init_list = (init_list ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_dp , init_list ) : _au2_dp );
}
{ 
# 1343 ""
{ Pbcl _au2_l ;

# 1343 ""
_au2_l = _au0_cl -> _classdef_baselist ;

# 1343 ""
for(;_au2_l ;_au2_l = _au2_l -> _basecl_next ) { 
# 1344 ""
Pexpr _au3_i ;

# 1344 ""
_au3_i = _au2_l -> _basecl_init ;
if ((_au3_i == 0 )|| (_au2_l -> _node_base == 77 ))continue ;
_au2_l -> _basecl_init = 0 ;
switch (_au3_i -> _node_base ){ 
# 1348 ""
case 70 : 
# 1349 ""
case 71 : 
# 1350 ""
break ;
case 109 : 
# 1352 ""
case 146 : 
# 1353 ""
{ Pcall _au5_cc ;
Pname _au5_bn ;

# 1353 ""
_au5_cc = (((struct call *)_au3_i ));
_au5_bn = _au5_cc -> _expr__O7.__C7_fct_name ;
_au1_ass_count = (((struct fct *)_au5_bn -> _expr__O4.__C4_tp ))-> _fct_f_this -> _name_n_assigned_to ;
_call_simpl ( _au5_cc ) ;
if ((_au2_l == _au0_cl -> _classdef_baselist )&& (_au0_cl -> _classdef_baselist -> _basecl_next == 0 ))_au3_i = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char
# 1357 ""
)70 , _au0_th , (struct expr *)_au5_cc ) ;
break ;
}
default : 
# 1361 ""
{ 
# 1436 ""
struct ea _au0__V17 ;

# 1361 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"badBCIr %k", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_i = ((long )_au3_i ->
# 1361 ""
_node_base )), ((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
init_list = (init_list ? _expr__ctor ( (struct expr *)0 , (unsigned char )147 , init_list , _au3_i ) : _au3_i );
}
}
}

# 1366 ""
for(_au1_blist = _au0_cl -> _classdef_virt_list ;_au1_blist ;_au1_blist = _au1_blist -> _virt_next ) { 
# 1367 ""
topclass = _au0_cl ;
{ Pexpr _au2_vp ;
extern char *make_local_name ();
char *_au2_str ;

# 1372 ""
Pexpr _au2_vtbl ;
Pexpr _au2_ee ;

# 1374 ""
struct text_expr *_au0__Xthis__ctor_text_expr ;

# 1374 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1368 ""
_au2_vp = _classdef_get_vptr_exp ( _au0_cl , _au1_blist -> _virt_string ) ;

# 1370 ""
_au2_str = 0 ;
if (_au0_cl -> _classdef_lex_level )_au2_str = make_local_name ( _au0_cl , (int )0 ) ;
_au2_vtbl = (struct expr *)( (_au0__Xthis__ctor_text_expr = 0 ), ( ( (_au0__Xthis__ctor_text_expr = 0 ), (_au0__Xthis__ctor_text_expr = (struct text_expr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_text_expr ),
# 1372 ""
(unsigned char )165 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_text_expr -> _expr__O5.__C5_string = _au1_blist -> _virt_string ),
# 1372 ""
( (_au0__Xthis__ctor_text_expr -> _expr__O6.__C6_string2 = (_au2_str ? _au2_str : _au0_cl -> _classdef_string )), ((_au0__Xthis__ctor_text_expr ))) ) ) ) ;

# 1372 ""
_au2_ee = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1372 ""
((unsigned char )44 ), _au0_th , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = _au2_vp ), ((_au0__Xthis__ctor_ref ))) )
# 1372 ""
) ;

# 1374 ""
_au2_ee -> _expr__O4.__C4_tp = _au2_vp -> _expr__O4.__C4_tp ;
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au2_ee , _au2_vtbl ) ;
init_list = (init_list ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , init_list , _au2_ee ) : _au2_ee );
}
}

# 1378 ""
;
for(_au1_m = _table_get_mem ( _au1_tbl , _au1_i = 1 ) ;_au1_m ;_au1_m = _table_get_mem ( _au1_tbl , ++ _au1_i ) ) { 
# 1380 ""
Ptype _au2_t ;
Pname _au2_cn ;
Pname _au2_ctor ;

# 1397 ""
Pexpr _au2_ee ;

# 1380 ""
_au2_t = _au1_m -> _expr__O4.__C4_tp ;

# 1383 ""
if (_au2_t == 0 )continue ;
switch (_au2_t -> _node_base ){ 
# 1385 ""
case 108 : 
# 1386 ""
case 76 : 
# 1387 ""
case 6 : 
# 1388 ""
case 13 : 
# 1389 ""
continue ;
}
switch (_au1_m -> _name_n_stclass ){ 
# 1392 ""
case 31 : 
# 1393 ""
case 13 : 
# 1394 ""
continue ;
}
if (_au1_m -> _node_base == 25 )continue ;
_au2_ee = _au1_m -> _expr__O6.__C6_n_initializer ;
if (_au2_ee )_au1_m -> _expr__O6.__C6_n_initializer = 0 ;
if (_au2_ee ){ }
else 
# 1401 ""
if (_au2_cn = _type_is_cl_obj ( _au2_t ) ){ 
# 1402 ""
Pclass _au3_cl ;

# 1402 ""
_au3_cl = (((struct classdef *)_au2_cn -> _expr__O4.__C4_tp ));
if (_au2_ctor = _classdef_has_ictor ( _au3_cl ) ){ 
# 1404 ""
Pexpr _au4_r ;

# 1405 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1404 ""
_au4_r = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1404 ""
((unsigned char )44 ), _au0_th , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au1_m )), ((_au0__Xthis__ctor_ref )))
# 1404 ""
) ) ;
_au2_ee = call_ctor ( _au1_tbl , _au4_r , (struct expr *)_au2_ctor , (struct expr *)0 , 45 , (struct expr *)0 ) ;
check_visibility ( _au2_ctor , (struct name *)0 , ((struct classdef *)_au2_ctor -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ), _au1_tbl , curr_fct ) ;
}
else if (( _au3_cl -> _classdef_c_ctor ) ){ 
# 1409 ""
{ 
# 1436 ""
struct ea _au0__V18 ;

# 1436 ""
struct ea _au0__V19 ;

# 1409 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"M%n needsIr (no defaultK forC %s)", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_p = ((char *)_au1_m )), ((((struct ea *)(&
# 1409 ""
_au0__V18 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)_au3_cl -> _classdef_string )), ((((struct
# 1409 ""
ea *)(& _au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
else if (cl_obj_vec ){ 
# 1413 ""
Pclass _au3_cl ;

# 1413 ""
_au3_cl = (((struct classdef *)cl_obj_vec -> _expr__O4.__C4_tp ));
if (_au2_ctor = _classdef_has_ictor ( _au3_cl ) ){ 
# 1415 ""
Pexpr _au4_mm ;

# 1416 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1415 ""
_au4_mm = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1415 ""
((unsigned char )44 ), _au0_th , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au1_m )), ((_au0__Xthis__ctor_ref )))
# 1415 ""
) ) ;
_au4_mm -> _expr__O4.__C4_tp = _au1_m -> _expr__O4.__C4_tp ;
_au2_ee = cdvec ( vec_new_fct , _au4_mm , _au3_cl , _au2_ctor , -1, (struct expr *)0 ) ;
check_visibility ( _au2_ctor , (struct name *)0 , ((struct classdef *)_au2_ctor -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ), _au1_tbl , curr_fct ) ;
}
else if (( _au3_cl -> _classdef_c_ctor ) ){ 
# 1421 ""
{ 
# 1436 ""
struct ea _au0__V20 ;

# 1436 ""
struct ea _au0__V21 ;

# 1421 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"M%n[] needsIr (no defaultK forC %s)", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)_au1_m )), ((((struct ea *)(&
# 1421 ""
_au0__V20 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char *)_au3_cl -> _classdef_string )), ((((struct
# 1421 ""
ea *)(& _au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
else if (_type_is_ref ( _au2_t ) ){ 
# 1425 ""
{ 
# 1436 ""
struct ea _au0__V22 ;

# 1425 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"RM%n needsIr", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)_au1_m )), ((((struct ea *)(&
# 1425 ""
_au0__V22 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else if (_type_tconst ( _au2_t ) && (vec_const == 0 )){ 
# 1428 ""
{ 
# 1436 ""
struct ea _au0__V23 ;

# 1428 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"constM%n needsIr", (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au1_m )), ((((struct ea *)(&
# 1428 ""
_au0__V23 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au2_ee ){ 
# 1431 ""
_expr_simpl ( _au2_ee ) ;
init_list = (init_list ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , init_list , _au2_ee ) : _au2_ee );
}
}
return _au1_ass_count ;
}
;

# 1437 ""
char _fct_simpl (_au0_this )
# 472 ""
struct fct *_au0_this ;

# 1438 ""
{ 
# 1439 ""
Pexpr _au1_th ;
Ptable _au1_tbl ;
Pstmt _au1_ss ;
Pstmt _au1_tail ;
Pclass _au1_cl ;
Pstmt _au1_dtail ;
Pname _au1_ocurr_fct ;
int _au1_oret ;
int _au1_oim ;

# 1453 ""
int _au1_ass_count ;

# 1459 ""
extern Plist local_class ;
Plist _au1_l ;

# 1439 ""
_au1_th = (struct expr *)_au0_this -> _fct_f_this ;
_au1_tbl = _au0_this -> _fct_body -> _stmt_memtbl ;
_au1_ss = 0 ;

# 1443 ""
_au1_cl = (_au1_th ? (((struct classdef *)(((struct basetype *)(((struct ptr *)_au1_th -> _expr__O4.__C4_tp ))-> _pvtyp_typ ))-> _basetype_b_name -> _expr__O4.__C4_tp )): (((struct classdef *)0 )));
_au1_dtail = 0 ;
_au1_ocurr_fct = curr_fct ;
_au1_oret = no_of_returns ;
_au1_oim = imeasure ;
del_list = 0 ;
continue_del_list = 0 ;
break_del_list = 0 ;
scope = _au1_tbl ;
if (scope == 0 )errorFI_PC__ ( (int )'i' , (char *)"F::simpl()") ;
_au1_ass_count = 0 ;
imeasure = 0 ;
no_of_returns = 0 ;
( (cc ++ ), ((*cc )= (*(cc - 1 )))) ;
cc -> _dcl_context_nof = curr_fct ;
cc -> _dcl_context_ftbl = _au1_tbl ;
;
for(_au1_l = local_class ;_au1_l ;_au1_l = _au1_l -> _name_list_l ) { 
# 1461 ""
Pname _au2_n ;
Pclass _au2_cl ;

# 1461 ""
_au2_n = _au1_l -> _name_list_f ;
_au2_cl = (((struct classdef *)(((struct basetype *)_au2_n -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
if (_au2_cl -> _classdef_in_fct == 0 )_au2_cl -> _classdef_in_fct = cc -> _dcl_context_nof ;
if (_au2_cl -> _classdef_lcl == 0 )_au2_cl -> _classdef_lcl = make_name ( (unsigned char )'L' ) ;
if (_au2_cl -> _classdef_c_body == 1 )_classdef_dcl_print ( _au2_cl , (struct name *)0 ) ;
}
(((struct fct *)cc -> _dcl_context_nof -> _expr__O4.__C4_tp ))-> _fct_local_class = local_class ;
local_class = 0 ;
switch (curr_fct -> _name_n_scope ){ 
# 1470 ""
case 0 : 
# 1471 ""
case 25 : 
# 1472 ""
cc -> _dcl_context_not = curr_fct -> _expr__O7.__C7_n_table -> _table_t_name ;
cc -> _dcl_context_cot = (((struct classdef *)cc -> _dcl_context_not -> _expr__O4.__C4_tp ));
cc -> _dcl_context_tot = cc -> _dcl_context_cot -> _classdef_this_type ;
}
switch (curr_fct -> _name_n_oper ){ 
# 1477 ""
case 162 : 
# 1478 ""
_au1_dtail = _fct_dtor_simpl ( _au0_this , _au1_cl , _au1_th ) ;
break ;
case 161 : 
# 1481 ""
_au1_ass_count = _fct_ctor_simpl ( _au0_this , _au1_cl , _au1_th ) ;
}
_au1_tail = _block_simpl ( _au0_this -> _fct_body ) ;
if ((_au0_this -> _fct_returns -> _node_base != 38 )|| _au0_this -> _fct_f_result ){ 
# 1485 ""
if (no_of_returns ){ 
# 1486 ""
Pstmt _au3_tt ;

# 1486 ""
_au3_tt = (((_au1_tail -> _node_base == 28 )|| (_au1_tail -> _node_base == 115 ))? _au1_tail : trim_tail ( _au1_tail ) );
switch (_au3_tt -> _node_base ){ 
# 1488 ""
case 28 : 
# 1489 ""
case 19 : 
# 1490 ""
del_list = 0 ;
break ;
case 72 : 
# 1493 ""
if (_au3_tt -> _stmt__O10.__C10_e )
# 1494 ""
switch (_au3_tt -> _stmt__O10.__C10_e -> _node_base ){ 
# 1495 ""
case 168 : 
# 1496 ""
case 146 : 
# 1497 ""
goto chicken ;
# 1497 ""
}

# 1499 ""
default : 
# 1500 ""
if (warning_opt || strcmp ( (char *)curr_fct -> _expr__O5.__C5_string , (char *)"main") )
# 1501 ""
{ 
# 1584 ""
struct ea _au0__V24 ;

# 1501 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"maybe no value returned from%n", (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)curr_fct )),
# 1501 ""
((((struct ea *)(& _au0__V24 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} case 20 : 
# 1503 ""
case 33 : 
# 1504 ""
case 10 : 
# 1505 ""
case 39 : 
# 1506 ""
case 16 : 
# 1507 ""
case 115 : 
# 1508 ""
chicken :
# 1509 ""
break
# 1509 ""
;
}
}
else { 
# 1513 ""
if (((((struct fct *)curr_fct -> _expr__O4.__C4_tp ))-> _fct_f_inline && ((((struct fct *)curr_fct -> _expr__O4.__C4_tp ))-> _fct_returns != (struct type *)void_type ))&& _type_is_cl_obj (
# 1513 ""
(((struct fct *)curr_fct -> _expr__O4.__C4_tp ))-> _fct_returns ) )
# 1516 ""
{ 
# 1584 ""
struct ea _au0__V25 ;

# 1516 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"no value returned from%n", (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char *)curr_fct )), ((((struct ea *)(&
# 1516 ""
_au0__V25 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (warning_opt || strcmp ( (char *)curr_fct -> _expr__O5.__C5_string , (char *)"main") )
# 1518 ""
{ 
# 1584 ""
struct ea _au0__V26 ;

# 1518 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"no value returned from%n", (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char *)curr_fct )),
# 1518 ""
((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (del_list )goto zaq ;
}
else if (del_list ){ 
# 1523 ""
zaq :
# 1524 ""
if (_au1_tail )
# 1525 ""
_au1_tail -> _stmt_s_list = del_list ;
else 
# 1527 ""
_au0_this -> _fct_body -> _stmt_s = del_list ;
_au1_tail = _au1_dtail ;
}
if (curr_fct -> _name_n_oper == 162 ){ 
# 1531 ""
{ Pvirt _au2_blist ;

# 1532 ""
struct ifstmt *_au0__Xthis__ctor_ifstmt ;

# 1531 ""
_au2_blist = _au1_cl -> _classdef_virt_list ;

# 1531 ""
for(;_au2_blist ;_au2_blist = _au2_blist -> _virt_next ) { 
# 1532 ""
topclass = _au1_cl ;
{ Pexpr _au3_vp ;
extern char *make_local_name ();
char *_au3_str ;

# 1533 ""
_au3_vp = _classdef_get_vptr_exp ( _au1_cl , _au2_blist -> _virt_string ) ;

# 1535 ""
_au3_str = 0 ;
if (_au1_cl -> _classdef_lex_level )_au3_str = make_local_name ( _au1_cl , (int )0 ) ;
{ Pexpr _au3_vtbl ;
Pexpr _au3_ee ;

# 1539 ""
struct text_expr *_au0__Xthis__ctor_text_expr ;

# 1539 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1537 ""
_au3_vtbl = (struct expr *)( (_au0__Xthis__ctor_text_expr = 0 ), ( ( (_au0__Xthis__ctor_text_expr = 0 ), (_au0__Xthis__ctor_text_expr = (struct text_expr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_text_expr ),
# 1537 ""
(unsigned char )165 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_text_expr -> _expr__O5.__C5_string = _au2_blist -> _virt_string ),
# 1537 ""
( (_au0__Xthis__ctor_text_expr -> _expr__O6.__C6_string2 = (_au3_str ? _au3_str : _au1_cl -> _classdef_string )), ((_au0__Xthis__ctor_text_expr ))) ) ) ) ;
_au3_ee = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1538 ""
((unsigned char )44 ), _au1_th , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = _au3_vp ), ((_au0__Xthis__ctor_ref ))) )
# 1538 ""
) ;
_au3_ee -> _expr__O4.__C4_tp = _au3_vp -> _expr__O4.__C4_tp ;
_au3_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au3_ee , _au3_vtbl ) ;
{ Pstmt _au3_es ;

# 1542 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1541 ""
_au3_es = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1541 ""
((unsigned char )72 ), curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au3_ee ), ((_au0__Xthis__ctor_estmt ))) )
# 1541 ""
) ;
_au3_es -> _stmt_s_list = _au0_this -> _fct_body -> _stmt_s ;
_au0_this -> _fct_body -> _stmt_s = _au3_es ;
}
}
}
}

# 1545 ""
_au0_this -> _fct_body -> _stmt_s = (struct stmt *)( (_au0__Xthis__ctor_ifstmt = 0 ), ( ( (_au0__Xthis__ctor_ifstmt = 0 ), (_au0__Xthis__ctor_ifstmt = (struct ifstmt *)_stmt__ctor (
# 1545 ""
((struct stmt *)_au0__Xthis__ctor_ifstmt ), (unsigned char )20 , _au0_this -> _fct_body -> _stmt_where , _au0_this -> _fct_body -> _stmt_s ) )) , (
# 1545 ""
(_au0__Xthis__ctor_ifstmt -> _stmt__O10.__C10_e = _au1_th ), ( (_au0__Xthis__ctor_ifstmt -> _stmt__O11.__C11_else_stmt = ((struct stmt *)0 )), ((_au0__Xthis__ctor_ifstmt ))) ) ) ) ;
}
}

# 1547 ""
if (curr_fct -> _name_n_oper == 161 ){ 
# 1548 ""
if ((((struct name *)_au1_th ))-> _name_n_assigned_to == 0 ){ 
# 1549 ""
(((struct name *)_au1_th ))-> _name_n_assigned_to = (_au1_ass_count ? _au1_ass_count :
# 1549 ""
11111 );
{ Pexpr _au3_sz ;

# 1551 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1550 ""
_au3_sz = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 1550 ""
((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au1_cl )),
# 1550 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
(_type_tsizeof ( (struct type *)_au1_cl ) );
_au3_sz -> _expr__O4.__C4_tp = (struct type *)uint_type ;
{ Pexpr _au3_ee ;
Pname _au3_n ;
Pexpr _au3_p ;

# 1556 ""
struct call *_au0__Xthis__ctor_call ;

# 1556 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1553 ""
_au3_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au3_sz , (struct expr *)0 ) ;
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , oper_name ( (unsigned char )23 ) ) ;
_au3_p = find_name ( _au3_n , _au1_cl , scope , 109 , curr_fct ) ;
_au3_ee = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
# 1556 ""
(unsigned char )109 , _au3_p , _au3_ee ) )) , ((_au0__Xthis__ctor_call ))) ) ;
(_expr_call_fct ( _au3_ee , _au1_cl -> _classdef_memtbl ) );
_expr_simpl ( _au3_ee ) ;
_au3_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au1_th , _au3_ee ) ;
_au3_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )67 , _au1_th , _au3_ee ) ;
if (init_list ){ 
# 1562 ""
Pstmt _au4_es ;

# 1563 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1562 ""
_au4_es = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1562 ""
((unsigned char )72 ), _au0_this -> _fct_body -> _stmt_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = init_list ),
# 1562 ""
((_au0__Xthis__ctor_estmt ))) ) ) ;
_au4_es -> _stmt_s_list = _au0_this -> _fct_body -> _stmt_s ;
_au0_this -> _fct_body -> _stmt_s = _au4_es ;
}
else if (_au0_this -> _fct_body -> _stmt_s == 0 )
# 1567 ""
_au0_this -> _fct_body -> _stmt_s = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( (
# 1567 ""
(_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), _au0_this -> _fct_body -> _stmt_where , ((struct
# 1567 ""
stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = ((struct expr *)0 )), ((_au0__Xthis__ctor_estmt ))) ) ) ;
{ struct ifstmt *_au3_ifs ;

# 1569 ""
struct ifstmt *_au0__Xthis__ctor_ifstmt ;

# 1568 ""
_au3_ifs = (struct ifstmt *)( (_au0__Xthis__ctor_ifstmt = 0 ), ( ( (_au0__Xthis__ctor_ifstmt = 0 ), (_au0__Xthis__ctor_ifstmt = (struct ifstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_ifstmt ),
# 1568 ""
(unsigned char )20 , _au0_this -> _fct_body -> _stmt_where , _au0_this -> _fct_body -> _stmt_s ) )) , ( (_au0__Xthis__ctor_ifstmt -> _stmt__O10.__C10_e =
# 1568 ""
_au3_ee ), ( (_au0__Xthis__ctor_ifstmt -> _stmt__O11.__C11_else_stmt = ((struct stmt *)0 )), ((_au0__Xthis__ctor_ifstmt ))) ) ) ) ;
_au0_this -> _fct_body -> _stmt_s = (struct stmt *)_au3_ifs ;
_au1_tail = (struct stmt *)_au3_ifs ;
}
}
}
}

# 1572 ""
{ Pstmt _au2_st ;

# 1573 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1572 ""
_au2_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1572 ""
((unsigned char )28 ), curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au1_th ), ((_au0__Xthis__ctor_estmt ))) )
# 1572 ""
) ;
if (_au1_tail )
# 1574 ""
_au1_tail -> _stmt_s_list = _au2_st ;
else 
# 1576 ""
_au0_this -> _fct_body -> _stmt_s = _au2_st ;
_au1_tail = _au2_st ;
}
}

# 1579 ""
_au0_this -> _fct_f_imeasure = imeasure ;
curr_fct = _au1_ocurr_fct ;
no_of_returns = _au1_oret ;
imeasure = _au1_oim ;
( (cc -- )) ;
}
;

# 1585 ""
char _classdef_simpl (_au0_this )
# 378 ""
struct classdef *_au0_this ;

# 1586 ""
{ 
# 1587 ""
int _au1_i ;

# 1589 ""
Pclass _au1_oc ;

# 1591 ""
Pname _au1_m ;

# 1598 ""
Plist _au1_fl ;

# 1588 ""
if (_au0_this -> _type_defined & 02 )return ;
_au1_oc = _au0_this -> _classdef_in_class ;
_au0_this -> _classdef_in_class = _au0_this ;
for(_au1_m = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_m ;_au1_m = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
# 1591 ""

# 1592 ""
Pexpr _au2_i ;

# 1592 ""
_au2_i = _au1_m -> _expr__O6.__C6_n_initializer ;
_au1_m -> _expr__O6.__C6_n_initializer = 0 ;
_name_simpl ( _au1_m ) ;
_au1_m -> _expr__O6.__C6_n_initializer = _au2_i ;
}
_au0_this -> _classdef_in_class = _au1_oc ;
for(_au1_fl = _au0_this -> _classdef_friend_list ;_au1_fl ;_au1_fl = _au1_fl -> _name_list_l ) { 
# 1599 ""
Pname _au2_p ;

# 1599 ""
_au2_p = _au1_fl -> _name_list_f ;
switch (_au2_p -> _expr__O4.__C4_tp -> _node_base ){ 
# 1601 ""
case 108 : 
# 1602 ""
case 76 : 
# 1603 ""
_name_simpl ( _au2_p ) ;
}
}
_au0_this -> _type_defined |= 02 ;
}
;

/* the end */
