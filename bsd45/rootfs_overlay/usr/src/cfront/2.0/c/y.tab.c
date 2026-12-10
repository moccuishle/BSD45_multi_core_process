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
extern int ansi_opt ;
static int init_seen = 0 ;
static int cdi = 0 ;
static Pnlist cd = 0 ;

# 834 ""
static Pnlist cd_vec [50];
static char stmt_seen = 0 ;

# 835 ""
static char stmt_vec [50];
extern Plist local_blk ;
static Plist tn_vec [50];

# 837 ""
static Plist lcl_tn_vec [50];

# 837 ""
static Plist lcl_blk_vec [50];
extern char local_restore ();
extern char local_name ();
static Pname err_name = 0 ;
char sig_name ();
Ptype tok_to_type ();
char memptrdcl ();
static Pptr doptr (_au0_p , _au0_t )TOK _au0_p ;

# 844 ""
TOK _au0_t ;
{ 
# 846 ""
Pptr _au1_r ;

# 847 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 846 ""
_au1_r = (struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), (
# 846 ""
(_au0__Xthis__ctor_ptr -> _node_base = _au0_p ), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)0 )), ((_au0__Xthis__ctor_ptr ))) ) ) ) ;
switch (_au0_t ){ 
# 848 ""
case 26 : 
# 849 ""
_au1_r -> _ptr_rdo = 1 ;
break ;
case 170 : 
# 852 ""
errorFI_PC__ ( (int )'w' , (char *)"\"volatile\" not implemented (ignored)") ;
break ;
default : 
# 855 ""
{ 
# 858 ""
struct ea _au0__V12 ;

# 855 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"syntax error: *%k", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_i = ((long )_au0_t )), ((((struct ea *)(&
# 855 ""
_au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
return _au1_r ;
}
;

# 859 ""
static Pbcl dobase (_au0_pr , _au0_n , _au0_v )TOK _au0_pr ;

# 859 ""
Pname _au0_n ;

# 859 ""
TOK _au0_v ;
{ 
# 861 ""
Pbcl _au1_b ;

# 862 ""
struct basecl *_au0__Xthis__ctor_basecl ;

# 861 ""
_au1_b = (struct basecl *)( (_au0__Xthis__ctor_basecl = 0 ), ( (_au0__Xthis__ctor_basecl = (struct basecl *)_new ( (long )(sizeof (struct basecl))) ), (
# 861 ""
(_au0__Xthis__ctor_basecl -> _basecl_bclass = ((struct classdef *)0 )), ( (_au0__Xthis__ctor_basecl -> _basecl_next = ((struct basecl *)0 )), ( (_au0__Xthis__ctor_basecl -> _basecl_promoted = 0 ), ((_au0__Xthis__ctor_basecl )))
# 861 ""
) ) ) ) ;
if (_au0_pr == 79 ){ 
# 863 ""
_au0_pr = 25 ;
error ( (char *)"protectedBC") ;
}
_au1_b -> _basecl_ppp = _au0_pr ;
if (_au0_n ){ 
# 868 ""
if (_au0_n -> _node_base != 123 ){ 
# 869 ""
{ 
# 887 ""
struct ea _au0__V13 ;

# 869 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"BN%n not aTN", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 869 ""
_au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct basecl *)0 ;
} }
{ Pbase _au2_bt ;

# 872 ""
_au2_bt = (((struct basetype *)_au0_n -> _expr__O4.__C4_tp ));
while (_au2_bt -> _node_base == 97 )_au2_bt = (((struct basetype *)_au2_bt -> _basetype_b_name -> _expr__O4.__C4_tp ));
if (_au2_bt -> _node_base != 119 ){ 
# 875 ""
{ 
# 887 ""
struct ea _au0__V14 ;

# 875 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"BN%n not aCN", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 875 ""
_au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct basecl *)0 ;
} }
if (_au0_v ){ 
# 879 ""
if (_au0_v != 77 ){ 
# 887 ""
struct ea _au0__V15 ;

# 879 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"syntax error:%k inBCD", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_i = ((long )_au0_v )), ((((struct ea *)(&
# 879 ""
_au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_b -> _node_base = 77 ;
}
else 
# 883 ""
_au1_b -> _node_base = 85 ;
_au1_b -> _basecl_bclass = (((struct classdef *)_au2_bt -> _basetype_b_name -> _expr__O4.__C4_tp ));
}
}

# 886 ""
return _au1_b ;
}
;

# 888 ""
union _C16 {	/* sizeof _C16 == 4 */

# 889 ""
char *__C16_s ;
TOK __C16_t ;
int __C16_i ;
struct loc __C16_l ;
Pname __C16_pn ;
Ptype __C16_pt ;
Pexpr __C16_pe ;
Pstmt __C16_ps ;
Pbase __C16_pb ;
Pnlist __C16_nl ;
Pslist __C16_sl ;
Pelist __C16_el ;
Pbcl __C16_pbc ;
Pptr __C16_pp ;
PP __C16_p ;
};
typedef union _C16 YYSTYPE ;
extern union _C16 yylval ;

# 905 ""
extern union _C16 yyval ;
extern int yyparse ();
extern TOK la_look ();
extern char la_backup ();
extern int la_cast ();
extern int la_decl ();
extern TOK lalex ();
extern int declTag ;
Ptype in_typedef = 0 ;
Pname in_tag = 0 ;
extern int defer_check ;
extern int must_be_id ;
int DECL_TYPE = 0 ;
int in_arg_list = 0 ;
int in_class_decl = 0 ;
int in_mem_fct = 0 ;
extern Pname syn ()
# 922 ""
{ 
# 923 ""
ll :
# 924 ""
switch (yyparse ( ) ){ 
# 925 ""
case 0 : return (struct name *)0 ;
case 1 : goto ll ;
default : return yyval . __C16_pn ;
}
}
;

# 930 ""
extern int yychar ;
extern short yyerrflag ;
union _C16 yylval ;

# 932 ""
union _C16 yyval ;

# 934 ""
static char check_cast ()
# 935 ""
{ 
# 936 ""
switch ((yychar == -1)? ( (yychar = lalex ( ) ), yychar ) : yychar ){
# 936 ""

# 937 ""
case 97 : case 123 : 
# 938 ""
if ((la_look ( ) == 40 )&& la_cast ( ) ){ 
# 939 ""
must_be_id = 0 ;
# 939 ""

# 940 ""
yychar = 179 ;
}
}
}
;
static char check_decl ()
# 946 ""
{ 
# 947 ""
switch ((yychar == -1)? ( (yychar = lalex ( ) ), yychar ) : yychar ){
# 947 ""

# 948 ""
case 97 : case 123 : 
# 949 ""
if ((la_look ( ) == 40 )&& la_decl ( ) ){ 
# 950 ""
must_be_id = 0 ;
# 950 ""

# 951 ""
DECL_TYPE = yychar ;
yychar = 179 ;
}
}
}
;
static char check_tag ()
# 958 ""
{ 
# 959 ""
switch ((yychar == -1)? ( (yychar = lalex ( ) ), yychar ) : yychar ){
# 959 ""

# 960 ""
case 72 : case 69 : case 73 : 
# 961 ""
declTag = 1 ;
break ;
default : 
# 964 ""
declTag = 0 ;
break ;
}
}
;

# 968 ""
short yyexca [162]= { - 1 , 1 , 0 , - 1 , - 2 , 0 , - 1 ,
# 968 ""
39 , 71 , 22 , 72 , 22 , - 2 , 21 , - 1 , 54 , 155 , 309 , -
# 968 ""
2 , 246 , - 1 , 59 , 13 , 303 , 97 , 303 , 123 , 303 , 155 , 303 , 156 ,
# 968 ""
303 , 179 , 303 , 182 , 303 , - 2 , 246 , - 1 , 106 , 73 , 56 , -
# 968 ""
2 , 53 , - 1 , 231 , 13 , 294 , 97 , 294 , 123 , 294 , 156 , 294 , 179 ,
# 968 ""
294 , 182 , 294 , - 2 , 246 , - 1 , 254 , 1 , 151 , 3 , 151 , 4 ,
# 968 ""
151 , 7 , 151 , 8 , 151 , 9 , 151 , 10 , 151 , 13 , 151 , 16 , 151 , 19 ,
# 968 ""
151 , 20 , 151 , 23 , 151 , 24 , 151 , 28 , 151 , 30 , 151 , 33 , 151 , 34 ,
# 968 ""
151 , 39 , 151 , 40 , 151 , 46 , 151 , 47 , 151 , 50 , 151 , 52 , 151 , 54 ,
# 968 ""
151 , 55 , 151 , 72 , 151 , 73 , 151 , 80 , 151 , 81 , 151 , 82 , 151 , 83 ,
# 968 ""
151 , 84 , 151 , 86 , 151 , 95 , 151 , 97 , 151 , 123 , 151 , 156 , 151 , 160 ,
# 968 ""
151 , 178 , 151 , 179 , 151 , 182 , 151 , - 2 , 0 , - 1 , 316 , 13 ,
# 968 ""
294 , 97 , 294 , 123 , 294 , 156 , 294 , 179 , 294 , 182 , 294 , - 2 , 246 }
# 968 ""
;

# 1051 ""
short yyact [2323]= { 123 , 253 , 150 , 7 , 454 , 8 , 160 , 55 , 256 , 159 , 285 ,
# 1051 ""
52 , 258 , 19 , 325 , 328 , 193 , 267 , 337 , 233 , 12 , 73 , 22 , 60 , 257 ,
# 1051 ""
162 , 74 , 58 , 192 , 134 , 125 , 16 , 180 , 156 , 400 , 44 , 34 , 230 , 136 ,
# 1051 ""
333 , 34 , 109 , 109 , 23 , 26 , 111 , 106 , 112 , 61 , 20 , 65 , 60 , 109 ,
# 1051 ""
72 , 262 , 58 , 45 , 149 , 288 , 109 , 31 , 20 , 54 , 148 , 109 , 18 , 48 ,
# 1051 ""
25 , 20 , 20 , 28 , 152 , 29 , 385 , 164 , 120 , 60 , 274 , 259 , 60 , 58 ,
# 1051 ""
164 , 167 , 58 , 110 , 110 , 330 , 104 , 54 , 49 , 103 , 102 , 247 , 169 , 172 ,
# 1051 ""
110 , 28 , 108 , 29 , 465 , 47 , 109 , 110 , 511 , 109 , 478 , 9 , 110 , 184 ,
# 1051 ""
424 , 114 , 185 , 10 , 181 , 194 , 248 , 54 , 251 , 359 , 54 , 21 , 401 , 218 ,
# 1051 ""
198 , 21 , 12 , 234 , 235 , 236 , 237 , 238 , 239 , 240 , 241 , 242 , 152 , 287 ,
# 1051 ""
361 , 263 , 381 , 144 , 27 , 471 , 71 , 110 , 201 , 154 , 110 , 109 , 205 , 154 ,
# 1051 ""
113 , 346 , 27 , 20 , 229 , 245 , 246 , 453 , 63 , 27 , 27 , 244 , 232 , 243 ,
# 1051 ""
290 , 20 , 249 , 364 , 235 , 254 , 189 , 250 , 197 , 290 , 44 , 356 , 289 , 269 ,
# 1051 ""
33 , 36 , 283 , 344 , 33 , 199 , 195 , 37 , 44 , 355 , 34 , 293 , 110 , 211 ,
# 1051 ""
30 , 279 , 181 , 45 , 265 , 35 , 294 , 338 , 20 , 24 , 107 , 286 , 153 , 24 ,
# 1051 ""
278 , 45 , 153 , 357 , 34 , 186 , 270 , 276 , 339 , 316 , 264 , 187 , 30 , 20 ,
# 1051 ""
282 , 312 , 291 , 292 , 26 , 461 , 320 , 295 , 296 , 297 , 298 , 299 , 300 , 301 ,
# 1051 ""
302 , 303 , 304 , 305 , 306 , 307 , 308 , 309 , 310 , 234 , 311 , 27 , 326 , 25 ,
# 1051 ""
54 , 317 , 34 , 245 , 314 , 31 , 318 , 44 , 321 , 27 , 329 , 315 , 232 , 323 ,
# 1051 ""
34 , 28 , 324 , 29 , 151 , 44 , 331 , 177 , 345 , 343 , 21 , 332 , 347 , 459 ,
# 1051 ""
45 , 231 , 348 , 31 , 173 , 164 , 269 , 269 , 334 , 335 , 351 , 352 , 45 , 28 ,
# 1051 ""
340 , 29 , 27 , 268 , 21 , 117 , 118 , 62 , 154 , 358 , 360 , 53 , 280 , 56 ,
# 1051 ""
191 , 56 , 362 , 57 , 465 , 57 , 69 , 27 , 463 , 464 , 174 , 62 , 363 , 270 ,
# 1051 ""
270 , 268 , 154 , 119 , 228 , 54 , 224 , 523 , 225 , 227 , 403 , 63 , 396 , 33 ,
# 1051 ""
372 , 50 , 21 , 374 , 350 , 383 , 367 , 326 , 373 , 379 , 329 , 329 , 376 , 377 ,
# 1051 ""
21 , 382 , 34 , 368 , 378 , 471 , 469 , 33 , 24 , 386 , 371 , 153 , 347 , 347 ,
# 1051 ""
154 , 145 , 348 , 348 , 388 , 389 , 394 , 390 , 370 , 286 , 353 , 391 , 154 , 392 ,
# 1051 ""
384 , 31 , 24 , 223 , 455 , 153 , 372 , 342 , 145 , 374 , 374 , 28 , 30 , 29 ,
# 1051 ""
273 , 28 , 393 , 29 , 260 , 33 , 228 , 404 , 224 , 26 , 225 , 227 , 196 , 397 ,
# 1051 ""
432 , 416 , 414 , 33 , 408 , 415 , 398 , 232 , 407 , 176 , 30 , 31 , 480 , 268 ,
# 1051 ""
24 , 143 , 155 , 153 , 25 , 12 , 456 , 28 , 458 , 29 , 405 , 457 , 24 , 330 ,
# 1051 ""
481 , 153 , 42 , 406 , 232 , 31 , 69 , 452 , 143 , 28 , 341 , 29 , 252 , 251 ,
# 1051 ""
38 , 522 , 28 , 51 , 29 , 223 , 222 , 205 , 515 , 17 , 485 , 203 , 204 , 493 ,
# 1051 ""
266 , 460 , 322 , 26 , 432 , 432 , 432 , 432 , 432 , 432 , 432 , 432 , 432 , 432 ,
# 1051 ""
432 , 432 , 432 , 432 , 432 , 432 , 491 , 489 , 487 , 319 , 434 , 513 , 25 , 492 ,
# 1051 ""
69 , 115 , 486 , 479 , 488 , 33 , 490 , 178 , 211 , 209 , 71 , 36 , 465 , 26 ,
# 1051 ""
205 , 336 , 463 , 464 , 203 , 204 , 483 , 512 , 30 , 284 , 190 , 261 , 30 , 510 ,
# 1051 ""
46 , 35 , 221 , 64 , 36 , 179 , 222 , 432 , 25 , 517 , 531 , 518 , 530 , 520 ,
# 1051 ""
157 , 31 , 222 , 56 , 534 , 36 , 226 , 57 , 35 , 161 , 99 , 525 , 135 , 471 ,
# 1051 ""
527 , 211 , 13 , 158 , 30 , 410 , 31 , 526 , 56 , 35 , 409 , 528 , 57 , 64 ,
# 1051 ""
402 , 39 , 535 , 349 , 281 , 53 , 30 , 56 , 67 , 70 , 380 , 57 , 40 , 30 ,
# 1051 ""
537 , 494 , 495 , 496 , 497 , 498 , 499 , 500 , 501 , 502 , 503 , 504 , 505 , 506 ,
# 1051 ""
507 , 508 , 509 , 429 , 183 , 425 , 422 , 116 , 105 , 426 , 423 , 430 , 428 , 36 ,
# 1051 ""
66 , 34 , 32 , 26 , 419 , 465 , 14 , 427 , 417 , 463 , 464 , 124 , 145 , 1 ,
# 1051 ""
255 , 2 , 412 , 35 , 133 , 31 , 0 , 420 , 142 , 0 , 0 , 0 , 25 , 418 ,
# 1051 ""
148 , 28 , 0 , 29 , 529 , 0 , 130 , 131 , 0 , 36 , 126 , 59 , 127 , 56 ,
# 1051 ""
129 , 128 , 0 , 57 , 472 , 470 , 471 , 469 , 0 , 0 , 465 , 399 , 56 , 35 ,
# 1051 ""
463 , 464 , 57 , 17 , 411 , 254 , 0 , 121 , 200 , 0 , 0 , 34 , 421 , 140 ,
# 1051 ""
138 , 139 , 141 , 53 , 137 , 56 , 69 , 124 , 145 , 57 , 31 , 387 , 56 , 132 ,
# 1051 ""
133 , 413 , 57 , 0 , 142 , 0 , 0 , 0 , 34 , 472 , 148 , 471 , 469 , 0 ,
# 1051 ""
0 , 200 , 130 , 131 , 68 , 0 , 126 , 0 , 127 , 0 , 129 , 128 , 0 , 166 ,
# 1051 ""
205 , 0 , 0 , 0 , 203 , 204 , 275 , 330 , 465 , 0 , 466 , 0 , 463 , 464 ,
# 1051 ""
0 , 163 , 0 , 28 , 0 , 29 , 0 , 0 , 143 , 140 , 138 , 139 , 141 , 36 ,
# 1051 ""
137 , 53 , 354 , 56 , 33 , 375 , 56 , 57 , 431 , 132 , 57 , 165 , 30 , 212 ,
# 1051 ""
121 , 211 , 209 , 35 , 34 , 0 , 0 , 472 , 470 , 471 , 469 , 0 , 35 , 24 ,
# 1051 ""
124 , 145 , 153 , 0 , 34 , 0 , 0 , 133 , 42 , 166 , 0 , 142 , 53 , 175 ,
# 1051 ""
56 , 0 , 0 , 148 , 57 , 0 , 0 , 0 , 0 , 130 , 131 , 0 , 0 , 126 ,
# 1051 ""
0 , 127 , 0 , 129 , 128 , 0 , 266 , 0 , 0 , 0 , 0 , 0 , 95 , 28 ,
# 1051 ""
33 , 29 , 0 , 0 , 122 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 94 , 0 ,
# 1051 ""
0 , 143 , 140 , 138 , 139 , 141 , 0 , 137 , 35 , 24 , 0 , 33 , 153 , 0 ,
# 1051 ""
0 , 87 , 132 , 88 , 165 , 96 , 0 , 89 , 90 , 0 , 0 , 77 , 0 , 78 ,
# 1051 ""
30 , 75 , 76 , 0 , 42 , 0 , 46 , 0 , 0 , 0 , 0 , 80 , 79 , 85 ,
# 1051 ""
86 , 0 , 166 , 93 , 97 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 266 , 0 , 0 , 0 , 0 , 0 , 121 , 92 , 84 , 82 , 83 , 81 ,
# 1051 ""
91 , 0 , 100 , 0 , 0 , 0 , 0 , 33 , 124 , 145 , 0 , 122 , 465 , 0 ,
# 1051 ""
466 , 133 , 463 , 464 , 205 , 142 , 206 , 33 , 203 , 204 , 0 , 148 , 468 , 467 ,
# 1051 ""
101 , 35 , 24 , 130 , 131 , 153 , 0 , 126 , 0 , 127 , 30 , 129 , 128 , 0 ,
# 1051 ""
0 , 0 , 46 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 472 , 470 , 471 ,
# 1051 ""
469 , 0 , 163 , 212 , 210 , 211 , 209 , 0 , 0 , 143 , 140 , 138 , 139 , 141 ,
# 1051 ""
0 , 137 , 0 , 0 , 0 , 121 , 0 , 0 , 0 , 0 , 132 , 0 , 146 , 0 ,
# 1051 ""
0 , 98 , 0 , 0 , 0 , 124 , 145 , 0 , 0 , 205 , 0 , 0 , 133 , 203 ,
# 1051 ""
204 , 0 , 142 , 0 , 0 , 0 , 0 , 0 , 148 , 170 , 147 , 0 , 0 , 0 ,
# 1051 ""
130 , 131 , 0 , 0 , 168 , 0 , 127 , 0 , 129 , 128 , 0 , 0 , 0 , 0 ,
# 1051 ""
465 , 0 , 466 , 0 , 463 , 464 , 0 , 0 , 212 , 210 , 211 , 209 , 0 , 163 ,
# 1051 ""
468 , 121 , 0 , 0 , 0 , 122 , 143 , 140 , 138 , 139 , 141 , 0 , 137 , 0 ,
# 1051 ""
0 , 124 , 145 , 0 , 0 , 0 , 430 , 132 , 133 , 35 , 0 , 0 , 142 , 472 ,
# 1051 ""
470 , 471 , 469 , 0 , 148 , 0 , 124 , 145 , 0 , 0 , 130 , 131 , 0 , 133 ,
# 1051 ""
126 , 0 , 127 , 142 , 129 , 128 , 0 , 0 , 0 , 148 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 130 , 131 , 0 , 0 , 126 , 0 , 127 , 0 , 129 , 128 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 143 , 140 , 138 , 139 , 141 , 0 , 137 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 122 , 132 , 0 , 146 , 0 , 143 , 140 , 138 , 139 , 141 , 0 , 137 ,
# 1051 ""
0 , 171 , 124 , 145 , 0 , 0 , 35 , 0 , 132 , 133 , 146 , 0 , 0 , 142 ,
# 1051 ""
0 , 0 , 0 , 147 , 0 , 148 , 0 , 514 , 0 , 0 , 0 , 130 , 131 , 0 ,
# 1051 ""
0 , 126 , 0 , 127 , 0 , 129 , 128 , 0 , 147 , 0 , 205 , 0 , 206 , 0 ,
# 1051 ""
203 , 204 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 208 , 207 , 122 , 0 ,
# 1051 ""
0 , 0 , 0 , 143 , 140 , 138 , 139 , 141 , 0 , 137 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 35 , 431 , 132 , 0 , 146 , 124 , 145 , 212 , 210 , 211 , 209 , 0 ,
# 1051 ""
133 , 0 , 0 , 0 , 142 , 0 , 0 , 35 , 0 , 0 , 148 , 0 , 482 , 0 ,
# 1051 ""
0 , 0 , 130 , 131 , 147 , 0 , 126 , 0 , 127 , 0 , 129 , 128 , 0 , 0 ,
# 1051 ""
465 , 0 , 466 , 0 , 463 , 464 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
468 , 467 , 473 , 474 , 477 , 0 , 0 , 0 , 143 , 140 , 138 , 139 , 141 , 220 ,
# 1051 ""
137 , 124 , 145 , 0 , 0 , 0 , 0 , 0 , 133 , 132 , 0 , 146 , 142 , 472 ,
# 1051 ""
470 , 471 , 469 , 35 , 148 , 0 , 313 , 0 , 0 , 0 , 130 , 131 , 0 , 0 ,
# 1051 ""
126 , 0 , 127 , 0 , 129 , 128 , 0 , 0 , 0 , 147 , 0 , 4 , 11 , 0 ,
# 1051 ""
0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 34 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 143 , 140 , 138 , 139 , 141 , 26 , 137 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 124 , 145 , 132 , 220 , 146 , 0 , 0 , 133 , 31 , 0 , 0 , 142 , 0 ,
# 1051 ""
0 , 0 , 25 , 0 , 148 , 28 , 219 , 29 , 35 , 0 , 130 , 131 , 0 , 0 ,
# 1051 ""
126 , 0 , 127 , 147 , 129 , 128 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 3 ,
# 1051 ""
0 , 6 , 0 , 0 , 0 , 0 , 0 , 17 , 0 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 143 , 140 , 138 , 139 , 141 , 0 , 137 , 465 , 21 , 466 , 220 , 463 ,
# 1051 ""
464 , 0 , 0 , 132 , 0 , 146 , 0 , 0 , 0 , 468 , 467 , 473 , 474 , 477 ,
# 1051 ""
0 , 462 , 35 , 0 , 0 , 0 , 0 , 0 , 15 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 0 , 147 , 0 , 124 , 145 , 475 , 472 , 470 , 471 , 469 , 133 , 0 ,
# 1051 ""
0 , 0 , 142 , 0 , 0 , 0 , 0 , 0 , 148 , 0 , 0 , 0 , 0 , 33 ,
# 1051 ""
130 , 131 , 0 , 36 , 126 , 0 , 127 , 0 , 129 , 128 , 0 , 0 , 220 , 0 ,
# 1051 ""
0 , 0 , 30 , 0 , 0 , 0 , 0 , 35 , 24 , 0 , 0 , 5 , 0 , 121 ,
# 1051 ""
0 , 0 , 35 , 0 , 0 , 0 , 143 , 140 , 138 , 139 , 141 , 0 , 137 , 124 ,
# 1051 ""
145 , 0 , 0 , 0 , 0 , 0 , 133 , 132 , 0 , 146 , 142 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 148 , 0 , 0 , 0 , 0 , 0 , 130 , 131 , 0 , 0 , 126 , 34 ,
# 1051 ""
127 , 0 , 129 , 128 , 0 , 0 , 0 , 147 , 0 , 0 , 26 , 205 , 0 , 206 ,
# 1051 ""
0 , 203 , 204 , 0 , 0 , 0 , 0 , 163 , 0 , 0 , 0 , 208 , 31 , 0 ,
# 1051 ""
143 , 140 , 138 , 139 , 141 , 25 , 137 , 0 , 28 , 0 , 29 , 0 , 124 , 145 ,
# 1051 ""
0 , 132 , 220 , 0 , 0 , 133 , 0 , 0 , 0 , 142 , 212 , 210 , 211 , 209 ,
# 1051 ""
0 , 148 , 0 , 0 , 182 , 0 , 35 , 130 , 131 , 0 , 17 , 126 , 34 , 127 ,
# 1051 ""
0 , 129 , 128 , 0 , 0 , 0 , 205 , 0 , 206 , 26 , 203 , 204 , 0 , 21 ,
# 1051 ""
0 , 0 , 0 , 0 , 0 , 0 , 208 , 207 , 213 , 214 , 217 , 31 , 202 , 272 ,
# 1051 ""
140 , 138 , 139 , 141 , 25 , 137 , 0 , 28 , 0 , 29 , 122 , 15 , 0 , 0 ,
# 1051 ""
132 , 0 , 146 , 0 , 215 , 212 , 210 , 211 , 209 , 124 , 145 , 0 , 49 , 0 ,
# 1051 ""
35 , 41 , 133 , 0 , 0 , 0 , 142 , 0 , 0 , 47 , 0 , 0 , 148 , 0 ,
# 1051 ""
147 , 0 , 33 , 0 , 130 , 131 , 36 , 0 , 0 , 0 , 0 , 0 , 42 , 0 ,
# 1051 ""
0 , 0 , 0 , 0 , 0 , 30 , 0 , 188 , 0 , 0 , 35 , 24 , 0 , 0 ,
# 1051 ""
153 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 220 , 43 , 140 , 138 , 139 ,
# 1051 ""
141 , 0 , 137 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 132 , 450 , 35 ,
# 1051 ""
440 , 446 , 0 , 0 , 441 , 447 , 0 , 439 , 0 , 0 , 0 , 0 , 0 , 437 ,
# 1051 ""
0 , 33 , 442 , 435 , 0 , 36 , 0 , 0 , 0 , 0 , 0 , 443 , 0 , 0 ,
# 1051 ""
0 , 0 , 436 , 0 , 30 , 0 , 536 , 0 , 438 , 35 , 46 , 0 , 0 , 0 ,
# 1051 ""
0 , 205 , 0 , 206 , 0 , 203 , 204 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 208 , 207 , 213 , 214 , 217 , 220 , 202 , 216 , 0 , 451 , 0 , 0 , 433 ,
# 1051 ""
0 , 445 , 0 , 0 , 0 , 0 , 0 , 444 , 0 , 0 , 35 , 0 , 0 , 215 ,
# 1051 ""
212 , 210 , 211 , 209 , 205 , 0 , 206 , 0 , 203 , 204 , 448 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 0 , 0 , 208 , 207 , 213 , 214 , 217 , 0 , 202 , 216 , 533 , 0 ,
# 1051 ""
532 , 0 , 0 , 0 , 0 , 0 , 0 , 205 , 449 , 206 , 0 , 203 , 204 , 0 ,
# 1051 ""
0 , 0 , 215 , 212 , 210 , 211 , 209 , 208 , 207 , 213 , 214 , 217 , 0 , 202 ,
# 1051 ""
216 , 0 , 0 , 524 , 0 , 0 , 0 , 0 , 0 , 0 , 205 , 0 , 206 , 0 ,
# 1051 ""
203 , 204 , 0 , 0 , 0 , 215 , 212 , 210 , 211 , 209 , 208 , 207 , 213 , 214 ,
# 1051 ""
217 , 0 , 202 , 216 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 465 ,
# 1051 ""
0 , 466 , 0 , 463 , 464 , 0 , 0 , 0 , 215 , 212 , 210 , 211 , 209 , 468 ,
# 1051 ""
467 , 473 , 474 , 477 , 521 , 462 , 476 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 205 , 0 , 206 , 0 , 203 , 204 , 0 , 0 , 0 , 475 , 472 , 470 ,
# 1051 ""
471 , 469 , 208 , 207 , 213 , 214 , 217 , 519 , 202 , 216 , 516 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 0 , 0 , 0 , 205 , 0 , 206 , 0 , 203 , 204 , 0 , 0 , 0 ,
# 1051 ""
215 , 212 , 210 , 211 , 209 , 208 , 207 , 213 , 214 , 217 , 0 , 202 , 216 , 0 ,
# 1051 ""
0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 205 , 0 , 206 , 0 , 203 , 204 ,
# 1051 ""
0 , 0 , 0 , 215 , 212 , 210 , 211 , 209 , 208 , 207 , 213 , 214 , 217 , 0 ,
# 1051 ""
202 , 216 , 484 , 0 , 395 , 0 , 0 , 0 , 0 , 0 , 0 , 205 , 0 , 206 ,
# 1051 ""
0 , 203 , 204 , 0 , 0 , 0 , 215 , 212 , 210 , 211 , 209 , 208 , 207 , 213 ,
# 1051 ""
214 , 217 , 0 , 202 , 216 , 0 , 0 , 369 , 0 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
205 , 0 , 206 , 0 , 203 , 204 , 0 , 0 , 0 , 215 , 212 , 210 , 211 , 209 ,
# 1051 ""
208 , 207 , 213 , 214 , 217 , 0 , 202 , 216 , 0 , 0 , 366 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 0 , 205 , 0 , 206 , 0 , 203 , 204 , 0 , 0 , 0 , 215 , 212 ,
# 1051 ""
210 , 211 , 209 , 208 , 207 , 213 , 214 , 217 , 0 , 202 , 216 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 0 , 0 , 0 , 0 , 205 , 0 , 206 , 0 , 203 , 204 , 0 , 0 ,
# 1051 ""
0 , 215 , 212 , 210 , 211 , 209 , 208 , 207 , 213 , 214 , 217 , 365 , 202 , 216 ,
# 1051 ""
327 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 205 , 0 , 206 , 0 , 203 ,
# 1051 ""
204 , 0 , 0 , 0 , 215 , 212 , 210 , 211 , 209 , 208 , 207 , 213 , 214 , 217 ,
# 1051 ""
0 , 202 , 216 , 0 , 0 , 271 , 0 , 0 , 0 , 0 , 0 , 0 , 205 , 0 ,
# 1051 ""
206 , 0 , 203 , 204 , 0 , 0 , 0 , 215 , 212 , 210 , 211 , 209 , 208 , 207 ,
# 1051 ""
213 , 214 , 217 , 0 , 202 , 216 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 465 , 0 , 466 , 0 , 463 , 464 , 0 , 0 , 0 , 215 , 212 , 210 , 211 ,
# 1051 ""
209 , 468 , 467 , 473 , 474 , 477 , 0 , 462 , 476 , 0 , 465 , 0 , 466 , 0 ,
# 1051 ""
463 , 464 , 0 , 0 , 205 , 0 , 206 , 0 , 203 , 204 , 468 , 467 , 473 , 475 ,
# 1051 ""
472 , 470 , 471 , 469 , 208 , 207 , 213 , 214 , 217 , 0 , 0 , 0 , 0 , 205 ,
# 1051 ""
0 , 206 , 0 , 203 , 204 , 0 , 0 , 0 , 0 , 472 , 470 , 471 , 469 , 208 ,
# 1051 ""
207 , 213 , 0 , 212 , 210 , 211 , 209 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
# 1051 ""
0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 212 , 210 ,
# 1051 ""
211 , 209 } ;

# 1285 ""
short yypact [538]= { 1310 , - 1000 , - 1000 , - 1000 , - 1000 , 113 , -
# 1285 ""
1000 , - 1000 , - 1000 , - 1000 , - 1000 , 405 , 1592 , 262 , - 1000 ,
# 1285 ""
598 , - 1000 , 271 , 476 , 578 , 374 , - 1000 , - 1000 , - 1000 , -
# 1285 ""
1000 , - 70 , 798 , - 1000 , - 6 , - 7 , - 10 , - 1000 ,
# 1285 ""
- 1000 , 24 , - 28 , - 1000 , - 1000 , - 1000 , 29 , 522 , 225 ,
# 1285 ""
- 1000 , - 1000 , 598 , - 1000 , - 1000 , - 1000 , 253 , - 1000 ,
# 1285 ""
1025 , - 1000 , 198 , - 1000 , 378 , 653 , - 1000 , 1025 , - 1000 , -
# 1285 ""
1000 , 959 , - 1000 , 250 , 201 , - 1000 , 270 , - 1000 , - 1000 , 632 ,
# 1285 ""
598 , - 1000 , 739 , 598 , - 1000 , - 1000 , - 1000 , - 1000 , -
# 1285 ""
1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , -
# 1285 ""
1000 , - 1000 , - 1000 , - 1000 , 371 , 227 , - 1000 , - 1000 , -
# 1285 ""
1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , -
# 1285 ""
1000 , 397 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , 1523 , 236 ,
# 1285 ""
- 1000 , - 1000 , - 1000 , - 1000 , 34 , 112 , - 1000 , 360 , 198 ,
# 1285 ""
878 , 20 , - 1000 , 1025 , 1563 , 1319 , 508 , 355 , 238 , 1421 , 1421 , 1421 , 1421 ,
# 1285 ""
1421 , 1421 , 1421 , 1421 , 1421 , - 1000 , - 1000 , 744 , - 1000 , - 1000 ,
# 1285 ""
- 1000 , - 1000 , - 1000 , - 1000 , - 1000 , 68 , 798 , 404 , 403 ,
# 1285 ""
- 1000 , 97 , - 1000 , - 16 , 1592 , - 1000 , - 1000 , - 19 ,
# 1285 ""
352 , - 17 , 146 , - 1000 , - 1000 , - 1000 , 1563 , 878 , 336 , 404 ,
# 1285 ""
403 , 2143 , 1554 , 348 , - 20 , 374 , - 1000 , - 1000 , - 1000 , -
# 1285 ""
1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , 340 , - 1000 ,
# 1285 ""
- 1000 , - 1000 , 135 , 122 , - 1000 , 234 , 438 , 108 , - 39 , 103 ,
# 1285 ""
- 1000 , 153 , 34 , 118 , 97 , - 1000 , - 1000 , 522 , 1563 , 1025 , 1025 ,
# 1285 ""
1025 , 1025 , 1025 , 1025 , 1025 , 1025 , 1025 , 1025 , 1025 , 1025 , 1025 , 1025 , 1025 , 1025 ,
# 1285 ""
355 , 1025 , 428 , 1249 , 176 , - 1000 , 1025 , 359 , 1421 , 338 , 878 , - 1000 ,
# 1285 ""
- 1000 , 1485 , 250 , 758 , 283 , 355 , 355 , 355 , 355 , 283 , 283 , 283 , 283 ,
# 1285 ""
1635 , 2112 , 678 , - 1000 , 798 , - 84 , - 1000 , - 1000 , 878 , 878 ,
# 1285 ""
- 1000 , - 56 , 144 , - 1000 , 878 , 401 , - 1000 , - 1000 , 341 ,
# 1285 ""
27 , - 1000 , 878 , 78 , - 1000 , 490 , - 1000 , 214 , 240 , - 1000 ,
# 1285 ""
330 , - 1000 , - 1000 , 700 , - 1000 , - 1000 , - 1000 , - 1000 ,
# 1285 ""
- 1000 , 116 , 104 , - 1000 , 139 , - 1000 , - 1000 , 21 , - 38 ,
# 1285 ""
- 1000 , 34 , 1025 , 94 , - 1000 , - 1000 , 1563 , 99 , 99 , - 1000 ,
# 1285 ""
936 , 1498 , 861 , 451 , 661 , - 1000 , 402 , 1119 , 2228 , 1563 , 1563 , 2081 , 2050 ,
# 1285 ""
355 , 1025 , - 1000 , - 1000 , 1485 , 2019 , - 1000 , - 1000 , 283 , -
# 1285 ""
1000 , - 1000 , 328 , 316 , 264 , 340 , - 1000 , 703 , 390 , 46 , - 1000 ,
# 1285 ""
- 1000 , - 1000 , 310 , 301 , - 1000 , - 1000 , 65 , - 16 , 297 ,
# 1285 ""
878 , - 24 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , -
# 1285 ""
1000 , 878 , - 1000 , 509 , 639 , 396 , 396 , - 1000 , - 1000 , - 39 ,
# 1285 ""
- 1000 , - 21 , - 1000 , - 21 , - 1000 , 1563 , - 1000 , 1025 ,
# 1285 ""
1421 , 1988 , 290 , - 1000 , - 1000 , 23 , - 1000 , 264 , - 1000 , -
# 1285 ""
1000 , 264 , 611 , - 1000 , - 1000 , 47 , - 1000 , - 1000 , - 1000 ,
# 1285 ""
288 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , -
# 1285 ""
1000 , - 1000 , 2205 , 355 , 1421 , 23 , - 1000 , - 1000 , 509 , - 1000 ,
# 1285 ""
- 1000 , 587 , - 1000 , 355 , - 1000 , - 1000 , - 1000 , - 1000 ,
# 1285 ""
- 1000 , 1730 , - 1000 , 1025 , 77 , - 1000 , - 1000 , - 1000 , 339 ,
# 1285 ""
339 , 388 , 339 , 207 , - 1000 , 157 , 2174 , - 1000 , - 1000 , 25 , -
# 1285 ""
1000 , 375 , 1185 , 498 , 355 , - 1000 , - 1000 , - 1000 , - 1000 , -
# 1285 ""
1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , -
# 1285 ""
1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , - 1000 , -
# 1285 ""
1000 , 1957 , 97 , - 1000 , 1025 , - 1000 , - 1000 , - 1000 , - 1000 ,
# 1285 ""
1025 , - 1000 , 1044 , 1044 , 1044 , 1044 , 1044 , 1044 , 1044 , 1044 , 1044 , 1044 , 1044 ,
# 1285 ""
1044 , 1044 , 1044 , 1044 , 1044 , - 1000 , - 1000 , 22 , 355 , 1025 , 1110 , -
# 1285 ""
1000 , - 1000 , 441 , 1926 , - 1000 , - 1000 , - 1000 , - 1000 , 1895 ,
# 1285 ""
- 1000 , 1356 , 49 , 49 , - 1000 , 554 , 969 , 669 , 449 , 601 , - 1000 ,
# 1285 ""
259 , 855 , 2197 , 1356 , 1356 , 1864 , 407 , 285 , 1833 , 355 , 1025 , - 1000 , -
# 1285 ""
1000 , 1025 , - 1000 , - 1000 , - 1000 , 1044 , 339 , - 1000 , 1421 , 1802 ,
# 1285 ""
- 1000 , 1771 , - 1000 , 1193 , - 1000 , 355 , 1421 , 1025 , 355 , 1726 , -
# 1285 ""
1000 , - 1000 } ;

# 1340 ""
short yypgo [70]= { 0 , 614 , 112 , 106 , 5 , 448 , 57 , 613 , 8 , 2 , 612 ,
# 1340 ""
7 , 13 , 19 , 605 , 43 , 28 , 16 , 12 , 601 , 22 , 593 , 589 , 66 , 569 ,
# 1340 ""
31 , 545 , 6 , 567 , 34 , 557 , 1 , 553 , 548 , 546 , 33 , 25 , 109 , 0 ,
# 1340 ""
29 , 541 , 15 , 30 , 32 , 26 , 539 , 17 , 9 , 538 , 11 , 529 , 14 , 37 ,
# 1340 ""
4 , 140 , 65 , 21 , 512 , 511 , 510 , 10 , 48 , 502 , 490 , 483 , 480 , 479 ,
# 1340 ""
460 , 458 , 38 } ;

# 1348 ""
short yyr1 [322]= { 0 , 10 , 10 , 10 , 10 , 10 , 1 , 1 , 1 , 1 , 1 ,
# 1348 ""
2 , 4 , 3 , 6 , 6 , 7 , 7 , 8 , 8 , 5 , 5 , 23 , 23 , 23 ,
# 1348 ""
23 , 24 , 24 , 9 , 9 , 14 , 14 , 14 , 14 , 14 , 14 , 13 , 13 , 13 ,
# 1348 ""
13 , 13 , 13 , 15 , 15 , 15 , 15 , 16 , 16 , 17 , 17 , 17 , 20 , 20 ,
# 1348 ""
20 , 20 , 58 , 58 , 59 , 59 , 60 , 60 , 60 , 60 , 60 , 19 , 19 , 18 ,
# 1348 ""
18 , 21 , 21 , 22 , 22 , 22 , 22 , 22 , 22 , 22 , 22 , 22 , 25 , 25 ,
# 1348 ""
25 , 25 , 56 , 56 , 56 , 56 , 56 , 56 , 56 , 56 , 56 , 56 , 56 , 56 ,
# 1348 ""
56 , 56 , 56 , 56 , 56 , 56 , 56 , 56 , 56 , 56 , 56 , 56 , 55 , 55 ,
# 1348 ""
55 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 , 26 ,
# 1348 ""
26 , 26 , 26 , 26 , 26 , 26 , 46 , 46 , 46 , 46 , 46 , 46 , 46 , 51 ,
# 1348 ""
51 , 51 , 41 , 41 , 41 , 41 , 41 , 43 , 43 , 28 , 28 , 29 , 30 , 53 ,
# 1348 ""
62 , 31 , 31 , 31 , 33 , 33 , 33 , 33 , 63 , 33 , 33 , 64 , 64 , 64 ,
# 1348 ""
64 , 64 , 64 , 64 , 64 , 64 , 64 , 64 , 64 , 64 , 64 , 64 , 64 , 64 ,
# 1348 ""
32 , 32 , 32 , 32 , 32 , 32 , 32 , 32 , 32 , 32 , 32 , 65 , 32 , 32 ,
# 1348 ""
66 , 32 , 67 , 32 , 68 , 32 , 35 , 34 , 34 , 27 , 27 , 37 , 37 , 37 ,
# 1348 ""
37 , 37 , 37 , 37 , 37 , 37 , 37 , 37 , 37 , 37 , 37 , 37 , 37 , 37 ,
# 1348 ""
37 , 37 , 37 , 37 , 36 , 36 , 36 , 36 , 36 , 36 , 36 , 36 , 36 , 36 ,
# 1348 ""
36 , 36 , 36 , 36 , 36 , 36 , 36 , 36 , 36 , 36 , 36 , 36 , 38 , 38 ,
# 1348 ""
38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 ,
# 1348 ""
38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 , 38 ,
# 1348 ""
40 , 40 , 40 , 40 , 40 , 40 , 40 , 54 , 54 , 39 , 39 , 39 , 39 , 39 ,
# 1348 ""
39 , 39 , 42 , 69 , 45 , 45 , 45 , 45 , 44 , 52 , 48 , 48 , 61 , 49 ,
# 1348 ""
49 , 50 , 50 , 47 , 47 , 57 , 57 , 57 , 12 , 12 , 12 , 12 , 12 , 12 ,
# 1348 ""
12 , 11 , 11 } ;

# 1382 ""
short yyr2 [322]= { 0 , 1 , 1 , 1 , 2 , 1 , 1 , 1 , 1 , 1 , 5 ,
# 1382 ""
2 , 5 , 4 , 2 , 0 , 1 , 3 , 3 , 4 , 2 , 0 , 1 , 3 , 2 ,
# 1382 ""
3 , 1 , 3 , 3 , 2 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 2 , 2 ,
# 1382 ""
2 , 2 , 2 , 4 , 5 , 2 , 2 , 1 , 3 , 1 , 3 , 0 , 3 , 4 ,
# 1382 ""
2 , 2 , 2 , 0 , 1 , 3 , 1 , 2 , 2 , 3 , 3 , 2 , 4 , 1 ,
# 1382 ""
1 , 2 , 0 , 1 , 2 , 2 , 1 , 1 , 1 , 2 , 3 , 3 , 1 , 2 ,
# 1382 ""
2 , 2 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 ,
# 1382 ""
2 , 2 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 2 ,
# 1382 ""
3 , 2 , 3 , 4 , 2 , 4 , 6 , 4 , 3 , 4 , 6 , 1 , 3 , 2 ,
# 1382 ""
2 , 2 , 2 , 2 , 2 , 3 , 1 , 2 , 0 , 2 , 2 , 2 , 3 , 0 ,
# 1382 ""
2 , 2 , 0 , 2 , 2 , 4 , 4 , 0 , 2 , 0 , 2 , 2 , 0 , 3 ,
# 1382 ""
0 , 4 , 2 , 3 , 1 , 1 , 1 , 2 , 0 , 5 , 4 , 1 , 1 , 1 ,
# 1382 ""
1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 ,
# 1382 ""
2 , 2 , 1 , 3 , 3 , 1 , 1 , 1 , 3 , 5 , 3 , 0 , 9 , 3 ,
# 1382 ""
0 , 4 , 0 , 5 , 0 , 4 , 1 , 1 , 3 , 1 , 3 , 3 , 3 , 3 ,
# 1382 ""
3 , 3 , 3 , 3 , 3 , 3 , 3 , 3 , 3 , 3 , 3 , 3 , 5 , 2 ,
# 1382 ""
5 , 3 , 6 , 1 , 3 , 3 , 3 , 3 , 3 , 3 , 3 , 3 , 3 , 3 ,
# 1382 ""
3 , 3 , 3 , 3 , 3 , 5 , 2 , 5 , 3 , 6 , 1 , 0 , 2 , 2 ,
# 1382 ""
3 , 3 , 2 , 2 , 2 , 2 , 2 , 2 , 2 , 2 , 2 , 2 , 2 , 4 ,
# 1382 ""
3 , 3 , 3 , 3 , 3 , 1 , 1 , 3 , 1 , 1 , 1 , 1 , 1 , 1 ,
# 1382 ""
4 , 4 , 5 , 5 , 6 , 6 , 4 , 1 , 1 , 1 , 2 , 2 , 3 , 2 ,
# 1382 ""
3 , 3 , 4 , 1 , 1 , 1 , 2 , 2 , 2 , 2 , 2 , 4 , 1 , 4 ,
# 1382 ""
5 , 3 , 1 , 1 , 0 , 0 , 1 , 2 , 1 , 1 , 2 , 2 , 2 , 1 ,
# 1382 ""
2 , 3 , 1 } ;

# 1416 ""
short yychk [538]= { - 1000 , - 10 , - 1 , 72 , 0 , 182 , 74 , -
# 1416 ""
9 , - 4 , - 3 , - 2 , 1 , - 13 , - 26 , - 14 ,
# 1416 ""
123 , - 25 , 80 , - 55 , - 12 , - 61 , 97 , - 20 , -
# 1416 ""
15 , 179 , 47 , 24 , - 54 , 50 , 52 , 173 , 40 , - 19 , 156 , 13 ,
# 1416 ""
178 , 160 , 73 , 40 , - 26 , - 24 , 72 , 97 , 123 , - 20 , -
# 1416 ""
15 , 179 , 80 , - 23 , 69 , 72 , - 5 , - 49 , 40 , - 61 ,
# 1416 ""
- 11 , 42 , 46 , - 49 , 40 , - 11 , - 61 , 45 , - 54 ,
# 1416 ""
80 , - 25 , 123 , - 26 , 123 , 97 , - 26 , 123 , 123 , - 56 ,
# 1416 ""
- 44 , 54 , 55 , 50 , 52 , 65 , 64 , 94 , 92 , 93 , 91 , 66 , 67 ,
# 1416 ""
40 , 42 , 46 , 47 , 95 , 90 , 70 , 23 , 9 , 44 , 71 , 180 , - 45 ,
# 1416 ""
97 , 123 , 97 , 97 , 97 , - 21 , - 18 , 179 , 73 , 80 , 123 , 73 ,
# 1416 ""
- 18 , 179 , 81 , - 5 , 70 , 71 , 72 , 69 , - 36 , 9 , 160 ,
# 1416 ""
- 38 , 23 , - 42 , 50 , 52 , 55 , 54 , 46 , 47 , 95 , 30 , -
# 1416 ""
39 , - 40 , - 69 , 86 , 82 , 83 , 81 , 84 , 34 , 80 , - 54 ,
# 1416 ""
24 , 97 , 123 , 40 , - 6 , - 9 , 69 , - 13 , 182 , 123 , 41 ,
# 1416 ""
- 35 , - 50 , - 34 , - 47 , - 27 , - 48 , - 36 ,
# 1416 ""
73 , - 13 , 97 , 123 , - 36 , 50 , - 35 , 41 , 173 , - 25 ,
# 1416 ""
80 , 45 , 41 , 41 , 43 , 97 , 123 , - 43 , - 12 , 74 , - 22 ,
# 1416 ""
- 9 , - 4 , - 3 , - 2 , 175 , - 55 , - 58 , 69 ,
# 1416 ""
- 16 , - 17 , 80 , 73 , 41 , - 6 , - 27 , - 23 , -
# 1416 ""
26 , - 36 , 70 , 54 , 55 , 50 , 52 , 65 , 64 , 94 , 92 , 93 , 91 ,
# 1416 ""
66 , 67 , 90 , 71 , 68 , - 38 , 42 , 160 , 9 , 23 , 95 , 42 , 44 ,
# 1416 ""
180 , 45 , 40 , - 42 , - 52 , 40 , - 69 , - 13 , - 38 ,
# 1416 ""
- 38 , - 38 , - 38 , - 38 , - 38 , - 38 , - 38 ,
# 1416 ""
- 38 , - 42 , - 36 , - 13 , - 18 , 24 , 47 , - 56 ,
# 1416 ""
- 44 , 40 , 40 , - 31 , 73 , - 7 , - 8 , 40 , - 18 ,
# 1416 ""
97 , 41 , - 57 , 71 , 155 , 71 , - 35 , 123 , - 46 , 80 , -
# 1416 ""
12 , - 61 , 43 , 80 , 41 , 97 , - 26 , - 43 , 97 , 72 , 72 ,
# 1416 ""
69 , 123 , - 25 , 73 , - 59 , - 60 , - 18 , 175 , 97 , 74 ,
# 1416 ""
71 , 70 , - 16 , 72 , - 31 , - 36 , - 36 , - 36 , -
# 1416 ""
36 , - 36 , - 36 , - 36 , - 36 , - 36 , - 36 , -
# 1416 ""
36 , - 36 , - 36 , - 36 , - 36 , - 36 , - 36 , -
# 1416 ""
38 , 42 , - 42 , - 52 , 40 , - 36 , - 39 , 123 , - 38 ,
# 1416 ""
- 39 , 123 , - 35 , - 35 , - 51 , - 12 , 41 , - 41 ,
# 1416 ""
- 12 , 40 , - 56 , - 44 , 123 , - 35 , - 35 , - 62 ,
# 1416 ""
74 , 256 , 71 , - 35 , 40 , 41 , - 47 , 155 , - 27 , 74 , -
# 1416 ""
11 , - 49 , 70 , 123 , - 46 , - 46 , 41 , 41 , 72 , 72 , 71 ,
# 1416 ""
- 18 , 97 , - 18 , 175 , - 17 , - 36 , 74 , 69 , 43 , -
# 1416 ""
36 , - 35 , 43 , 41 , 41 , - 11 , - 51 , - 11 , 41 , -
# 1416 ""
41 , - 41 , 41 , 41 , - 28 , 74 , - 8 , 41 , - 35 , 97 ,
# 1416 ""
- 27 , 41 , - 49 , - 49 , - 60 , - 18 , - 18 , -
# 1416 ""
36 , - 38 , 43 , 41 , - 42 , - 52 , 41 , - 29 , 74 , -
# 1416 ""
30 , 41 , - 38 , - 42 , - 52 , - 49 , - 11 , - 32 ,
# 1416 ""
- 33 , 72 , 28 , 97 , - 9 , - 4 , - 31 , 20 , 39 , 16 ,
# 1416 ""
33 , 80 , 4 , 8 , - 37 , 3 , 7 , 19 , 10 , 1 , 9 , 160 , -
# 1416 ""
38 , 72 , - 64 , 20 , 33 , 16 , 39 , 10 , 3 , 7 , 19 , 28 , 80 ,
# 1416 ""
74 , 4 , 8 , 97 , 123 , 1 , 69 , - 36 , 81 , - 53 , 40 , -
# 1416 ""
53 , 40 , - 53 , 69 , - 67 , 69 , 70 , 54 , 55 , 50 , 52 , 65 ,
# 1416 ""
64 , 94 , 92 , 93 , 91 , 66 , 67 , 90 , 71 , 68 , 80 , - 63 , 40 ,
# 1416 ""
- 38 , 42 , 9 , 72 , - 31 , - 29 , - 36 , - 29 , -
# 1416 ""
65 , - 29 , - 66 , - 36 , - 68 , - 37 , - 37 , -
# 1416 ""
37 , - 37 , - 37 , - 37 , - 37 , - 37 , - 37 , -
# 1416 ""
37 , - 37 , - 37 , - 37 , - 37 , - 37 , - 37 , -
# 1416 ""
29 , 81 , - 36 , - 38 , 42 , 12 , 41 , - 29 , - 29 , 69 ,
# 1416 ""
- 29 , 69 , 39 , 41 , 43 , - 36 , - 29 , - 36 , - 29 ,
# 1416 ""
- 37 , - 53 , - 38 , 43 , 72 , - 38 , - 36 , 41 , -
# 1416 ""
29 } ;

# 1471 ""
short yydef [538]= { 0 , - 2 , 1 , 2 , 3 , 31 , 5 , 6 , 7 , 8 ,
# 1471 ""
9 , 0 , 0 , 21 , 36 , 32 , 120 , 79 , 0 , 0 , 0 , 30 , 33 , 34 ,
# 1471 ""
35 , 0 , 0 , 107 , 313 , 314 , 318 , 303 , 69 , 0 , 0 , 284 , 285 , 4 ,
# 1471 ""
0 , - 2 , 0 , 29 , 37 , 38 , 39 , 40 , 41 , 79 , 26 , 246 , 11 ,
# 1471 ""
15 , 110 , 303 , - 2 , 127 , 246 , 321 , 113 , - 2 , 126 , 309 , 0 ,
# 1471 ""
108 , 79 , 122 , 123 , 124 , 125 , 316 , 0 , 0 , 80 , 81 , 82 , 83 , 84 ,
# 1471 ""
85 , 86 , 87 , 88 , 89 , 90 , 91 , 92 , 93 , 94 , 0 , 0 , 97 , 98 ,
# 1471 ""
99 , 100 , 101 , 102 , 103 , 104 , 105 , 106 , 144 , 295 , 296 , 315 , 317 , 319 ,
# 1471 ""
0 , - 2 , 54 , 64 , 66 , 67 , 50 , 44 , 45 , 0 , 15 , 246 , 0 ,
# 1471 ""
28 , 246 , 24 , 0 , 285 , 245 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 ,
# 1471 ""
0 , 0 , 268 , 269 , 246 , 271 , 272 , 273 , 274 , 275 , 276 , 286 , 0 , 0 ,
# 1471 ""
0 , 0 , 294 , 0 , 20 , 0 , 0 , 31 , 32 , 111 , 0 , 310 , 199 , 307 ,
# 1471 ""
200 , 308 , 202 , 246 , 131 , 30 , 32 , 0 , 0 , 0 , 117 , 0 , 121 , 79 ,
# 1471 ""
109 , 128 , 95 , 96 , 297 , 298 , 299 , 144 , 51 , 68 , 70 , 74 , 73 , 75 ,
# 1471 ""
0 , 0 , 0 , 0 , 0 , 46 , 48 , 50 , 0 , 0 , 25 , 27 , 22 , 23 ,
# 1471 ""
246 , 246 , 246 , 246 , 246 , 246 , 246 , 246 , 246 , 246 , 246 , 246 , 246 , 246 ,
# 1471 ""
246 , 246 , 241 , 246 , 285 , 0 , 0 , 251 , 246 , 0 , 0 , 0 , 246 , 247 ,
# 1471 ""
248 , - 2 , 0 , 136 , 252 , 253 , 254 , 255 , 256 , 257 , 258 , 259 , 260 ,
# 1471 ""
261 , 0 , 139 , 287 , 0 , 0 , 288 , 290 , 246 , 246 , 13 , - 2 , 14 ,
# 1471 ""
16 , 246 , 0 , 112 , 114 , 0 , 309 , 311 , 246 , 0 , 38 , 301 , 129 , 131 ,
# 1471 ""
131 , 320 , 286 , 116 , 118 , 0 , 145 , 52 , 71 , 72 , 76 , 123 , 122 , 65 ,
# 1471 ""
55 , 57 , 59 , 0 , 0 , 42 , 50 , 246 , 0 , 10 , 12 , 225 , 226 , 227 ,
# 1471 ""
228 , 229 , 230 , 231 , 232 , 233 , 234 , 235 , 236 , 237 , 238 , 239 , 0 , 0 ,
# 1471 ""
243 , 246 , 249 , 250 , - 2 , 0 , 263 , 265 , 264 , 266 , 267 , 0 , 0 ,
# 1471 ""
300 , 136 , 270 , 0 , 139 , 139 , 289 , 291 , 292 , 0 , 0 , 146 , 153 , 0 ,
# 1471 ""
0 , 0 , 246 , 304 , 306 , 312 , 201 , 203 , 133 , 134 , 246 , 130 , 132 , 0 ,
# 1471 ""
0 , 0 , 77 , 78 , 0 , 60 , 0 , 61 , 0 , 47 , 49 , 43 , 246 , 0 ,
# 1471 ""
0 , 0 , 262 , 283 , 0 , 138 , 137 , 141 , 293 , 140 , 0 , 277 , 278 , 149 ,
# 1471 ""
154 , 17 , 18 , 0 , 305 , 302 , 135 , 115 , 119 , 58 , 62 , 63 , 240 , 242 ,
# 1471 ""
0 , 0 , 279 , 280 , 0 , 147 , 152 , 0 , 19 , 244 , 281 , 282 , 142 , 143 ,
# 1471 ""
148 , 0 , 181 , 246 , 30 , 184 , 185 , 186 , 0 , 0 , 0 , 0 , 286 , 195 ,
# 1471 ""
0 , 155 , 156 , 157 , 0 , 159 , 0 , 0 , 285 , 224 , 179 , 180 , 162 , 163 ,
# 1471 ""
164 , 165 , 166 , 167 , 168 , 169 , 170 , 171 , 172 , 173 , 174 , 175 , 176 , 177 ,
# 1471 ""
178 , 0 , 0 , 149 , 246 , 149 , 190 , 149 , 193 , 246 , 197 , 0 , 0 , 0 ,
# 1471 ""
0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 158 ,
# 1471 ""
149 , 0 , 220 , 246 , 0 , 182 , 183 , 187 , 0 , 189 , 149 , 192 , 149 , 0 ,
# 1471 ""
149 , 204 , 205 , 206 , 207 , 208 , 209 , 210 , 211 , 212 , 213 , 214 , 215 , 216 ,
# 1471 ""
217 , 218 , 0 , 0 , 0 , 0 , 222 , 246 , 149 , 150 , 246 , 194 , 149 , 198 ,
# 1471 ""
0 , 0 , 161 , 0 , 0 , 188 , 0 , 196 , 219 , 160 , 221 , 0 , 246 , 223 ,
# 1471 ""
0 , 149 , 191 } ;

# 1526 ""
union _C16 yyv [600];
int yychar = -1;
int yynerrs = 0 ;
short yyerrflag = 0 ;
extern int yyparse ()
# 1531 ""
{ short _au1_yys [600];
int _au1_yyj ;

# 1532 ""
int _au1_yym ;
register union _C16 *_au1_yypvt ;
register int _au1_yystate ;

# 1534 ""
register int _au1_yyn ;
register short *_au1_yyps ;
register union _C16 *_au1_yypv ;
register short *_au1_yyxi ;

# 2354 ""
Pexpr _au3_e ;

# 2355 ""
struct slist *_au0__Xthis__ctor_slist ;

# 2355 ""
struct block *_au0__Xthis__ctor_block ;

# 2355 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 2355 ""
struct lstmt *_au0__Xthis__ctor_lstmt ;

# 2355 ""
struct ifstmt *_au0__Xthis__ctor_ifstmt ;

# 2355 ""
struct forstmt *_au0__Xthis__ctor_forstmt ;

# 2355 ""
struct elist *_au0__Xthis__ctor_elist ;

# 2355 ""
Pexpr _au1__Xe__ctor_elist ;

# 2355 ""
Pexpr _au1__Xe_add_elist ;

# 2355 ""
struct qexpr *_au0__Xthis__ctor_qexpr ;

# 2355 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2355 ""
struct ref *_au0__Xthis__ctor_ref ;

# 2355 ""
Pexpr _au1__Xb__ctor_ref ;

# 2355 ""
Ptype _au1__Xtt__ctor_texpr ;

# 2355 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 2355 ""
struct vec *_au0__Xthis__ctor_vec ;

# 1538 ""
_au1_yystate = 0 ;
yychar = -1;
yynerrs = 0 ;
yyerrflag = 0 ;
_au1_yyps = (& (_au1_yys [-1]));
_au1_yypv = (& (yyv [-1]));
yystack :
# 1545 ""
if ((++ _au1_yyps )>= (& (_au1_yys [600 ]))){ 
# 1546 ""
yyerror ( "yacc stack overflow") ;
return 1 ;
}
(*_au1_yyps )= _au1_yystate ;
++ _au1_yypv ;
(*_au1_yypv )= yyval ;
yynewstate :
# 1553 ""
_au1_yyn = (yypact [_au1_yystate ]);
if (_au1_yyn <= -1000)goto yydefault ;
if (yychar < 0 ){ 
# 1556 ""
yychar = lalex ( ) ;
if (yychar < 0 )
# 1558 ""
yychar = 0 ;
}
if (((_au1_yyn += yychar )< 0 )|| (_au1_yyn >= 2323 ))
# 1561 ""
goto yydefault ;
if ((yychk [_au1_yyn = (yyact [_au1_yyn ])])== yychar ){ 
# 1563 ""
yychar = -1;
yyval = yylval ;
_au1_yystate = _au1_yyn ;
if (yyerrflag > 0 )-- yyerrflag ;
goto yystack ;
}
yydefault :
# 1570 ""
if ((_au1_yyn = (yydef [_au1_yystate ]))== -2){ 
# 1571 ""
if (yychar < 0 ){ 
# 1572 ""
yychar = lalex ( ) ;
if (yychar < 0 )
# 1574 ""
yychar = 0 ;
}
for(_au1_yyxi = yyexca ;((*_au1_yyxi )!= -1)|| ((_au1_yyxi [1 ])!= _au1_yystate );_au1_yyxi += 2 ) 
# 1577 ""
;
while ((*(_au1_yyxi += 2 ))>= 0 ){ 
# 1579 ""
if ((*_au1_yyxi )== yychar )break ;
}
if ((_au1_yyn = (_au1_yyxi [1 ]))< 0 )return (int )0 ;
}
if (_au1_yyn == 0 ){ 
# 1584 ""
switch (yyerrflag ){ 
# 1585 ""
case 0 : 
# 1586 ""
yyerror ( "syntax error") ;
yyerrlab :
# 1588 ""
++ yynerrs ;
case 1 : 
# 1590 ""
case 2 : 
# 1591 ""
yyerrflag = 3 ;
while (_au1_yyps >= _au1_yys ){ 
# 1593 ""
_au1_yyn = ((yypact [*_au1_yyps ])+ 256 );
if (((_au1_yyn >= 0 )&& (_au1_yyn < 2323 ))&& ((yychk [yyact [_au1_yyn ]])== 256 )){ 
# 1595 ""
_au1_yystate = (yyact [_au1_yyn ]);
goto yystack ;
}
_au1_yyn = (yypact [*_au1_yyps ]);
-- _au1_yyps ;
-- _au1_yypv ;
}
yyabort :
# 1603 ""
return 1 ;
case 3 : 
# 1605 ""
if (yychar == 0 )goto yyabort ;
yychar = -1;
goto yynewstate ;
}
}
_au1_yyps -= (yyr2 [_au1_yyn ]);
_au1_yypvt = _au1_yypv ;
_au1_yypv -= (yyr2 [_au1_yyn ]);
yyval = (_au1_yypv [1 ]);
_au1_yym = _au1_yyn ;
_au1_yyn = (yyr1 [_au1_yyn ]);
_au1_yyj = (((yypgo [_au1_yyn ])+ (*_au1_yyps ))+ 1 );
if ((_au1_yyj >= 2323 )|| ((yychk [_au1_yystate = (yyact [_au1_yyj ])])!= (- _au1_yyn )))_au1_yystate = (yyact [yypgo [_au1_yyn ]]);
switch (_au1_yym ){ 
# 1619 ""
case 1 : 
# 1620 ""
{ return 2 ;
}

# 1620 ""
break ;
case 2 : 
# 1622 ""
{ return 1 ;
}

# 1622 ""
break ;
case 3 : 
# 1624 ""
{ return (int )0 ;
}

# 1624 ""
break ;
case 4 : 
# 1626 ""
{ 
# 1627 ""
set_linkage ( (_au1_yypvt [-1]). __C16_s ) ;
bl_level -- ;
return 1 ;
}

# 1630 ""
break ;
case 5 : 
# 1632 ""
{ 
# 1633 ""
set_linkage ( (char *)0 ) ;
bl_level ++ ;
return 1 ;
}

# 1636 ""
break ;
case 6 : 
# 1638 ""
{ 
# 1639 ""
if ((((_au1_yypvt [- 0 ]). __C16_pn != 0 )&& ((_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp -> _node_base == 108 ))&&
# 1639 ""
((((struct fct *)(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ))-> _fct_nargs != 0 ))
# 1642 ""
goto mod ;
else { 
# 1644 ""
modified_tn = 0 ;
if ((_au1_yypvt [- 0 ]). __C16_pn == 0 )yyval . __C16_i = 1 ;
}
}

# 1647 ""
break ;
case 7 : 
# 1649 ""
{ goto mod ;
}

# 1649 ""
break ;
case 8 : 
# 1651 ""
{ goto mod ;
}

# 1651 ""
break ;
case 9 : 
# 1653 ""
{ mod :if (modified_tn ){ 
# 1654 ""
restore ( ) ;
modified_tn = 0 ;
}
local_blk = 0 ;
if (local_tn ){ 
# 1659 ""
extern char local_restore ();
local_restore ( ) ;
local_tn = 0 ;
}
}

# 1663 ""
break ;
case 10 : 
# 1665 ""
{ Pname _au3_n ;

# 1665 ""
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'A' ) ) ;
_au3_n -> _expr__O4.__C4_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )1 , (struct name *)0 ) ;
(((struct basetype *)_au3_n -> _expr__O4.__C4_tp ))-> _basetype_b_name = (((struct name *)(_au1_yypvt [-2]). __C16_s ));
yyval . __C16_p = (struct node *)_au3_n ;
}

# 1669 ""
break ;
case 11 : 
# 1671 ""
{ 
# 1672 ""
Ptype _au3_t ;
if (err_name == 0 )err_name = (_au1_yypvt [-1]). __C16_pn ;
if (err_name == 0 ){ 
# 1675 ""
error ( (char *)"syntax error:TX") ;
yyval . __C16_p = (struct node *)_name_normalize ( err_name , ((struct basetype *)defa_type ), (struct block *)0 , (unsigned char )0 ) ;
}
else if ((_au3_t = err_name -> _expr__O4.__C4_tp )== 0 ){ 
# 1679 ""
{ 
# 2721 ""
struct ea _au0__V17 ;

# 1679 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"TX for%n", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)err_name )), ((((struct ea *)(&
# 1679 ""
_au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
yyval . __C16_p = (struct node *)_name_normalize ( err_name , ((struct basetype *)defa_type ), (struct block *)0 , (unsigned char )0 ) ;
} }
else if (_au3_t -> _node_base == 108 ){ 
# 1683 ""
if ((((struct fct *)_au3_t ))-> _fct_returns == 0 )
# 1684 ""
yyval . __C16_p = (struct node *)_name_normalize (
# 1684 ""
err_name , ((struct basetype *)defa_type ), ((struct block *)0 ), (unsigned char )0 ) ;
else 
# 1686 ""
yyval . __C16_p = (struct node *)_name_normalize ( err_name , ((struct basetype *)0 ), (struct block *)0 , (unsigned char )0 ) ;
# 1686 ""
}
else 
# 1688 ""
{ 
# 1689 ""
{ 
# 2721 ""
struct ea _au0__V18 ;

# 2721 ""
struct ea _au0__V19 ;

# 1689 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"syntax error:TX for%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_i = ((long )_au3_t -> _node_base )), ((((struct
# 1689 ""
ea *)(& _au0__V18 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)err_name )), ((((struct
# 1689 ""
ea *)(& _au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
yyval . __C16_p = (struct node *)_name_normalize ( err_name , ((struct basetype *)defa_type ), (struct block *)0 , (unsigned char )0 ) ;
} }
err_name = 0 ;
}

# 1693 ""
break ;
case 12 : 
# 1695 ""
{ Pname _au3_n ;

# 1695 ""
_au3_n = _name_normalize ( (_au1_yypvt [-3]). __C16_pn , ((struct basetype *)(_au1_yypvt [-4]). __C16_p ), ((struct block *)(_au1_yypvt [- 0 ]). __C16_p ), (unsigned char )0 )
# 1695 ""
;
_fct_argdcl ( ((struct fct *)_au3_n -> _expr__O4.__C4_tp ), name_unlist ( (_au1_yypvt [-2]). __C16_nl ) , _au3_n ) ;
(((struct fct *)_au3_n -> _expr__O4.__C4_tp ))-> _fct_f_init = (_au1_yypvt [-1]). __C16_pn ;
yyval . __C16_p = (struct node *)_au3_n ;
must_be_id = 0 ;
in_mem_fct = 0 ;
}

# 1701 ""
break ;
case 13 : 
# 1703 ""
{ Pname _au3_n ;

# 1703 ""
_au3_n = _name_normalize ( (_au1_yypvt [-3]). __C16_pn , ((struct basetype *)defa_type ), ((struct block *)(_au1_yypvt [- 0 ]). __C16_p ), (unsigned char )0 ) ;
# 1703 ""

# 1704 ""
_fct_argdcl ( ((struct fct *)_au3_n -> _expr__O4.__C4_tp ), name_unlist ( (_au1_yypvt [-2]). __C16_nl ) , _au3_n ) ;
(((struct fct *)_au3_n -> _expr__O4.__C4_tp ))-> _fct_f_init = (_au1_yypvt [-1]). __C16_pn ;
yyval . __C16_p = (struct node *)_au3_n ;
must_be_id = 0 ;
in_mem_fct = 0 ;
}

# 1709 ""
break ;
case 14 : 
# 1711 ""
{ 
# 1712 ""
yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
in_arg_list = 0 ;
}

# 1714 ""
break ;
case 15 : 
# 1716 ""
{ yyval . __C16_p = 0 ;
}

# 1716 ""
break ;
case 16 : 
# 1718 ""
{ yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
}

# 1718 ""
break ;
case 17 : 
# 1720 ""
{ yyval . __C16_pn = (_au1_yypvt [- 0 ]). __C16_pn ;

# 1720 ""
yyval . __C16_pn -> _name_n_list = (_au1_yypvt [-2]). __C16_pn ;
}

# 1720 ""
break ;
case 18 : 
# 1722 ""
{ 
# 1723 ""
yyval . __C16_pn = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
yyval . __C16_pn -> _expr__O6.__C6_n_initializer = (_au1_yypvt [-1]). __C16_pe ;
}

# 1725 ""
break ;
case 19 : 
# 1727 ""
{ 
# 1728 ""
Pname _au3_n ;

# 1728 ""
_au3_n = (((_au1_yypvt [-3]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [-3]). __C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [-3]). __C16_pn );
# 1728 ""

# 1729 ""
_au3_n -> _node_base = (_au1_yypvt [-3]). __C16_pn -> _node_base ;
_au3_n -> _expr__O6.__C6_n_initializer = (_au1_yypvt [-1]). __C16_pe ;
yyval . __C16_pn = _au3_n ;
}

# 1732 ""
break ;
case 20 : 
# 1734 ""
{ if ((_au1_yypvt [- 0 ]). __C16_pn == 0 )
# 1735 ""
error ( (char *)"badAD") ;
else if ((_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp -> _node_base == 108 )
# 1737 ""
{ 
# 2721 ""
struct ea _au0__V20 ;

# 1737 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"FD inAL (%n)", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)(_au1_yypvt [- 0 ]). __C16_pn )),
# 1737 ""
((((struct ea *)(& _au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if ((_au1_yypvt [-1]). __C16_p )
# 1739 ""
_nlist_add_list ( (_au1_yypvt [-1]). __C16_nl , (_au1_yypvt [- 0 ]). __C16_pn ) ;
else 
# 1741 ""
yyval . __C16_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]). __C16_pn ) ;
}

# 1742 ""
break ;
case 21 : 
# 1744 ""
{ 
# 1745 ""
yyval . __C16_p = 0 ;
if (in_class_decl )in_mem_fct = 1 ;
}

# 1747 ""
break ;
case 23 : 
# 1749 ""
{ yyval . __C16_p = (struct node *)(_au1_yypvt [-2]). __C16_pn ;
yyval . __C16_pn -> _expr__O4.__C4_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )114 , (_au1_yypvt [- 0 ]). __C16_pn ) ;
# 1750 ""
}
break ;
case 24 : 
# 1753 ""
{ yyval . __C16_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
yyval . __C16_pn -> _expr__O4.__C4_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )114 , (_au1_yypvt [- 0 ]). __C16_pn ) ;
# 1754 ""
}
break ;
case 25 : 
# 1757 ""
{ Pexpr _au3_e ;

# 1757 ""
_au3_e = (_au1_yypvt [- 0 ]). __C16_pe ;
if (_au3_e == dummy )error ( (char *)"emptyIr") ;
(_au1_yypvt [-2]). __C16_pn -> _expr__O6.__C6_n_initializer = _au3_e ;
init_seen = 0 ;
}

# 1761 ""
break ;
case 26 : 
# 1763 ""
{ 
# 1764 ""
if ((_au1_yypvt [- 0 ]). __C16_p )yyval . __C16_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]).
# 1764 ""
__C16_pn ) ;
if ((((yychar == -1)? ( (yychar = lalex ( ) ), yychar ) : yychar )== 71 )&& (la_look ( )
# 1765 ""
== 123 ))
# 1767 ""
must_be_id = 1 ;
}

# 1768 ""
break ;
case 27 : 
# 1770 ""
{ if ((_au1_yypvt [-2]). __C16_p )
# 1771 ""
if ((_au1_yypvt [- 0 ]). __C16_p )
# 1772 ""
( ((_au1_yypvt [-2]). __C16_nl -> _nlist_tail -> _name_n_list = (_au1_yypvt [-
# 1772 ""
0 ]). __C16_pn ), ((_au1_yypvt [-2]). __C16_nl -> _nlist_tail = (_au1_yypvt [- 0 ]). __C16_pn )) ;
else 
# 1774 ""
error ( (char *)"DL syntax") ;
else { 
# 1776 ""
if ((_au1_yypvt [- 0 ]). __C16_p )yyval . __C16_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]). __C16_pn )
# 1776 ""
;
error ( (char *)"DL syntax") ;
}
}

# 1779 ""
break ;
case 28 : 
# 1781 ""
{ 
# 1782 ""
extern int co_hack ;
co_hack = 1 ;
{ Pname _au3_n ;

# 1784 ""
_au3_n = _name_normalize ( name_unlist ( (_au1_yypvt [-1]). __C16_nl ) , ((struct basetype *)(_au1_yypvt [-2]). __C16_p ), (struct block *)0 , (unsigned char )0 )
# 1784 ""
;
if (in_typedef && in_tag ){ 
# 1786 ""
if (_type_check ( _au3_n -> _expr__O4.__C4_tp , in_tag -> _expr__O4.__C4_tp , (unsigned char )0 ) )
# 1787 ""
{ 
# 2721 ""
struct
# 2721 ""
ea _au0__V21 ;

# 2721 ""
struct ea _au0__V22 ;

# 2721 ""
struct ea _au0__V23 ;

# 1787 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nredefined: previous: %t now: %t", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char *)in_tag )), ((((struct ea *)(&
# 1787 ""
_au0__V21 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)in_tag -> _expr__O4.__C4_tp )), ((((struct
# 1787 ""
ea *)(& _au0__V22 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au3_n -> _expr__O4.__C4_tp )),
# 1787 ""
((((struct ea *)(& _au0__V23 ))))) ) , (struct ea *)ea0 ) ;
} }
in_typedef = 0 ;
in_tag = 0 ;
co_hack = 0 ;
DECL_TYPE = 0 ;
yyval . __C16_p = (struct node *)_au3_n ;
}
}

# 1794 ""
break ;
case 29 : 
# 1796 ""
{ 
# 1797 ""
yyval . __C16_p = (struct node *)_basetype_aggr ( (_au1_yypvt [-1]). __C16_pb ) ;
DECL_TYPE = 0 ;
}

# 1799 ""
break ;
case 30 : 
# 1801 ""
{ 
# 1802 ""
yyval . __C16_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , (_au1_yypvt [- 0 ]). __C16_t , (struct name *)0 )
# 1802 ""
;
if ((_au1_yypvt [- 0 ]). __C16_t == 35 )in_typedef = yyval . __C16_pt ;
if (DECL_TYPE == -1)DECL_TYPE = 0 ;
}

# 1805 ""
break ;
case 31 : 
# 1807 ""
{ yyval . __C16_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )14 , (struct name *)0 )
# 1807 ""
;
yyval . __C16_pb -> _basetype__O3.__C3_b_linkage = (_au1_yypvt [- 0 ]). __C16_s ;
if (DECL_TYPE == -1)DECL_TYPE = 0 ;
}

# 1810 ""
break ;
case 32 : 
# 1812 ""
{ 
# 1813 ""
yyval . __C16_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )97 , (_au1_yypvt [- 0 ]).
# 1813 ""
__C16_pn ) ;
if (DECL_TYPE == -1)DECL_TYPE = 0 ;
}

# 1815 ""
break ;
case 35 : 
# 1817 ""
{ 
# 1818 ""
if (DECL_TYPE == 123 )
# 1819 ""
yyval . __C16_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )97 ,
# 1819 ""
(_au1_yypvt [- 0 ]). __C16_pn ) ;
else 
# 1821 ""
yyval . __C16_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , (_au1_yypvt [- 0 ]). __C16_t , (struct name *)0 ) ;
DECL_TYPE = -1;
}

# 1823 ""
break ;
case 37 : 
# 1825 ""
{ 
# 1826 ""
if (DECL_TYPE != -1)
# 1827 ""
yyval . __C16_p = (struct node *)_basetype_type_adj ( (_au1_yypvt [-1]). __C16_pb , (_au1_yypvt [- 0 ]). __C16_t )
# 1827 ""
;
DECL_TYPE = 0 ;
}

# 1829 ""
break ;
case 38 : 
# 1831 ""
{ 
# 1832 ""
if (DECL_TYPE != -1)
# 1833 ""
yyval . __C16_p = (struct node *)_basetype_name_adj ( (_au1_yypvt [-1]). __C16_pb , (_au1_yypvt [- 0 ]). __C16_pn )
# 1833 ""
;
DECL_TYPE = 0 ;
}

# 1835 ""
break ;
case 39 : 
# 1837 ""
{ yyval . __C16_p = (struct node *)_basetype_base_adj ( (_au1_yypvt [-1]). __C16_pb , (_au1_yypvt [- 0 ]). __C16_pb ) ;
}

# 1837 ""
break ;
case 40 : 
# 1839 ""
{ yyval . __C16_p = (struct node *)_basetype_base_adj ( (_au1_yypvt [-1]). __C16_pb , (_au1_yypvt [- 0 ]). __C16_pb ) ;
}

# 1839 ""
break ;
case 41 : 
# 1841 ""
{ 
# 1842 ""
if (DECL_TYPE == 97 )
# 1843 ""
yyval . __C16_p = (struct node *)_basetype_type_adj ( (_au1_yypvt [-1]). __C16_pb , (_au1_yypvt [- 0 ]). __C16_t )
# 1843 ""
;
else 
# 1845 ""
yyval . __C16_p = (struct node *)_basetype_name_adj ( (_au1_yypvt [-1]). __C16_pb , (_au1_yypvt [- 0 ]). __C16_pn ) ;
DECL_TYPE = -1;
}

# 1847 ""
break ;
case 42 : 
# 1849 ""
{ yyval . __C16_p = (struct node *)end_enum ( (struct name *)0 , (_au1_yypvt [-1]). __C16_pn ) ;
}

# 1849 ""
break ;
case 43 : 
# 1851 ""
{ yyval . __C16_p = (struct node *)end_enum ( (_au1_yypvt [-3]). __C16_pn , (_au1_yypvt [-1]). __C16_pn ) ;
}

# 1851 ""
break ;
case 44 : 
# 1853 ""
{ yyval . __C16_pb = (((struct basetype *)(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ));
}

# 1853 ""
break ;
case 45 : 
# 1855 ""
{ yyval . __C16_pb = (((struct basetype *)(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ));
}

# 1855 ""
break ;
case 46 : 
# 1857 ""
{ if ((_au1_yypvt [- 0 ]). __C16_p )yyval . __C16_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]).
# 1857 ""
__C16_pn ) ;
}

# 1857 ""
break ;
case 47 : 
# 1859 ""
{ if ((_au1_yypvt [- 0 ]). __C16_p )
# 1860 ""
if ((_au1_yypvt [-2]). __C16_p )
# 1861 ""
( ((_au1_yypvt [-2]). __C16_nl -> _nlist_tail -> _name_n_list = (_au1_yypvt [-
# 1861 ""
0 ]). __C16_pn ), ((_au1_yypvt [-2]). __C16_nl -> _nlist_tail = (_au1_yypvt [- 0 ]). __C16_pn )) ;
else 
# 1863 ""
yyval . __C16_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]). __C16_pn ) ;
}

# 1864 ""
break ;
case 48 : 
# 1866 ""
{ yyval . __C16_p = (struct node *)(_au1_yypvt [- 0 ]). __C16_pn ;

# 1866 ""
yyval . __C16_pn -> _expr__O4.__C4_tp = (struct type *)moe_type ;
}

# 1866 ""
break ;
case 49 : 
# 1868 ""
{ yyval . __C16_p = (struct node *)(_au1_yypvt [-2]). __C16_pn ;
yyval . __C16_pn -> _expr__O4.__C4_tp = (struct type *)moe_type ;
yyval . __C16_pn -> _expr__O6.__C6_n_initializer = (_au1_yypvt [- 0 ]). __C16_pe ;
}

# 1871 ""
break ;
case 50 : 
# 1873 ""
{ yyval . __C16_p = 0 ;
}

# 1873 ""
break ;
case 51 : 
# 1875 ""
{ 
# 1876 ""
ccl -> _classdef_mem_list = name_unlist ( (_au1_yypvt [-1]). __C16_nl ) ;
end_cl ( ) ;
-- in_class_decl ;
declTag = 1 ;
}

# 1880 ""
break ;
case 52 : 
# 1882 ""
{ 
# 1883 ""
ccl -> _classdef_mem_list = name_unlist ( (_au1_yypvt [-2]). __C16_nl ) ;
end_cl ( ) ;
-- in_class_decl ;
error ( (char *)"`;' or declaratorX afterCD") ;
back = (_au1_yypvt [- 0 ]). __C16_t ;
declTag = 1 ;
}

# 1889 ""
break ;
case 53 : 
# 1891 ""
{ 
# 1892 ""
yyval . __C16_pb = (((struct basetype *)(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ));
check_tag ( ) ;
}

# 1894 ""
break ;
case 54 : 
# 1896 ""
{ 
# 1897 ""
yyval . __C16_pb = (((struct basetype *)(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ));
check_tag ( ) ;
}

# 1899 ""
break ;
case 55 : 
# 1901 ""
{ yyval . __C16_pbc = (_au1_yypvt [- 0 ]). __C16_pbc ;
}

# 1901 ""
break ;
case 56 : 
# 1903 ""
{ yyval . __C16_pbc = 0 ;
}

# 1903 ""
break ;
case 58 : 
# 1905 ""
{ if ((_au1_yypvt [- 0 ]). __C16_pbc ){ yyval . __C16_pbc = (_au1_yypvt [- 0 ]). __C16_pbc ;

# 1905 ""
yyval . __C16_pbc -> _basecl_next = (_au1_yypvt [-2]). __C16_pbc ;
}
}

# 1905 ""
break ;
case 59 : 
# 1907 ""
{ yyval . __C16_pbc = dobase ( (unsigned char )0 , (_au1_yypvt [- 0 ]). __C16_pn , (unsigned char
# 1907 ""
)0 ) ;
}

# 1907 ""
break ;
case 60 : 
# 1909 ""
{ yyval . __C16_pbc = dobase ( (_au1_yypvt [-1]). __C16_t , (_au1_yypvt [- 0 ]). __C16_pn , (unsigned char )0 )
# 1909 ""
;
}

# 1909 ""
break ;
case 61 : 
# 1911 ""
{ yyval . __C16_pbc = dobase ( (unsigned char )0 , (_au1_yypvt [- 0 ]). __C16_pn , (_au1_yypvt [-1]). __C16_t )
# 1911 ""
;
}

# 1911 ""
break ;
case 62 : 
# 1913 ""
{ yyval . __C16_pbc = dobase ( (_au1_yypvt [-2]). __C16_t , (_au1_yypvt [- 0 ]). __C16_pn , (_au1_yypvt [-1]). __C16_t ) ;
# 1913 ""
}

# 1913 ""
break ;
case 63 : 
# 1915 ""
{ yyval . __C16_pbc = dobase ( (_au1_yypvt [-1]). __C16_t , (_au1_yypvt [- 0 ]). __C16_pn , (_au1_yypvt [-2]). __C16_t ) ;
# 1915 ""
}

# 1915 ""
break ;
case 64 : 
# 1917 ""
{ 
# 1918 ""
yyval . __C16_p = (struct node *)start_cl ( (_au1_yypvt [-1]). __C16_t , (struct name *)0 , (struct basecl *)0 ) ;
# 1918 ""

# 1919 ""
++ in_class_decl ;
}

# 1920 ""
break ;
case 65 : 
# 1922 ""
{ 
# 1923 ""
yyval . __C16_p = (struct node *)start_cl ( (_au1_yypvt [-3]). __C16_t , (_au1_yypvt [-2]). __C16_pn , (_au1_yypvt [-1]). __C16_pbc ) ;
# 1923 ""

# 1924 ""
++ in_class_decl ;
}

# 1925 ""
break ;
case 66 : 
# 1927 ""
{ yyval . __C16_p = (struct node *)(_au1_yypvt [- 0 ]). __C16_pn ;
}

# 1927 ""
break ;
case 68 : 
# 1929 ""
{ 
# 1930 ""
if ((_au1_yypvt [- 0 ]). __C16_p ){ 
# 1931 ""
if ((_au1_yypvt [-1]). __C16_p )
# 1932 ""
_nlist_add_list ( (_au1_yypvt [-1]). __C16_nl , (_au1_yypvt [- 0 ]).
# 1932 ""
__C16_pn ) ;
else 
# 1934 ""
yyval . __C16_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]). __C16_pn ) ;
}
}

# 1936 ""
break ;
case 69 : 
# 1938 ""
{ yyval . __C16_p = 0 ;
}

# 1938 ""
break ;
case 76 : 
# 1940 ""
{ yyval . __C16_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
yyval . __C16_pn -> _node_base = (_au1_yypvt [-1]). __C16_t ;
}

# 1942 ""
break ;
case 77 : 
# 1944 ""
{ Pname _au3_n ;

# 1944 ""
_au3_n = (((_au1_yypvt [-1]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [-1]). __C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [-1]). __C16_pn );
# 1944 ""

# 1945 ""
_au3_n -> _name__O8.__C8_n_qualifier = (_au1_yypvt [-2]). __C16_pn ;
_au3_n -> _node_base = 175 ;
yyval . __C16_p = (struct node *)_au3_n ;
}

# 1948 ""
break ;
case 78 : 
# 1950 ""
{ Pname _au3_n ;

# 1950 ""
_au3_n = (((_au1_yypvt [-1]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [-1]). __C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [-1]). __C16_pn );
# 1950 ""

# 1951 ""
if (_au3_n -> _name_n_oper == 97 ){ 
# 1952 ""
errorFI_PC__ ( (int )'s' , (char *)"visibilityD for conversion operator") ;
_au3_n -> _expr__O4.__C4_tp = (((struct type *)_au3_n -> _expr__O6.__C6_n_initializer ));
_au3_n -> _expr__O6.__C6_n_initializer = 0 ;
_au3_n -> _name_n_oper = 0 ;
sig_name ( _au3_n ) ;
}
_au3_n -> _name__O8.__C8_n_qualifier = (_au1_yypvt [-2]). __C16_pn ;
_au3_n -> _node_base = 175 ;
yyval . __C16_p = (struct node *)_au3_n ;
}

# 1961 ""
break ;
case 79 : 
# 1963 ""
{ yyval . __C16_p = (struct node *)(_au1_yypvt [- 0 ]). __C16_pn ;
}

# 1963 ""
break ;
case 80 : 
# 1965 ""
{ yyval . __C16_p = (struct node *)(((_au1_yypvt [- 0 ]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
# 1965 ""
(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [- 0 ]). __C16_pn );
yyval . __C16_pn -> _name_n_oper = 162 ;
}

# 1967 ""
break ;
case 81 : 
# 1969 ""
{ yyval . __C16_p = (struct node *)_name__ctor ( (struct name *)0 , oper_name ( (_au1_yypvt [- 0 ]). __C16_t ) )
# 1969 ""
;
yyval . __C16_pn -> _name_n_oper = (_au1_yypvt [- 0 ]). __C16_t ;
}

# 1971 ""
break ;
case 82 : 
# 1973 ""
{ Pname _au3_n ;

# 1973 ""
_au3_n = (_au1_yypvt [- 0 ]). __C16_pn ;
_au3_n -> _expr__O5.__C5_string = "_type";
_au3_n -> _name_n_oper = 97 ;
_au3_n -> _expr__O6.__C6_n_initializer = (((struct expr *)_au3_n -> _expr__O4.__C4_tp ));
_au3_n -> _expr__O4.__C4_tp = 0 ;
yyval . __C16_p = (struct node *)_au3_n ;
}

# 1979 ""
break ;
case 95 : 
# 1981 ""
{ yyval . __C16_t = 109 ;
}

# 1981 ""
break ;
case 96 : 
# 1983 ""
{ yyval . __C16_t = 111 ;
}

# 1983 ""
break ;
case 102 : 
# 1985 ""
{ yyval . __C16_t = 23 ;
}

# 1985 ""
break ;
case 103 : 
# 1987 ""
{ yyval . __C16_t = 9 ;
}

# 1987 ""
break ;
case 104 : 
# 1989 ""
{ yyval . __C16_t = 44 ;
}

# 1989 ""
break ;
case 105 : 
# 1991 ""
{ yyval . __C16_t = 71 ;
}

# 1991 ""
break ;
case 106 : 
# 1993 ""
{ yyval . __C16_t = 180 ;
if ((_au1_yypvt [- 0 ]). __C16_t == 45 )error ( (char *)".* cannot be overloaded") ;
}

# 1995 ""
break ;
case 107 : 
# 1997 ""
{ yyval . __C16_pn = (_au1_yypvt [- 0 ]). __C16_pn ;
}

# 1997 ""
break ;
case 108 : 
# 1999 ""
{ error ( (char *)"CNs do not nest") ;
}

# 1999 ""
break ;
case 109 : 
# 2001 ""
{ error ( (char *)"CNs do not nest") ;
}

# 2001 ""
break ;
case 110 : 
# 2003 ""
{ (((struct fct *)(_au1_yypvt [- 0 ]). __C16_p ))-> _fct_returns = (_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp = (_au1_yypvt [- 0 ]). __C16_pt ;
}

# 2005 ""
break ;
case 111 : 
# 2007 ""
{ (_au1_yypvt [-2]). __C16_pn -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (_au1_yypvt [-2]). __C16_pn -> _expr__O4.__C4_tp , (struct
# 2007 ""
name *)0 , (unsigned char )1 ) ;
}

# 2008 ""
break ;
case 112 : 
# 2010 ""
{ (_au1_yypvt [-3]). __C16_pn -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (_au1_yypvt [-3]). __C16_pn -> _expr__O4.__C4_tp , (struct
# 2010 ""
name *)0 , (unsigned char )1 ) ;
(((struct fct *)(_au1_yypvt [-3]). __C16_pn -> _expr__O4.__C4_tp ))-> _fct_f_const = 1 ;
}

# 2012 ""
break ;
case 113 : 
# 2014 ""
{ Pname _au3_n ;

# 2014 ""
_au3_n = (_au1_yypvt [-1]). __C16_pn ;
yyval . __C16_p = (struct node *)((_au3_n -> _node_base == 123 )? _name__ctor ( (struct name *)0 , _au3_n -> _expr__O5.__C5_string ) : _au3_n );
if (ccl && strcmp ( (char *)_au3_n -> _expr__O5.__C5_string , (char *)ccl -> _classdef_string ) )_name_hide ( _au3_n ) ;
yyval . __C16_pn -> _name_n_oper = 123 ;
(((struct fct *)(_au1_yypvt [- 0 ]). __C16_p ))-> _fct_returns = yyval . __C16_pn -> _expr__O4.__C4_tp ;
yyval . __C16_pn -> _expr__O4.__C4_tp = (_au1_yypvt [- 0 ]). __C16_pt ;
}

# 2020 ""
break ;
case 114 : 
# 2022 ""
{ 
# 2023 ""
(_au1_yypvt [-3]). __C16_pn -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (_au1_yypvt [-3]). __C16_pn -> _expr__O4.__C4_tp , (_au1_yypvt [-1]).
# 2023 ""
__C16_pn , (unsigned char )1 ) ;
in_arg_list = 0 ;
}

# 2025 ""
break ;
case 115 : 
# 2027 ""
{ 
# 2028 ""
Pptr _au3_p ;

# 2029 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 2028 ""
_au3_p = (struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), (
# 2028 ""
(_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)0 )), ((_au0__Xthis__ctor_ptr ))) ) ) )
# 2028 ""
;
(((struct ptr *)_au3_p ))-> _pvtyp_typ = (_au1_yypvt [-2]). __C16_pn -> _expr__O4.__C4_tp ;
(((struct fct *)(_au1_yypvt [- 0 ]). __C16_p ))-> _fct_returns = (((struct type *)_au3_p ));
(_au1_yypvt [-2]). __C16_pn -> _expr__O4.__C4_tp = (_au1_yypvt [- 0 ]). __C16_pt ;
yyval . __C16_p = (struct node *)(_au1_yypvt [-2]). __C16_pn ;
if (DECL_TYPE == -1)DECL_TYPE = 0 ;
}

# 2034 ""
break ;
case 116 : 
# 2036 ""
{ yyval . __C16_p = (struct node *)(((_au1_yypvt [-3]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [-3]).
# 2036 ""
__C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [-3]). __C16_pn );
yyval . __C16_pn -> _name_n_oper = 123 ;
yyval . __C16_pn -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)0 , (_au1_yypvt [-1]). __C16_pn , (unsigned char )1 )
# 2038 ""
;
}

# 2039 ""
break ;
case 117 : 
# 2041 ""
{ yyval . __C16_p = (struct node *)(((_au1_yypvt [-2]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [-2]).
# 2041 ""
__C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [-2]). __C16_pn );
yyval . __C16_pn -> _name_n_oper = 123 ;
yyval . __C16_pn -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)0 , (struct name *)0 , (unsigned char )1 )
# 2043 ""
;
}

# 2044 ""
break ;
case 118 : 
# 2046 ""
{ yyval . __C16_p = (struct node *)(((_au1_yypvt [-3]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [-3]).
# 2046 ""
__C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [-3]). __C16_pn );
yyval . __C16_pn -> _name_n_oper = 123 ;
yyval . __C16_pn -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)0 , (struct name *)0 , (unsigned char )1 )
# 2048 ""
;
(((struct fct *)(_au1_yypvt [-3]). __C16_pn -> _expr__O4.__C4_tp ))-> _fct_f_const = 1 ;
}

# 2050 ""
break ;
case 119 : 
# 2052 ""
{ memptrdcl ( (_au1_yypvt [-3]). __C16_pn , (_au1_yypvt [-5]). __C16_pn , (_au1_yypvt [- 0 ]). __C16_pt , (_au1_yypvt [-2]). __C16_pn ) ;
# 2052 ""

# 2053 ""
yyval . __C16_p = (_au1_yypvt [-2]). __C16_p ;
}

# 2054 ""
break ;
case 121 : 
# 2056 ""
{ yyval . __C16_p = (struct node *)(((_au1_yypvt [- 0 ]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
# 2056 ""
(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [- 0 ]). __C16_pn );
yyval . __C16_pn -> _name__O8.__C8_n_qualifier = (_au1_yypvt [-2]). __C16_pn ;
errorFI_PC__ ( ansi_opt ? 0: 119, (char *)"anachronism `.' used for qualification; please use `::'") ;
}

# 2059 ""
break ;
case 122 : 
# 2061 ""
{ yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
if ((_au1_yypvt [-1]). __C16_pn != sta_name ){ 
# 2063 ""
set_scope ( (_au1_yypvt [-1]). __C16_pn ) ;
yyval . __C16_pn -> _name__O8.__C8_n_qualifier = (_au1_yypvt [-1]). __C16_pn ;
}
}

# 2066 ""
break ;
case 123 : 
# 2068 ""
{ 
# 2069 ""
if ((_au1_yypvt [-1]). __C16_pn == sta_name )
# 2070 ""
{ 
# 2721 ""
struct ea _au0__V24 ;

# 2070 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)":: applied to CN%n", (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)(_au1_yypvt [- 0 ]). __C16_pn )),
# 2070 ""
((((struct ea *)(& _au0__V24 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} yyval . __C16_p = (struct node *)(((_au1_yypvt [- 0 ]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [- 0 ]).
# 2071 ""
__C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [- 0 ]). __C16_pn );
set_scope ( (_au1_yypvt [-1]). __C16_pn ) ;
yyval . __C16_pn -> _name_n_oper = 123 ;
yyval . __C16_pn -> _name__O8.__C8_n_qualifier = (_au1_yypvt [-1]). __C16_pn ;
}

# 2075 ""
break ;
case 124 : 
# 2077 ""
{ (((struct ptr *)(_au1_yypvt [-1]). __C16_p ))-> _pvtyp_typ = (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp = (_au1_yypvt [-1]). __C16_pt ;
yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
}

# 2080 ""
break ;
case 125 : 
# 2082 ""
{ yyval . __C16_p = (struct node *)(((_au1_yypvt [- 0 ]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
# 2082 ""
(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [- 0 ]). __C16_pn );
yyval . __C16_pn -> _name_n_oper = 123 ;
if (in_typedef ){ 
# 2085 ""
defer_check = 1 ;
in_tag = (_au1_yypvt [- 0 ]). __C16_pn ;
}
_name_hide ( (_au1_yypvt [- 0 ]). __C16_pn ) ;
defer_check = 0 ;
yyval . __C16_pn -> _expr__O4.__C4_tp = (_au1_yypvt [-1]). __C16_pt ;
}

# 2091 ""
break ;
case 126 : 
# 2093 ""
{ yyval . __C16_p = (struct node *)(((_au1_yypvt [-1]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [-1]).
# 2093 ""
__C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [-1]). __C16_pn );
yyval . __C16_pn -> _name_n_oper = 123 ;
if (in_typedef ){ 
# 2096 ""
defer_check = 1 ;
in_tag = (_au1_yypvt [- 0 ]). __C16_pn ;
}
_name_hide ( (_au1_yypvt [-1]). __C16_pn ) ;
defer_check = 0 ;
yyval . __C16_pn -> _expr__O4.__C4_tp = (_au1_yypvt [- 0 ]). __C16_pt ;
}

# 2102 ""
break ;
case 127 : 
# 2104 ""
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C16_p ))-> _pvtyp_typ = (_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp = (_au1_yypvt [- 0 ]). __C16_pt ;
}

# 2106 ""
break ;
case 128 : 
# 2108 ""
{ 
# 2109 ""
yyval . __C16_p = (_au1_yypvt [-1]). __C16_p ;
in_arg_list = 0 ;
}

# 2111 ""
break ;
case 129 : 
# 2113 ""
{ yyval . __C16_p = (struct node *)(_au1_yypvt [- 0 ]). __C16_pn ;
}

# 2113 ""
break ;
case 130 : 
# 2115 ""
{ yyval . __C16_p = (struct node *)(((_au1_yypvt [- 0 ]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
# 2115 ""
(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [- 0 ]). __C16_pn );
yyval . __C16_pn -> _name_n_oper = 123 ;
_name_hide ( (_au1_yypvt [- 0 ]). __C16_pn ) ;
yyval . __C16_pn -> _expr__O4.__C4_tp = (_au1_yypvt [-1]). __C16_pt ;
}

# 2119 ""
break ;
case 131 : 
# 2121 ""
{ 
# 2122 ""
yyval . __C16_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
must_be_id = 0 ;
}

# 2124 ""
break ;
case 132 : 
# 2126 ""
{ (((struct ptr *)(_au1_yypvt [-1]). __C16_p ))-> _pvtyp_typ = (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp = (((struct type *)(_au1_yypvt [-1]). __C16_p ));
yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
}

# 2129 ""
break ;
case 133 : 
# 2131 ""
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C16_p ))-> _pvtyp_typ = (_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp = (((struct type *)(_au1_yypvt [- 0 ]). __C16_p ));
}

# 2133 ""
break ;
case 134 : 
# 2135 ""
{ (((struct fct *)(_au1_yypvt [- 0 ]). __C16_p ))-> _fct_returns = (_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp = (((struct type *)(_au1_yypvt [- 0 ]). __C16_p ));
}

# 2137 ""
break ;
case 135 : 
# 2139 ""
{ 
# 2140 ""
yyval . __C16_p = (_au1_yypvt [-1]). __C16_p ;
in_arg_list = 0 ;
}

# 2142 ""
break ;
case 136 : 
# 2144 ""
{ yyval . __C16_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
}

# 2144 ""
break ;
case 137 : 
# 2146 ""
{ (((struct ptr *)(_au1_yypvt [-1]). __C16_p ))-> _pvtyp_typ = (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp = (((struct type *)(_au1_yypvt [-1]). __C16_p ));
yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
must_be_id = 0 ;
}

# 2150 ""
break ;
case 138 : 
# 2152 ""
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C16_p ))-> _pvtyp_typ = (_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp = (((struct type *)(_au1_yypvt [- 0 ]). __C16_p ));
}

# 2154 ""
break ;
case 139 : 
# 2156 ""
{ yyval . __C16_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
}

# 2156 ""
break ;
case 140 : 
# 2158 ""
{ (((struct ptr *)(_au1_yypvt [-1]). __C16_p ))-> _pvtyp_typ = (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp = (((struct type *)(_au1_yypvt [-1]). __C16_p ));
yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
must_be_id = 0 ;
}

# 2162 ""
break ;
case 141 : 
# 2164 ""
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C16_p ))-> _pvtyp_typ = (_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp = (((struct type *)(_au1_yypvt [- 0 ]). __C16_p ));
}

# 2166 ""
break ;
case 142 : 
# 2168 ""
{ (((struct fct *)(_au1_yypvt [- 0 ]). __C16_p ))-> _fct_returns = (_au1_yypvt [-2]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [-2]). __C16_pn -> _expr__O4.__C4_tp = (_au1_yypvt [- 0 ]). __C16_pt ;
yyval . __C16_p = (_au1_yypvt [-2]). __C16_p ;
}

# 2171 ""
break ;
case 143 : 
# 2173 ""
{ (((struct vec *)(_au1_yypvt [- 0 ]). __C16_p ))-> _pvtyp_typ = (_au1_yypvt [-2]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [-2]). __C16_pn -> _expr__O4.__C4_tp = (_au1_yypvt [- 0 ]). __C16_pt ;
yyval . __C16_p = (_au1_yypvt [-2]). __C16_p ;
}

# 2176 ""
break ;
case 144 : 
# 2178 ""
{ yyval . __C16_p = (struct node *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
}

# 2178 ""
break ;
case 145 : 
# 2180 ""
{ (((struct ptr *)(_au1_yypvt [-1]). __C16_p ))-> _pvtyp_typ = (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ;
(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp = (((struct type *)(_au1_yypvt [-1]). __C16_p ));
yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
}

# 2183 ""
break ;
case 146 : 
# 2185 ""
{ 
# 2186 ""
yyval . __C16_p = 0 ;
}

# 2187 ""
break ;
case 147 : 
# 2189 ""
{ 
# 2190 ""
if ((_au1_yypvt [- 0 ]). __C16_p )
# 2191 ""
if ((_au1_yypvt [-1]). __C16_p )
# 2192 ""
( ((_au1_yypvt [-1]). __C16_sl -> _slist_tail -> _stmt_s_list = (_au1_yypvt [-
# 2192 ""
0 ]). __C16_ps ), ((_au1_yypvt [-1]). __C16_sl -> _slist_tail = (_au1_yypvt [- 0 ]). __C16_ps )) ;
else { 
# 2194 ""
yyval . __C16_sl = (struct slist *)( (_au0__Xthis__ctor_slist = 0 ), ( (_au0__Xthis__ctor_slist = (struct slist *)_new ( (long )(sizeof
# 2194 ""
(struct slist))) ), ( (_au0__Xthis__ctor_slist -> _slist_head = (_au0__Xthis__ctor_slist -> _slist_tail = (_au1_yypvt [- 0 ]). __C16_ps )), ((_au0__Xthis__ctor_slist ))) ) ) ;
# 2194 ""

# 2195 ""
stmt_seen = 1 ;
}
}

# 2197 ""
break ;
case 148 : 
# 2199 ""
{ 
# 2200 ""
yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
if ((_au1_yypvt [- 0 ]). __C16_p )stmt_seen = 1 ;
}

# 2202 ""
break ;
case 149 : 
# 2204 ""
{ 
# 2205 ""
yyval . __C16_p = 0 ;
check_decl ( ) ;
}

# 2207 ""
break ;
case 150 : 
# 2209 ""
{ yyval . __C16_p = (_au1_yypvt [-1]). __C16_p ;
stmt_seen = 1 ;
}

# 2211 ""
break ;
case 151 : 
# 2213 ""
{ (cd_vec [cdi ])= cd ;
(stmt_vec [cdi ])= stmt_seen ;
(tn_vec [cdi ])= modified_tn ;
(lcl_blk_vec [cdi ++ ])= local_blk ;
(lcl_tn_vec [cdi ])= local_tn ;
local_blk = 0 ;
local_tn = 0 ;
cd = 0 ;
stmt_seen = 0 ;
modified_tn = 0 ;
}

# 2223 ""
break ;
case 152 : 
# 2225 ""
{ Pname _au3_n ;
Pstmt _au3_ss ;

# 2227 ""
struct block *_au0__Xthis__ctor_block ;

# 2225 ""
_au3_n = name_unlist ( cd ) ;
_au3_ss = stmt_unlist ( (_au1_yypvt [-1]). __C16_sl ) ;
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct block *)_stmt__ctor ( ((struct
# 2227 ""
stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , (_au1_yypvt [-3]). __C16_l , _au3_ss ) )) , ( (_au0__Xthis__ctor_block -> _stmt__O9.__C9_d = _au3_n ), ((_au0__Xthis__ctor_block )))
# 2227 ""
) ) ;
if (local_tn )local_restore ( ) ;
if (local_blk )local_name ( ) ;
if (modified_tn )restore ( ) ;
cd = (cd_vec [-- cdi ]);
stmt_seen = (stmt_vec [cdi ]);
modified_tn = (tn_vec [cdi ]);
local_tn = (lcl_tn_vec [cdi ]);
local_blk = (lcl_blk_vec [cdi ]);
if (cdi < 0 ){ 
# 2721 ""
struct ea _au0__V25 ;

# 2236 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"block level(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_i = ((long )cdi )),
# 2236 ""
((((struct ea *)(& _au0__V25 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} must_be_id = 0 ;
}

# 2238 ""
break ;
case 153 : 
# 2240 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block =
# 2240 ""
(struct block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , (_au1_yypvt [-1]). __C16_l , ((struct stmt *)0 )) )) , (
# 2240 ""
(_au0__Xthis__ctor_block -> _stmt__O9.__C9_d = ((struct name *)0 )), ((_au0__Xthis__ctor_block ))) ) ) ;

# 2240 ""
must_be_id = 0 ;
}

# 2240 ""
break ;
case 154 : 
# 2242 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block =
# 2242 ""
(struct block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , (_au1_yypvt [-2]). __C16_l , ((struct stmt *)0 )) )) , (
# 2242 ""
(_au0__Xthis__ctor_block -> _stmt__O9.__C9_d = ((struct name *)0 )), ((_au0__Xthis__ctor_block ))) ) ) ;

# 2242 ""
must_be_id = 0 ;
}

# 2242 ""
break ;
case 155 : 
# 2244 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
# 2244 ""
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt ->
# 2244 ""
_stmt__O10.__C10_e = (_au1_yypvt [- 0 ]). __C16_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

# 2244 ""
break ;
case 156 : 
# 2246 ""
{ yyval . __C16_p = (struct node *)_stmt__ctor ( (struct stmt *)0 , (unsigned char )3 , (_au1_yypvt [- 0 ]).
# 2246 ""
__C16_l , (struct stmt *)0 ) ;
}

# 2246 ""
break ;
case 157 : 
# 2248 ""
{ yyval . __C16_p = (struct node *)_stmt__ctor ( (struct stmt *)0 , (unsigned char )7 , (_au1_yypvt [- 0 ]).
# 2248 ""
__C16_l , (struct stmt *)0 ) ;
}

# 2248 ""
break ;
case 158 : 
# 2250 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_lstmt = 0 ), ( ( (_au0__Xthis__ctor_lstmt = 0 ), (_au0__Xthis__ctor_lstmt =
# 2250 ""
(struct lstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_lstmt ), ((unsigned char )19 ), (_au1_yypvt [-1]). __C16_l , ((struct stmt *)0 )) )) , (
# 2250 ""
(_au0__Xthis__ctor_lstmt -> _stmt__O9.__C9_d = (_au1_yypvt [- 0 ]). __C16_pn ), ((_au0__Xthis__ctor_lstmt ))) ) ) ;
}

# 2250 ""
break ;
case 159 : 
# 2252 ""
{ stmt_seen = 1 ;
}

# 2252 ""
break ;
case 160 : 
# 2254 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
# 2254 ""
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )10 ), (_au1_yypvt [-4]). __C16_l , (_au1_yypvt [-2]). __C16_ps ) )) , (
# 2254 ""
(_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = (_au1_yypvt [- 0 ]). __C16_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

# 2254 ""
break ;
case 161 : 
# 2256 ""
{ 
# 2257 ""
if (stmt_seen )
# 2258 ""
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ),
# 2258 ""
(_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )1 ), curloc , ((struct stmt *)0 )) )) , (
# 2258 ""
(_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = (((struct expr *)(_au1_yypvt [-1]). __C16_s ))), ((_au0__Xthis__ctor_estmt ))) ) ) ;
else { 
# 2260 ""
Pname _au4_n ;

# 2260 ""
_au4_n = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'A' ) ) ;
_au4_n -> _expr__O4.__C4_tp = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )1 , ((struct name *)(_au1_yypvt [-1]). __C16_s )) ;
if (cd )
# 2263 ""
_nlist_add_list ( cd , _au4_n ) ;
else 
# 2265 ""
cd = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , _au4_n ) ;
yyval . __C16_p = 0 ;
}
}

# 2268 ""
break ;
case 180 : 
# 2270 ""
{ error ( (char *)"`;' missing afterS") ;
}

# 2270 ""
break ;
case 181 : 
# 2272 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
# 2272 ""
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), (_au1_yypvt [- 0 ]). __C16_l , ((struct stmt *)0 )) )) ,
# 2272 ""
( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = dummy ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

# 2272 ""
break ;
case 182 : 
# 2274 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
# 2274 ""
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )28 ), (_au1_yypvt [-2]). __C16_l , ((struct stmt *)0 )) )) , (
# 2274 ""
(_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = (_au1_yypvt [-1]). __C16_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

# 2274 ""
break ;
case 183 : 
# 2276 ""
{ 
# 2277 ""
error ( (char *)"local linkage specification") ;
yyval . __C16_p = (struct node *)(_au1_yypvt [- 0 ]). __C16_pn ;
}

# 2279 ""
break ;
case 184 : 
# 2281 ""
{ Pname _au3_n ;

# 2282 ""
struct block *_au0__Xthis__ctor_block ;

# 2281 ""
_au3_n = (_au1_yypvt [- 0 ]). __C16_pn ;
if (_au3_n )
# 2283 ""
if (stmt_seen ){ 
# 2284 ""
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block =
# 2284 ""
(struct block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , _au3_n -> _name_where , ((struct stmt *)0 )) )) , (
# 2284 ""
(_au0__Xthis__ctor_block -> _stmt__O9.__C9_d = _au3_n ), ((_au0__Xthis__ctor_block ))) ) ) ;
yyval . __C16_ps -> _node_base = 118 ;
}
else { 
# 2288 ""
if (cd )
# 2289 ""
_nlist_add_list ( cd , _au3_n ) ;
else 
# 2291 ""
cd = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , _au3_n ) ;
yyval . __C16_p = 0 ;
}
}

# 2294 ""
break ;
case 185 : 
# 2296 ""
{ 
# 2297 ""
Pname _au3_n ;

# 2297 ""
_au3_n = (_au1_yypvt [- 0 ]). __C16_pn ;
back = 74 ;
{ 
# 2721 ""
struct ea _au0__V26 ;

# 2299 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au3_n -> _name_where , (char *)"%n's definition is nested (did you forget a ``}''?)", (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char
# 2299 ""
*)_au3_n )), ((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
if (cd )
# 2301 ""
_nlist_add_list ( cd , _au3_n ) ;
else 
# 2303 ""
cd = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , _au3_n ) ;
yyval . __C16_p = 0 ;
} }

# 2305 ""
break ;
case 187 : 
# 2307 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_ifstmt = 0 ), ( ( (_au0__Xthis__ctor_ifstmt = 0 ), (_au0__Xthis__ctor_ifstmt =
# 2307 ""
(struct ifstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_ifstmt ), (unsigned char )20 , (_au1_yypvt [-2]). __C16_l , (_au1_yypvt [- 0 ]). __C16_ps ) )) ,
# 2307 ""
( (_au0__Xthis__ctor_ifstmt -> _stmt__O10.__C10_e = (_au1_yypvt [-1]). __C16_pe ), ( (_au0__Xthis__ctor_ifstmt -> _stmt__O11.__C11_else_stmt = ((struct stmt *)0 )), ((_au0__Xthis__ctor_ifstmt ))) ) ) )
# 2307 ""
;
}

# 2307 ""
break ;
case 188 : 
# 2309 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_ifstmt = 0 ), ( ( (_au0__Xthis__ctor_ifstmt = 0 ), (_au0__Xthis__ctor_ifstmt =
# 2309 ""
(struct ifstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_ifstmt ), (unsigned char )20 , (_au1_yypvt [-4]). __C16_l , (_au1_yypvt [-2]). __C16_ps ) )) , (
# 2309 ""
(_au0__Xthis__ctor_ifstmt -> _stmt__O10.__C10_e = (_au1_yypvt [-3]). __C16_pe ), ( (_au0__Xthis__ctor_ifstmt -> _stmt__O11.__C11_else_stmt = (_au1_yypvt [- 0 ]). __C16_ps ), ((_au0__Xthis__ctor_ifstmt ))) ) ) )
# 2309 ""
;
}

# 2309 ""
break ;
case 189 : 
# 2311 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
# 2311 ""
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )39 ), (_au1_yypvt [-2]). __C16_l , (_au1_yypvt [- 0 ]). __C16_ps ) )) ,
# 2311 ""
( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = (_au1_yypvt [-1]). __C16_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

# 2311 ""
break ;
case 190 : 
# 2313 ""
{ stmt_seen = 1 ;
}

# 2313 ""
break ;
case 191 : 
# 2315 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_forstmt = 0 ), ( ( (_au0__Xthis__ctor_forstmt = 0 ), (_au0__Xthis__ctor_forstmt =
# 2315 ""
(struct forstmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_forstmt ), (unsigned char )16 , (_au1_yypvt [-8]). __C16_l , (_au1_yypvt [- 0 ]). __C16_ps ) )) ,
# 2315 ""
( (_au0__Xthis__ctor_forstmt -> _stmt__O11.__C11_for_init = (_au1_yypvt [-5]). __C16_ps ), ( (_au0__Xthis__ctor_forstmt -> _stmt__O10.__C10_e = (_au1_yypvt [-4]). __C16_pe ), ( (_au0__Xthis__ctor_forstmt -> _stmt__O9.__C9_e2 = (_au1_yypvt [-2]).
# 2315 ""
__C16_pe ), ((_au0__Xthis__ctor_forstmt ))) ) ) ) ) ;
}

# 2315 ""
break ;
case 192 : 
# 2317 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt =
# 2317 ""
(struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )33 ), (_au1_yypvt [-2]). __C16_l , (_au1_yypvt [- 0 ]). __C16_ps ) )) ,
# 2317 ""
( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = (_au1_yypvt [-1]). __C16_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

# 2317 ""
break ;
case 193 : 
# 2319 ""
{ yyval . __C16_p = (struct node *)(_au1_yypvt [-1]). __C16_pn ;

# 2319 ""
stmt_seen = 1 ;
}

# 2319 ""
break ;
case 194 : 
# 2321 ""
{ Pname _au3_n ;

# 2322 ""
struct lstmt *_au0__Xthis__ctor_lstmt ;

# 2321 ""
_au3_n = (_au1_yypvt [-1]). __C16_pn ;
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_lstmt = 0 ), ( ( (_au0__Xthis__ctor_lstmt = 0 ), (_au0__Xthis__ctor_lstmt = (struct lstmt *)_stmt__ctor ( ((struct
# 2322 ""
stmt *)_au0__Xthis__ctor_lstmt ), ((unsigned char )115 ), _au3_n -> _name_where , (_au1_yypvt [- 0 ]). __C16_ps ) )) , ( (_au0__Xthis__ctor_lstmt -> _stmt__O9.__C9_d =
# 2322 ""
_au3_n ), ((_au0__Xthis__ctor_lstmt ))) ) ) ;
}

# 2323 ""
break ;
case 195 : 
# 2325 ""
{ stmt_seen = 1 ;
}

# 2325 ""
break ;
case 196 : 
# 2327 ""
{ if ((_au1_yypvt [-2]). __C16_pe == dummy )error ( (char *)"empty case label") ;
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct
# 2328 ""
stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )4 ), (_au1_yypvt [-4]). __C16_l , (_au1_yypvt [- 0 ]). __C16_ps ) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e =
# 2328 ""
(_au1_yypvt [-2]). __C16_pe ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}

# 2329 ""
break ;
case 197 : 
# 2331 ""
{ stmt_seen = 1 ;
}

# 2331 ""
break ;
case 198 : 
# 2333 ""
{ yyval . __C16_p = (struct node *)_stmt__ctor ( (struct stmt *)0 , (unsigned char )8 , (_au1_yypvt [-3]). __C16_l ,
# 2333 ""
(_au1_yypvt [- 0 ]). __C16_ps ) ;
}

# 2333 ""
break ;
case 199 : 
# 2335 ""
{ Pexpr _au3_e ;

# 2335 ""
_au3_e = expr_unlist ( (_au1_yypvt [- 0 ]). __C16_el ) ;
while (_au3_e && (_au3_e -> _expr__O5.__C5_e1 == dummy )){ 
# 2337 ""
register Pexpr _au4_ee2 ;

# 2337 ""
_au4_ee2 = _au3_e -> _expr__O6.__C6_e2 ;
if (_au4_ee2 )error ( (char *)"EX inEL") ;
_expr__dtor ( _au3_e , 1) ;
_au3_e = _au4_ee2 ;
}
yyval . __C16_p = (struct node *)_au3_e ;
}

# 2343 ""
break ;
case 200 : 
# 2345 ""
{ yyval . __C16_el = (struct elist *)( (_au0__Xthis__ctor_elist = 0 ), ( (_au1__Xe__ctor_elist = (struct expr *)_expr__ctor ( (struct
# 2345 ""
expr *)0 , (unsigned char )140 , (_au1_yypvt [- 0 ]). __C16_pe , (struct expr *)0 ) ), ( (_au0__Xthis__ctor_elist = (struct elist *)_new (
# 2345 ""
(long )(sizeof (struct elist))) ), ( (_au0__Xthis__ctor_elist -> _elist_head = (_au0__Xthis__ctor_elist -> _elist_tail = _au1__Xe__ctor_elist )), ((_au0__Xthis__ctor_elist ))) ) ) )
# 2345 ""
;
}

# 2345 ""
break ;
case 201 : 
# 2347 ""
{ ( (_au1__Xe_add_elist = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , (_au1_yypvt [- 0 ]).
# 2347 ""
__C16_pe , (struct expr *)0 ) ), ( ((_au1_yypvt [-2]). __C16_el -> _elist_tail -> _expr__O6.__C6_e2 = _au1__Xe_add_elist ), ((_au1_yypvt [-2]). __C16_el -> _elist_tail = _au1__Xe_add_elist ))
# 2347 ""
) ;
}

# 2347 ""
break ;
case 203 : 
# 2349 ""
{ 
# 2350 ""
if (in_arg_list )
# 2351 ""
error ( (char *)"syntax error: IrL not permitted in AL") ;
else 
# 2353 ""
init_seen = 1 ;
;
if ((_au1_yypvt [-1]). __C16_p )
# 2356 ""
_au3_e = (_au1_yypvt [-1]). __C16_pe ;
else 
# 2358 ""
_au3_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , dummy , (struct expr *)0 ) ;
yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )124 , _au3_e , (struct expr *)0 ) ;
}

# 2360 ""
break ;
case 204 : 
# 2362 ""
{ bbinop :yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (_au1_yypvt [-1]). __C16_t , (_au1_yypvt [-2]). __C16_pe , (_au1_yypvt [-
# 2362 ""
0 ]). __C16_pe ) ;
}

# 2362 ""
break ;
case 205 : 
# 2364 ""
{ goto bbinop ;
}

# 2364 ""
break ;
case 206 : 
# 2366 ""
{ goto bbinop ;
}

# 2366 ""
break ;
case 207 : 
# 2368 ""
{ goto bbinop ;
}

# 2368 ""
break ;
case 208 : 
# 2370 ""
{ goto bbinop ;
}

# 2370 ""
break ;
case 209 : 
# 2372 ""
{ goto bbinop ;
}

# 2372 ""
break ;
case 210 : 
# 2374 ""
{ goto bbinop ;
}

# 2374 ""
break ;
case 211 : 
# 2376 ""
{ goto bbinop ;
}

# 2376 ""
break ;
case 212 : 
# 2378 ""
{ goto bbinop ;
}

# 2378 ""
break ;
case 213 : 
# 2380 ""
{ goto bbinop ;
}

# 2380 ""
break ;
case 214 : 
# 2382 ""
{ goto bbinop ;
}

# 2382 ""
break ;
case 215 : 
# 2384 ""
{ goto bbinop ;
}

# 2384 ""
break ;
case 216 : 
# 2386 ""
{ goto bbinop ;
}

# 2386 ""
break ;
case 217 : 
# 2388 ""
{ goto bbinop ;
}

# 2388 ""
break ;
case 218 : 
# 2390 ""
{ goto bbinop ;
}

# 2390 ""
break ;
case 219 : 
# 2392 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_qexpr = 0 ), ( ( (_au0__Xthis__ctor_qexpr = 0 ), (_au0__Xthis__ctor_qexpr =
# 2392 ""
(struct qexpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_qexpr ), (unsigned char )68 , (_au1_yypvt [-2]). __C16_pe , (_au1_yypvt [- 0 ]). __C16_pe ) )) ,
# 2392 ""
( (_au0__Xthis__ctor_qexpr -> _expr__O7.__C7_cond = (_au1_yypvt [-4]). __C16_pe ), ((_au0__Xthis__ctor_qexpr ))) ) ) ;
}

# 2392 ""
break ;
case 220 : 
# 2394 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )9 , (_au1_yypvt [- 0 ]).
# 2394 ""
__C16_pe , (struct expr *)0 ) ;
}

# 2394 ""
break ;
case 221 : 
# 2396 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )9 , (_au1_yypvt [- 0 ]).
# 2396 ""
__C16_pe , (_au1_yypvt [-2]). __C16_pe ) ;
}

# 2396 ""
break ;
case 222 : 
# 2398 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )188 , (_au1_yypvt [- 0 ]).
# 2398 ""
__C16_pe , (struct expr *)0 ) ;
}

# 2398 ""
break ;
case 223 : 
# 2400 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )188 , (_au1_yypvt [- 0 ]).
# 2400 ""
__C16_pe , (_au1_yypvt [-2]). __C16_pe ) ;
}

# 2400 ""
break ;
case 225 : 
# 2402 ""
{ binop :yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (_au1_yypvt [-1]). __C16_t , (_au1_yypvt [-2]). __C16_pe , (_au1_yypvt [-
# 2402 ""
0 ]). __C16_pe ) ;
}

# 2402 ""
break ;
case 226 : 
# 2404 ""
{ goto binop ;
}

# 2404 ""
break ;
case 227 : 
# 2406 ""
{ goto binop ;
}

# 2406 ""
break ;
case 228 : 
# 2408 ""
{ goto binop ;
}

# 2408 ""
break ;
case 229 : 
# 2410 ""
{ goto binop ;
}

# 2410 ""
break ;
case 230 : 
# 2412 ""
{ goto binop ;
}

# 2412 ""
break ;
case 231 : 
# 2414 ""
{ goto binop ;
}

# 2414 ""
break ;
case 232 : 
# 2416 ""
{ goto binop ;
}

# 2416 ""
break ;
case 233 : 
# 2418 ""
{ goto binop ;
}

# 2418 ""
break ;
case 234 : 
# 2420 ""
{ goto binop ;
}

# 2420 ""
break ;
case 235 : 
# 2422 ""
{ goto binop ;
}

# 2422 ""
break ;
case 236 : 
# 2424 ""
{ goto binop ;
}

# 2424 ""
break ;
case 237 : 
# 2426 ""
{ goto binop ;
}

# 2426 ""
break ;
case 238 : 
# 2428 ""
{ goto binop ;
}

# 2428 ""
break ;
case 239 : 
# 2430 ""
{ goto binop ;
}

# 2430 ""
break ;
case 240 : 
# 2432 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_qexpr = 0 ), ( ( (_au0__Xthis__ctor_qexpr = 0 ), (_au0__Xthis__ctor_qexpr =
# 2432 ""
(struct qexpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_qexpr ), (unsigned char )68 , (_au1_yypvt [-2]). __C16_pe , (_au1_yypvt [- 0 ]). __C16_pe ) )) ,
# 2432 ""
( (_au0__Xthis__ctor_qexpr -> _expr__O7.__C7_cond = (_au1_yypvt [-4]). __C16_pe ), ((_au0__Xthis__ctor_qexpr ))) ) ) ;
}

# 2432 ""
break ;
case 241 : 
# 2434 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )9 , (_au1_yypvt [- 0 ]).
# 2434 ""
__C16_pe , (struct expr *)0 ) ;
}

# 2434 ""
break ;
case 242 : 
# 2436 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )9 , (_au1_yypvt [- 0 ]).
# 2436 ""
__C16_pe , (_au1_yypvt [-2]). __C16_pe ) ;
}

# 2436 ""
break ;
case 243 : 
# 2438 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )188 , (_au1_yypvt [- 0 ]).
# 2438 ""
__C16_pe , (struct expr *)0 ) ;
}

# 2438 ""
break ;
case 244 : 
# 2440 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )188 , (_au1_yypvt [- 0 ]).
# 2440 ""
__C16_pe , (_au1_yypvt [-2]). __C16_pe ) ;
}

# 2440 ""
break ;
case 245 : 
# 2442 ""
{ 
# 2443 ""
init_seen = 0 ;
}

# 2444 ""
break ;
case 246 : 
# 2446 ""
{ yyval . __C16_p = (struct node *)dummy ;
}

# 2446 ""
break ;
case 247 : 
# 2448 ""
{ goto new1 ;
}

# 2448 ""
break ;
case 248 : 
# 2450 ""
{ new1 :
# 2451 ""
{ Ptype _au3_t ;

# 2452 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2451 ""
_au3_t = (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ;
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
# 2452 ""
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )23 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au3_t ),
# 2452 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
}
}

# 2453 ""
break ;
case 249 : 
# 2455 ""
{ goto new3 ;
}

# 2455 ""
break ;
case 250 : 
# 2457 ""
{ new3 :
# 2458 ""
{ Ptype _au3_t ;

# 2459 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2458 ""
_au3_t = (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ;
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
# 2459 ""
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )184 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au3_t ),
# 2459 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
}
}

# 2460 ""
break ;
case 251 : 
# 2462 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (_au1_yypvt [- 0 ]). __C16_t , (_au1_yypvt [-1]). __C16_pe ,
# 2462 ""
(struct expr *)0 ) ;
}

# 2462 ""
break ;
case 252 : 
# 2464 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr =
# 2464 ""
(struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )113 ), (_au1_yypvt [- 0 ]). __C16_pe , (struct expr *)0 ) )) ,
# 2464 ""
( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = (_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
}

# 2464 ""
break ;
case 253 : 
# 2466 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , (_au1_yypvt [- 0 ]).
# 2466 ""
__C16_pe , (struct expr *)0 ) ;
}

# 2466 ""
break ;
case 254 : 
# 2468 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )112 , (struct expr *)0 ,
# 2468 ""
(_au1_yypvt [- 0 ]). __C16_pe ) ;
}

# 2468 ""
break ;
case 255 : 
# 2470 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )107 , (struct expr *)0 ,
# 2470 ""
(_au1_yypvt [- 0 ]). __C16_pe ) ;
}

# 2470 ""
break ;
case 256 : 
# 2472 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )172 , (struct expr *)0 ,
# 2472 ""
(_au1_yypvt [- 0 ]). __C16_pe ) ;
}

# 2472 ""
break ;
case 257 : 
# 2474 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )46 , (struct expr *)0 ,
# 2474 ""
(_au1_yypvt [- 0 ]). __C16_pe ) ;
}

# 2474 ""
break ;
case 258 : 
# 2476 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )47 , (struct expr *)0 ,
# 2476 ""
(_au1_yypvt [- 0 ]). __C16_pe ) ;
}

# 2476 ""
break ;
case 259 : 
# 2478 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (_au1_yypvt [-1]). __C16_t , (struct expr *)0 , (_au1_yypvt [-
# 2478 ""
0 ]). __C16_pe ) ;
}

# 2478 ""
break ;
case 260 : 
# 2480 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr =
# 2480 ""
(struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )30 ), (_au1_yypvt [- 0 ]). __C16_pe , (struct expr *)0 ) )) ,
# 2480 ""
( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)0 )), ((_au0__Xthis__ctor_texpr ))) ) ) ;
}

# 2480 ""
break ;
case 261 : 
# 2482 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr =
# 2482 ""
(struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , (
# 2482 ""
(_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
}

# 2482 ""
break ;
case 262 : 
# 2484 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , (_au1_yypvt [-3]). __C16_pe ,
# 2484 ""
(_au1_yypvt [-1]). __C16_pe ) ;
}

# 2484 ""
break ;
case 263 : 
# 2486 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref =
# 2486 ""
(struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )44 ), (_au1_yypvt [-2]). __C16_pe , (struct expr *)0 ) )) , (
# 2486 ""
(_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)(_au1_yypvt [- 0 ]). __C16_pn )), ((_au0__Xthis__ctor_ref ))) ) ) ;
}

# 2486 ""
break ;
case 264 : 
# 2488 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (_au1_yypvt [-1]). __C16_t , (_au1_yypvt [-2]). __C16_pe , (_au1_yypvt [-
# 2488 ""
0 ]). __C16_pe ) ;
}

# 2488 ""
break ;
case 265 : 
# 2490 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_ref = 0 ), ( (_au1__Xb__ctor_ref = (struct expr *)(((_au1_yypvt [- 0 ]).
# 2490 ""
__C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [- 0 ]). __C16_pn )),
# 2490 ""
( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )44 ), (_au1_yypvt [-2]). __C16_pe ,
# 2490 ""
(struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = _au1__Xb__ctor_ref ), ((_au0__Xthis__ctor_ref ))) ) ) ) ;
}

# 2490 ""
break ;
case 266 : 
# 2492 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref =
# 2492 ""
(struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), (_au1_yypvt [-2]). __C16_pe , (struct expr *)0 ) )) , (
# 2492 ""
(_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)(_au1_yypvt [- 0 ]). __C16_pn )), ((_au0__Xthis__ctor_ref ))) ) ) ;
}

# 2492 ""
break ;
case 267 : 
# 2494 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_ref = 0 ), ( (_au1__Xb__ctor_ref = (struct expr *)(((_au1_yypvt [- 0 ]).
# 2494 ""
__C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 , (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [- 0 ]). __C16_pn )),
# 2494 ""
( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), (_au1_yypvt [-2]). __C16_pe ,
# 2494 ""
(struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = _au1__Xb__ctor_ref ), ((_au0__Xthis__ctor_ref ))) ) ) ) ;
}

# 2494 ""
break ;
case 269 : 
# 2496 ""
{ 
# 2497 ""
if (init_seen )
# 2498 ""
error ( (char *)"syntax error:IrL illegal within ()") ;
}

# 2499 ""
break ;
case 270 : 
# 2501 ""
{ yyval . __C16_p = (_au1_yypvt [-1]). __C16_p ;
}

# 2501 ""
break ;
case 271 : 
# 2503 ""
{ yyval . __C16_p = (struct node *)zero ;
}

# 2503 ""
break ;
case 272 : 
# 2505 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )82 , (struct expr *)0 ,
# 2505 ""
(struct expr *)0 ) ;
yyval . __C16_pe -> _expr__O5.__C5_string = (_au1_yypvt [- 0 ]). __C16_s ;
}

# 2507 ""
break ;
case 273 : 
# 2509 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )83 , (struct expr *)0 ,
# 2509 ""
(struct expr *)0 ) ;
yyval . __C16_pe -> _expr__O5.__C5_string = (_au1_yypvt [- 0 ]). __C16_s ;
}

# 2511 ""
break ;
case 274 : 
# 2513 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )81 , (struct expr *)0 ,
# 2513 ""
(struct expr *)0 ) ;
yyval . __C16_pe -> _expr__O5.__C5_string = (_au1_yypvt [- 0 ]). __C16_s ;
}

# 2515 ""
break ;
case 275 : 
# 2517 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )84 , (struct expr *)0 ,
# 2517 ""
(struct expr *)0 ) ;
yyval . __C16_pe -> _expr__O5.__C5_string = (_au1_yypvt [- 0 ]). __C16_s ;
}

# 2519 ""
break ;
case 276 : 
# 2521 ""
{ yyval . __C16_p = (struct node *)_expr__ctor ( (struct expr *)0 , (unsigned char )34 , (struct expr *)0 ,
# 2521 ""
(struct expr *)0 ) ;
}

# 2521 ""
break ;
case 277 : 
# 2523 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( (_au1__Xtt__ctor_texpr = tok_to_type ( (_au1_yypvt [-3]). __C16_t )
# 2523 ""
), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), (_au1_yypvt [-1]).
# 2523 ""
__C16_pe , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au1__Xtt__ctor_texpr ), ((_au0__Xthis__ctor_texpr ))) ) ) ) ;
# 2523 ""
}

# 2523 ""
break ;
case 278 : 
# 2525 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr =
# 2525 ""
(struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), (_au1_yypvt [-1]). __C16_pe , (struct expr *)0 ) )) , (
# 2525 ""
(_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = (_au1_yypvt [-3]). __C16_pn -> _expr__O4.__C4_tp ), ((_au0__Xthis__ctor_texpr ))) ) ) ;
}

# 2525 ""
break ;
case 279 : 
# 2527 ""
{ goto new2 ;
}

# 2527 ""
break ;
case 280 : 
# 2529 ""
{ new2 :
# 2530 ""
{ Ptype _au3_t ;

# 2531 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2530 ""
_au3_t = (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ;
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
# 2531 ""
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )23 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au3_t ),
# 2531 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
yyval . __C16_pe -> _expr__O6.__C6_e2 = (_au1_yypvt [-2]). __C16_pe ;
}
}

# 2533 ""
break ;
case 281 : 
# 2535 ""
{ goto new4 ;
}

# 2535 ""
break ;
case 282 : 
# 2537 ""
{ new4 :
# 2538 ""
{ Ptype _au3_t ;

# 2539 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2538 ""
_au3_t = (_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ;
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
# 2539 ""
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )184 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au3_t ),
# 2539 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
yyval . __C16_pe -> _expr__O6.__C6_e2 = (_au1_yypvt [-2]). __C16_pe ;
}
}

# 2541 ""
break ;
case 283 : 
# 2543 ""
{ 
# 2544 ""
Pexpr _au3_ee ;
Pexpr _au3_e ;

# 2546 ""
struct call *_au0__Xthis__ctor_call ;

# 2544 ""
_au3_ee = (_au1_yypvt [-1]). __C16_pe ;
_au3_e = (_au1_yypvt [-3]). __C16_pe ;
if ((_au3_e -> _node_base == 23 )|| (_au3_e -> _node_base == 184 ))
# 2547 ""
_au3_e -> _expr__O5.__C5_e1 = _au3_ee ;
else 
# 2549 ""
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor (
# 2549 ""
((struct expr *)_au0__Xthis__ctor_call ), (unsigned char )109 , _au3_e , _au3_ee ) )) , ((_au0__Xthis__ctor_call ))) ) ;
}

# 2550 ""
break ;
case 284 : 
# 2552 ""
{ yyval . __C16_pn = (_au1_yypvt [- 0 ]). __C16_pn ;
}

# 2552 ""
break ;
case 285 : 
# 2554 ""
{ yyval . __C16_pn = sta_name ;
}

# 2554 ""
break ;
case 286 : 
# 2556 ""
{ yyval . __C16_p = (struct node *)(_au1_yypvt [- 0 ]). __C16_pn ;
}

# 2556 ""
break ;
case 287 : 
# 2558 ""
{ yyval . __C16_p = (struct node *)(((_au1_yypvt [- 0 ]). __C16_pn -> _node_base == 123 )? _name__ctor ( (struct name *)0 ,
# 2558 ""
(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O5.__C5_string ) : (_au1_yypvt [- 0 ]). __C16_pn );
yyval . __C16_pn -> _name__O8.__C8_n_qualifier = (_au1_yypvt [-1]). __C16_pn ;
}

# 2560 ""
break ;
case 288 : 
# 2562 ""
{ yyval . __C16_p = (struct node *)_name__ctor ( (struct name *)0 , oper_name ( (_au1_yypvt [- 0 ]). __C16_t ) )
# 2562 ""
;
yyval . __C16_pn -> _name_n_oper = (_au1_yypvt [- 0 ]). __C16_t ;
}

# 2564 ""
break ;
case 289 : 
# 2566 ""
{ yyval . __C16_p = (struct node *)_name__ctor ( (struct name *)0 , oper_name ( (_au1_yypvt [- 0 ]). __C16_t ) )
# 2566 ""
;
yyval . __C16_pn -> _name_n_oper = (_au1_yypvt [- 0 ]). __C16_t ;
yyval . __C16_pn -> _name__O8.__C8_n_qualifier = (_au1_yypvt [-2]). __C16_pn ;
}

# 2569 ""
break ;
case 290 : 
# 2571 ""
{ yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
sig_name ( yyval . __C16_pn ) ;
}

# 2573 ""
break ;
case 291 : 
# 2575 ""
{ yyval . __C16_p = (_au1_yypvt [- 0 ]). __C16_p ;
sig_name ( yyval . __C16_pn ) ;
yyval . __C16_pn -> _name__O8.__C8_n_qualifier = (_au1_yypvt [-2]). __C16_pn ;
}

# 2578 ""
break ;
case 292 : 
# 2580 ""
{ 
# 2581 ""
if (strcmp ( (char *)(_au1_yypvt [-2]). __C16_pn -> _expr__O5.__C5_string , (char *)(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O5.__C5_string )
# 2581 ""
)error ( (char *)"syntax error: inconsistent destructor notation") ;
yyval . __C16_p = (struct node *)_name__ctor ( (struct name *)0 , oper_name ( (unsigned char )162 ) ) ;
yyval . __C16_pn -> _name_n_oper = 162 ;
yyval . __C16_pn -> _name__O8.__C8_n_qualifier = (_au1_yypvt [-2]). __C16_pn ;
}

# 2585 ""
break ;
case 293 : 
# 2587 ""
{ yyval . __C16_p = (struct node *)_name_normalize ( (_au1_yypvt [-1]). __C16_pn , ((struct basetype *)(_au1_yypvt [-2]). __C16_p ), (struct block *)0 ,
# 2587 ""
(unsigned char )1 ) ;
}

# 2587 ""
break ;
case 294 : 
# 2589 ""
{ check_cast ( ) ;
}

# 2589 ""
break ;
case 295 : 
# 2591 ""
{ 
# 2592 ""
TOK _au3_t ;

# 2592 ""
_au3_t = (_au1_yypvt [- 0 ]). __C16_t ;
switch (_au3_t ){ 
# 2594 ""
case 18 : 
# 2595 ""
case 76 : 
# 2596 ""
case 27 : 
# 2597 ""
case 31 : 
# 2598 ""
case 14 : 
# 2599 ""
case 2 :
# 2599 ""

# 2600 ""
case 77 : 
# 2601 ""
{ 
# 2721 ""
struct ea _au0__V27 ;

# 2601 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k in operatorT", (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_i = ((long )_au3_t )), ((((struct ea *)(&
# 2601 ""
_au0__V27 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au3_t = 21 ;
} }
yyval . __C16_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , _au3_t , (struct name *)0 ) ;
}

# 2605 ""
break ;
case 296 : 
# 2607 ""
{ yyval . __C16_p = (struct node *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )97 , (_au1_yypvt [- 0 ]).
# 2607 ""
__C16_pn ) ;
}

# 2607 ""
break ;
case 297 : 
# 2609 ""
{ 
# 2610 ""
if (DECL_TYPE != -1)
# 2611 ""
yyval . __C16_p = (struct node *)_basetype_type_adj ( (_au1_yypvt [-1]). __C16_pb , (_au1_yypvt [- 0 ]). __C16_t )
# 2611 ""
;
DECL_TYPE = 0 ;
}

# 2613 ""
break ;
case 298 : 
# 2615 ""
{ 
# 2616 ""
if (DECL_TYPE != -1)
# 2617 ""
yyval . __C16_p = (struct node *)_basetype_name_adj ( (_au1_yypvt [-1]). __C16_pb , (_au1_yypvt [- 0 ]). __C16_pn )
# 2617 ""
;
DECL_TYPE = 0 ;
}

# 2619 ""
break ;
case 299 : 
# 2621 ""
{ yyval . __C16_p = (struct node *)_name_normalize ( (_au1_yypvt [- 0 ]). __C16_pn , ((struct basetype *)(_au1_yypvt [-1]). __C16_p ), (struct
# 2621 ""
block *)0 , (unsigned char )1 ) ;
}

# 2621 ""
break ;
case 300 : 
# 2623 ""
{ yyval . __C16_p = (struct node *)_name_normalize ( (_au1_yypvt [- 0 ]). __C16_pn , ((struct basetype *)(_au1_yypvt [-1]). __C16_p ), (struct
# 2623 ""
block *)0 , (unsigned char )1 ) ;
}

# 2623 ""
break ;
case 301 : 
# 2625 ""
{ yyval . __C16_p = (struct node *)_name_normalize ( (_au1_yypvt [- 0 ]). __C16_pn , ((struct basetype *)(_au1_yypvt [-1]). __C16_p ), (struct
# 2625 ""
block *)0 , (unsigned char )0 ) ;
}

# 2625 ""
break ;
case 302 : 
# 2627 ""
{ yyval . __C16_p = (struct node *)_name_normalize ( (_au1_yypvt [-2]). __C16_pn , ((struct basetype *)(_au1_yypvt [-3]). __C16_p ), (struct block *)0 ,
# 2627 ""
(unsigned char )0 ) ;
yyval . __C16_pn -> _expr__O6.__C6_n_initializer = (_au1_yypvt [- 0 ]). __C16_pe ;
}

# 2629 ""
break ;
case 303 : 
# 2631 ""
{ 
# 2632 ""
check_decl ( ) ;
in_arg_list = 1 ;
if (in_class_decl )in_mem_fct = 1 ;
}

# 2635 ""
break ;
case 304 : 
# 2637 ""
{ 
# 2638 ""
yyval . __C16_p = (struct node *)_fct__ctor ( (struct fct *)0 , (struct type *)0 , name_unlist ( (_au1_yypvt [-2]). __C16_nl )
# 2638 ""
, (_au1_yypvt [-1]). __C16_t ) ;
if (((yychar == -1)? ( (yychar = lalex ( ) ), yychar ) : yychar )!= 69 )in_arg_list = 0 ;
}

# 2640 ""
break ;
case 305 : 
# 2642 ""
{ 
# 2643 ""
yyval . __C16_p = (struct node *)_fct__ctor ( (struct fct *)0 , (struct type *)0 , name_unlist ( (_au1_yypvt [-3]). __C16_nl )
# 2643 ""
, (_au1_yypvt [-2]). __C16_t ) ;
in_arg_list = 0 ;
if ((_au1_yypvt [- 0 ]). __C16_t != 26 )
# 2646 ""
if (la_look ( ) != 72 ){ 
# 2647 ""
{ 
# 2721 ""
struct ea _au0__V28 ;

# 2647 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"syntax error: unexpected%k (did you forget a `;'?)", (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_i = ((long )(_au1_yypvt [- 0 ]). __C16_t )),
# 2647 ""
((((struct ea *)(& _au0__V28 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
{ union _C16 _au5_y ;

# 2648 ""
_au5_y . __C16_t = 72 ;

# 2648 ""
la_backup ( (unsigned char )72 , _au5_y ) ;
}

# 2649 ""
back = (_au1_yypvt [- 0 ]). __C16_t ;
} }
else { 
# 2721 ""
struct ea _au0__V29 ;

# 2651 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"syntax error: unexpected%k", (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_i = ((long )(_au1_yypvt [- 0 ]). __C16_t )),
# 2651 ""
((((struct ea *)(& _au0__V29 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} (((struct fct *)yyval . __C16_pt ))-> _fct_f_const = 1 ;
}

# 2653 ""
break ;
case 306 : 
# 2655 ""
{ 
# 2656 ""
if ((_au1_yypvt [- 0 ]). __C16_p )
# 2657 ""
if ((_au1_yypvt [-2]). __C16_p )
# 2658 ""
( ((_au1_yypvt [-2]). __C16_nl -> _nlist_tail -> _name_n_list = (_au1_yypvt [-
# 2658 ""
0 ]). __C16_pn ), ((_au1_yypvt [-2]). __C16_nl -> _nlist_tail = (_au1_yypvt [- 0 ]). __C16_pn )) ;
else { 
# 2660 ""
error ( (char *)"AD syntax") ;
yyval . __C16_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]). __C16_pn ) ;
}
else 
# 2664 ""
error ( (char *)"AD syntax") ;
}

# 2665 ""
break ;
case 307 : 
# 2667 ""
{ 
# 2668 ""
if ((_au1_yypvt [- 0 ]). __C16_p )yyval . __C16_nl = (struct nlist *)_nlist__ctor ( (struct nlist *)0 , (_au1_yypvt [- 0 ]).
# 2668 ""
__C16_pn ) ;
}

# 2669 ""
break ;
case 309 : 
# 2671 ""
{ yyval . __C16_p = 0 ;
}

# 2671 ""
break ;
case 310 : 
# 2673 ""
{ yyval . __C16_t = 1 ;
}

# 2673 ""
break ;
case 311 : 
# 2675 ""
{ yyval . __C16_t = 155 ;
}

# 2675 ""
break ;
case 312 : 
# 2677 ""
{ yyval . __C16_t = 155 ;
}

# 2677 ""
break ;
case 313 : 
# 2679 ""
{ 
# 2680 ""
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long
# 2680 ""
)(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)0 )),
# 2680 ""
((_au0__Xthis__ctor_ptr ))) ) ) ) ;
must_be_id = 1 ;
}

# 2682 ""
break ;
case 314 : 
# 2684 ""
{ 
# 2685 ""
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long
# 2685 ""
)(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )158 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)0 )),
# 2685 ""
((_au0__Xthis__ctor_ptr ))) ) ) ) ;
must_be_id = 1 ;
}

# 2687 ""
break ;
case 315 : 
# 2689 ""
{ yyval . __C16_p = (struct node *)doptr ( (unsigned char )125 , (_au1_yypvt [- 0 ]). __C16_t ) ;
# 2689 ""
}

# 2689 ""
break ;
case 316 : 
# 2691 ""
{ 
# 2692 ""
switch ((_au1_yypvt [- 0 ]). __C16_t ){ 
# 2693 ""
case 26 : 
# 2694 ""
(_au1_yypvt [-1]). __C16_pp -> _ptr_rdo = 1 ;

# 2694 ""
break ;
case 170 : 
# 2696 ""
errorFI_PC__ ( (int )'w' , (char *)"\"volatile\" not implemented (ignored)") ;
break ;
default : 
# 2699 ""
{ 
# 2721 ""
struct ea _au0__V30 ;

# 2699 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"syntax error: *%k", (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_i = ((long )(_au1_yypvt [- 0 ]). __C16_t )),
# 2699 ""
((((struct ea *)(& _au0__V30 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
yyval . __C16_p = (struct node *)(_au1_yypvt [-1]). __C16_pp ;
}

# 2702 ""
break ;
case 317 : 
# 2704 ""
{ yyval . __C16_p = (struct node *)doptr ( (unsigned char )158 , (_au1_yypvt [- 0 ]). __C16_t ) ;
# 2704 ""
}

# 2704 ""
break ;
case 318 : 
# 2706 ""
{ 
# 2707 ""
yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long
# 2707 ""
)(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)0 )),
# 2707 ""
((_au0__Xthis__ctor_ptr ))) ) ) ) ;
yyval . __C16_pp -> _ptr_memof = (((struct classdef *)(((struct basetype *)(_au1_yypvt [- 0 ]). __C16_pn -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
must_be_id = 1 ;
}

# 2710 ""
break ;
case 319 : 
# 2712 ""
{ yyval . __C16_p = (struct node *)doptr ( (unsigned char )125 , (_au1_yypvt [- 0 ]). __C16_t ) ;
# 2712 ""

# 2713 ""
yyval . __C16_pp -> _ptr_memof = (((struct classdef *)(((struct basetype *)(_au1_yypvt [-1]). __C16_pn -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
}

# 2714 ""
break ;
case 320 : 
# 2716 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_vec = 0 ), ( (_au0__Xthis__ctor_vec = (struct vec *)_new ( (long
# 2716 ""
)(sizeof (struct vec))) ), ( (_au0__Xthis__ctor_vec -> _node_base = 110 ), ( (_au0__Xthis__ctor_vec -> _pvtyp_typ = ((struct type *)0 )), ( (_au0__Xthis__ctor_vec ->
# 2716 ""
_vec_dim = (((_au1_yypvt [-1]). __C16_pe != dummy )? (_au1_yypvt [-1]). __C16_pe : (((struct expr *)0 )))), ((_au0__Xthis__ctor_vec ))) ) ) ) ) ;
# 2716 ""
}

# 2716 ""
break ;
case 321 : 
# 2718 ""
{ yyval . __C16_p = (struct node *)( (_au0__Xthis__ctor_vec = 0 ), ( (_au0__Xthis__ctor_vec = (struct vec *)_new ( (long
# 2718 ""
)(sizeof (struct vec))) ), ( (_au0__Xthis__ctor_vec -> _node_base = 110 ), ( (_au0__Xthis__ctor_vec -> _pvtyp_typ = ((struct type *)0 )), ( (_au0__Xthis__ctor_vec ->
# 2718 ""
_vec_dim = ((struct expr *)0 )), ((_au0__Xthis__ctor_vec ))) ) ) ) ) ;
}

# 2718 ""
break ;
}
goto yystack ;
}
;

/* the end */
