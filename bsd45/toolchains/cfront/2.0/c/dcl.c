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
struct dcl_context ccvec [20];

# 831 ""
struct dcl_context *cc = ccvec ;
int byte_offset = 0 ;
int bit_offset = 0 ;
int max_align = 0 ;
int friend_in_class = 0 ;
static Pstmt itail ;
Pname dclass ();
Pname denum ();
char merge_init ();
char dosimpl (_au0_e , _au0_n )Pexpr _au0_e ;

# 840 ""
Pname _au0_n ;
{ 
# 842 ""
extern Pname curr_fct ;
extern Pname dummy_fct ;
extern char make_dummy ();

# 849 ""
Pname _au1_cf ;

# 845 ""
if (_au0_n == 0 ){ 
# 846 ""
if (dummy_fct == 0 )make_dummy ( ) ;
_au0_n = dummy_fct ;
}
_au1_cf = curr_fct ;
curr_fct = _au0_n ;
_expr_simpl ( _au0_e ) ;
curr_fct = _au1_cf ;
}
;

# 854 ""
static Pexpr co_array_init (_au0_n , _au0_tbl )Pname _au0_n ;

# 854 ""
Ptable _au0_tbl ;
{ 
# 856 ""
Pexpr _au1_init ;

# 861 ""
Pexpr _au1_el ;
Pvec _au1_v ;

# 864 ""
Pname _au1_cn ;
Pclass _au1_cl ;
int _au1_i ;
int _au1_count ;
Pexpr _au1_il2 ;
Pexpr _au1_il ;

# 856 ""
_au1_init = _au0_n -> _expr__O6.__C6_n_initializer ;
if (_au1_init -> _node_base != 124 ){ 
# 858 ""
{ 
# 914 ""
struct ea _au0__V12 ;

# 858 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIr for array ofCOs %n", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 858 ""
_au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct expr *)0 ;
} }
_au1_el = 0 ;

# 861 ""
_au1_v = (((struct vec *)_au0_n -> _expr__O4.__C4_tp ));

# 863 ""
while (_au1_v -> _node_base == 97 )_au1_v = (((struct vec *)(((struct basetype *)_au1_v ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
_au1_cn = _type_is_cl_obj ( _au1_v -> _pvtyp_typ ) ;

# 864 ""
_au1_cl = (_au1_cn ? (((struct classdef *)_au1_cn -> _expr__O4.__C4_tp )): (((struct classdef *)0 )));

# 864 ""
_au1_i = _au1_v -> _vec_size ;

# 864 ""
_au1_count = 0 ;

# 864 ""
;

# 869 ""
for(_au1_il = _au1_init -> _expr__O5.__C5_e1 ;_au1_il ;_au1_il = _au1_il2 ) { 
# 870 ""
Pexpr _au2_e ;

# 871 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 871 ""
struct ival *_au0__Xthis__ctor_ival ;

# 871 ""
long _au1__Xii__ctor_ival ;

# 870 ""
_au2_e = _au1_il -> _expr__O5.__C5_e1 ;
_au1_il2 = _au1_il -> _expr__O6.__C6_e2 ;
_au1_il -> _expr__O6.__C6_e2 = 0 ;
if (_au2_e == dummy )break ;
if (_au2_e -> _node_base == 157 ){ 
# 875 ""
switch (_au2_e -> _expr__O7.__C7_tp2 -> _node_base ){ 
# 876 ""
case 6 : 
# 877 ""
if ((((struct classdef *)_au2_e -> _expr__O7.__C7_tp2 ))!=
# 877 ""
_au1_cl )_au2_e = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 877 ""
((unsigned char )157 ), _au1_il , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au1_cl )), ((_au0__Xthis__ctor_texpr )))
# 877 ""
) ) ;
break ;
default : 
# 880 ""
{ Pname _au4_n2 ;

# 881 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 880 ""
_au4_n2 = _type_is_cl_obj ( _au2_e -> _expr__O7.__C7_tp2 ) ;
if ((_au4_n2 == 0 )|| ((((struct classdef *)_au4_n2 -> _expr__O4.__C4_tp ))!= _au1_cl ))_au2_e = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr =
# 881 ""
0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), _au1_il , (struct expr *)0 ) )) ,
# 881 ""
( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au1_cl )), ((_au0__Xthis__ctor_texpr ))) ) ) ;
}
}
}
else _au2_e = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct
# 885 ""
expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), _au1_il , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au1_cl )),
# 885 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
_au2_e -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , (struct expr *)_au0_n , (struct expr *)( (_au0__Xthis__ctor_ival =
# 886 ""
0 ), ( (_au1__Xii__ctor_ival = (_au1_count ++ )), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ),
# 886 ""
(unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = _au1__Xii__ctor_ival ), ((_au0__Xthis__ctor_ival )))
# 886 ""
) ) ) ) ;
_au2_e = _expr_typ ( _au2_e , _au0_tbl ) ;
dosimpl ( _au2_e , cc -> _dcl_context_nof ) ;
if (sti_tbl == _au0_tbl ){ 
# 890 ""
extern struct loc no_where ;
Pstmt _au3_ist ;

# 892 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 891 ""
_au3_ist = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 891 ""
((unsigned char )72 ), no_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au2_e ), ((_au0__Xthis__ctor_estmt ))) )
# 891 ""
) ;
if (st_ilist == 0 )
# 893 ""
st_ilist = _au3_ist ;
else 
# 895 ""
itail -> _stmt_s_list = _au3_ist ;
itail = _au3_ist ;
}
else { 
# 899 ""
_au1_el = (_au1_el ? _expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au1_el , _au2_e ) : _au2_e );
# 899 ""
}
}

# 902 ""
if (_au1_i == 0 )
# 903 ""
_au1_v -> _vec_size = _au1_count ;
else if (_au1_i == _au1_count )
# 905 ""
;
else if (_au1_i < _au1_count ){ 
# 907 ""
return (struct expr *)0 ;
}
else { 
# 910 ""
{ 
# 914 ""
struct ea _au0__V13 ;

# 910 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"too fewIrs for%n", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)_au0_n )),
# 910 ""
((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct expr *)0 ;
} }
return _au1_el ;
}
;

# 915 ""
static int accept_name ;
int need_sti (_au0_e , _au0_tbl )Pexpr _au0_e ;

# 916 ""
Ptable _au0_tbl ;
{ 
# 918 ""
if (_au0_e == 0 )return (int )0 ;
switch (_au0_e -> _node_base ){ 
# 920 ""
case 68 : 
# 921 ""
if (need_sti ( _au0_e -> _expr__O7.__C7_cond , _au0_tbl ) && (_au0_tbl == 0 ))return 1 ;
# 921 ""

# 922 ""
case 54 : 
# 923 ""
case 55 : 
# 924 ""
case 50 : 
# 925 ""
case 51 : 
# 926 ""
case 53 : 
# 927 ""
case 64 : 
# 928 ""
case 65 :
# 928 ""

# 929 ""
case 66 : 
# 930 ""
case 67 : 
# 931 ""
case 56 : 
# 932 ""
case 57 : 
# 933 ""
case 62 : 
# 934 ""
case 63 : 
# 935 ""
case 58 :
# 935 ""

# 936 ""
case 59 : 
# 937 ""
case 60 : 
# 938 ""
case 61 : 
# 939 ""
if (need_sti ( _au0_e -> _expr__O5.__C5_e1 , _au0_tbl ) && (_au0_tbl == 0 ))return
# 939 ""
1 ;
case 107 : 
# 941 ""
case 172 : 
# 942 ""
case 46 : 
# 943 ""
case 47 : 
# 944 ""
if (need_sti ( _au0_e -> _expr__O6.__C6_e2 , _au0_tbl ) &&
# 944 ""
(_au0_tbl == 0 ))return 1 ;
case 30 : 
# 946 ""
default : 
# 947 ""
return (int )0 ;
case 113 : 
# 949 ""
return need_sti ( _au0_e -> _expr__O5.__C5_e1 , _au0_tbl ) ;
case 112 : 
# 951 ""
{ 
# 952 ""
accept_name ++ ;
{ int _au3_i ;

# 953 ""
_au3_i = need_sti ( _au0_e -> _expr__O6.__C6_e2 , _au0_tbl ) ;
accept_name -- ;
return _au3_i ;
}
}

# 957 ""
case 85 : 
# 958 ""
if (accept_name && ((((struct name *)_au0_e ))-> _name_n_stclass == 31 ))return (int )0 ;
if ((((struct name *)_au0_e ))-> _name_n_stclass == 2 ){ 
# 960 ""
{ 
# 1018 ""
struct ea _au0__V14 ;

# 960 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"localN%n inIr for static", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au0_e )),
# 960 ""
((((struct ea *)(& _au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (int )0 ;
} }
if (_type_tconst ( _au0_e -> _expr__O4.__C4_tp ) ){ 
# 964 ""
if (vec_const || fct_const )return (int )0 ;
Neval = 0 ;
_expr_eval ( _au0_e ) ;
if (Neval == 0 )return (int )0 ;
}
return 1 ;
case 45 : 
# 971 ""
case 44 : 
# 972 ""
if (_au0_tbl ){ 
# 973 ""
need_sti ( _au0_e -> _expr__O5.__C5_e1 , _au0_tbl ) ;
need_sti ( _au0_e -> _expr__O6.__C6_e2 , _au0_tbl ) ;
}
else 
# 977 ""
if (_au0_e -> _expr__O4.__C4_tp -> _node_base == 110 ){ 
# 978 ""
if (_au0_e -> _expr__O5.__C5_e1 -> _node_base == 85 ){ 
# 979 ""
accept_name ++ ;
{ int _au4_i ;

# 980 ""
_au4_i = need_sti ( _au0_e -> _expr__O5.__C5_e1 , _au0_tbl ) ;
accept_name -- ;
return _au4_i ;
}
}
}

# 985 ""
return 1 ;
case 111 : 
# 987 ""
if (accept_name ){ 
# 988 ""
int _au3_x1 ;

# 990 ""
int _au3_x2 ;

# 988 ""
_au3_x1 = need_sti ( _au0_e -> _expr__O5.__C5_e1 , _au0_tbl ) ;
accept_name -- ;
_au3_x2 = need_sti ( _au0_e -> _expr__O6.__C6_e2 , _au0_tbl ) ;
accept_name ++ ;
return (_au3_x1 || _au3_x2 );
}
case 140 : 
# 995 ""
case 147 : 
# 996 ""
case 71 : 
# 997 ""
case 109 : 
# 998 ""
case 146 : 
# 999 ""
case 23 : 
# 1000 ""
case 184 :
# 1000 ""

# 1001 ""
if (_au0_tbl ){ 
# 1002 ""
need_sti ( _au0_e -> _expr__O5.__C5_e1 , _au0_tbl ) ;
need_sti ( _au0_e -> _expr__O6.__C6_e2 , _au0_tbl ) ;
}
case 168 : 
# 1006 ""
return 1 ;
case 82 : 
# 1008 ""
case 81 : 
# 1009 ""
case 84 : 
# 1010 ""
case 83 : 
# 1011 ""
if (_au0_tbl ){ 
# 1012 ""
char *_au3_p ;

# 1012 ""
_au3_p = (((char *)_new ( (long )((sizeof (char ))* (strlen ( (char *)_au0_e -> _expr__O5.__C5_string ) + 1 ))) ));
# 1012 ""

# 1013 ""
strcpy ( _au3_p , (char *)_au0_e -> _expr__O5.__C5_string ) ;
_au0_e -> _expr__O5.__C5_string = _au3_p ;
}
return (int )0 ;
}
}
;

# 1019 ""
Pname _name_dcl (_au0_this , _au0_tbl , _au0_scope )
# 641 ""
struct name *_au0_this ;

# 1019 ""
Ptable _au0_tbl ;

# 1019 ""
TOK _au0_scope ;
{ 
# 1021 ""
Pname _au1_nn ;
Ptype _au1_nnt ;
Pname _au1_odcl ;

# 1025 ""
Ptype _au1_tx ;

# 1022 ""
_au1_nnt = 0 ;
_au1_odcl = Cdcl ;
Cdcl = _au0_this ;
_au1_tx = _au0_this -> _expr__O4.__C4_tp ;
while (_au1_tx -> _node_base == 97 )_au1_tx = (((struct basetype *)_au1_tx ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
switch (_au0_this -> _node_base ){ 
# 1028 ""
case 123 : 
# 1029 ""
_au1_nn = _table_look ( _au0_tbl , _au0_this -> _expr__O5.__C5_string , (unsigned char )0 ) ;
# 1029 ""

# 1030 ""
_type_dcl ( _au0_this -> _expr__O4.__C4_tp , _au0_tbl ) ;
if (_au1_nn && (_au1_nn -> _name_lex_level == _au0_this -> _name_lex_level )){ 
# 1032 ""
if (_type_check ( _au0_this -> _expr__O4.__C4_tp , _au1_nn -> _expr__O4.__C4_tp , (unsigned char
# 1032 ""
)0 ) )
# 1033 ""
{ 
# 2006 ""
struct ea _au0__V15 ;

# 2006 ""
struct ea _au0__V16 ;

# 2006 ""
struct ea _au0__V17 ;

# 1033 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n declared as %t and %t", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 1033 ""
_au0__V15 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char *)_au1_nn -> _expr__O4.__C4_tp )), ((((struct
# 1033 ""
ea *)(& _au0__V16 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O4.__C4_tp )),
# 1033 ""
((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 ) ;
} else if (((_au1_nn -> _node_base == 85 )&& (cc -> _dcl_context_cot == 0 ))&& ((_au0_this -> _expr__O4.__C4_tp -> _node_base != 119 )|| (_au0_this ->
# 1034 ""
_expr__O4.__C4_tp -> _node_base != 121 )))
# 1036 ""
{ 
# 2006 ""
struct ea _au0__V18 ;

# 1036 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n declared as identifier and typedef", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 1036 ""
_au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} Cdcl = _au1_odcl ;
return (struct name *)0 ;
}
_au0_this -> _expr__O4.__C4_tp -> _node_permanent = 1 ;
_au1_nn = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _expr__O5.__C5_string ) ;
_au1_nn -> _node_base = 123 ;
_au1_nn -> _expr__O4.__C4_tp = _au0_this -> _expr__O4.__C4_tp ;
(_table_insert ( _au0_tbl , _au1_nn , (unsigned char )0 ) );
_name__dtor ( _au1_nn , 1) ;
Cdcl = _au1_odcl ;
return _au0_this ;
case 85 : 
# 1049 ""
switch (_au0_this -> _name_n_oper ){ 
# 1050 ""
case 47 : 
# 1051 ""
if (_au0_this -> _expr__O4.__C4_tp -> _node_base != 108 ){ 
# 1052 ""
{ 
# 2006 ""
struct
# 2006 ""
ea _au0__V19 ;

# 1052 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"~%s notF", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_string )), ((((struct
# 1052 ""
ea *)(& _au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _name_n_oper = 0 ;
} }
break ;
case 123 : 
# 1057 ""
if (_au0_this -> _expr__O4.__C4_tp -> _node_base != 108 )_au0_this -> _name_n_oper = 0 ;
break ;
}
break ;
default : 
# 1062 ""
errorFI_PC__ ( (int )'i' , (char *)"NX in N::dcl()") ;
}
if (_au0_this -> _name__O8.__C8_n_qualifier ){ 
# 1065 ""
Pname _au2_cn ;

# 1083 ""
Pclass _au2_cl ;

# 1065 ""
_au2_cn = _au0_this -> _name__O8.__C8_n_qualifier ;
switch (_au2_cn -> _node_base ){ 
# 1067 ""
case 123 : 
# 1068 ""
break ;
case 85 : 
# 1070 ""
_au2_cn = _table_look ( gtbl , _au2_cn -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au2_cn && (_au2_cn -> _node_base == 123 ))break ;
default : 
# 1073 ""
{ 
# 2006 ""
struct ea _au0__V20 ;

# 2006 ""
struct ea _au0__V21 ;

# 1073 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badQr%n for%n", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _name__O8.__C8_n_qualifier )), ((((struct
# 1073 ""
ea *)(& _au0__V20 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct
# 1073 ""
ea *)(& _au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
if (_au2_cn -> _expr__O4.__C4_tp -> _node_base != 119 ){ 
# 1078 ""
Cdcl = _au1_odcl ;
return (struct name *)0 ;
}
_au2_cn = (((struct basetype *)_au2_cn -> _expr__O4.__C4_tp ))-> _basetype_b_name ;
if (_au0_this -> _name_n_oper )_name_check_oper ( _au0_this , _au2_cn ) ;
_au2_cl = (((struct classdef *)_au2_cn -> _expr__O4.__C4_tp ));
if (_au2_cl == cc -> _dcl_context_cot ){ 
# 1085 ""
_au0_this -> _name__O8.__C8_n_qualifier = 0 ;
goto xdr ;
}
else if ((_au2_cl -> _type_defined & 3)== 0 ){ 
# 1089 ""
{ 
# 2006 ""
struct ea _au0__V22 ;

# 1089 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"C%nU", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)_au2_cn )), ((((struct ea *)(&
# 1089 ""
_au0__V22 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
else if (_au2_cl -> _classdef_c_body == 1 )
# 1094 ""
_classdef_dcl_print ( _au2_cl , (struct name *)0 ) ;
{ Ptable _au2_etbl ;
Pname _au2_x ;

# 1112 ""
int _au4_xx ;

# 1095 ""
_au2_etbl = _au2_cl -> _classdef_memtbl ;
_au2_x = _table_look ( _au2_etbl , _au0_this -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if ((_au2_x == 0 )|| (_au2_x -> _expr__O7.__C7_n_table != _au2_etbl )){ 
# 1098 ""
{ 
# 2006 ""
struct ea _au0__V23 ;

# 2006 ""
struct ea _au0__V24 ;

# 1098 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n is not aM of%n", (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1098 ""
_au0__V23 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)_au2_cn )), ((((struct ea *)(&
# 1098 ""
_au0__V24 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
if (_au0_this -> _expr__O4.__C4_tp -> _node_base == 108 ){ 
# 1103 ""
if (((friend_in_class == 0 )&& (_au0_this -> _name_n_sto != 18 ))&& ((((struct fct *)_au0_this ->
# 1103 ""
_expr__O4.__C4_tp ))-> _fct_body == 0 ))
# 1105 ""
{ 
# 1106 ""
{ 
# 2006 ""
struct ea _au0__V25 ;

# 1106 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"QdN%n inFD", (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char *)_au2_x )), ((((struct ea *)(&
# 1106 ""
_au0__V25 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
if ((((struct fct *)_au0_this -> _expr__O4.__C4_tp ))-> _fct_body == 0 ){ 
# 1111 ""
(((struct fct *)_au0_this -> _expr__O4.__C4_tp ))-> _fct_memof = _au2_cl ;
;
if (_au2_x -> _expr__O4.__C4_tp -> _node_base == 76 )
# 1114 ""
_au4_xx = (_gen_find ( ((struct gen *)_au2_x -> _expr__O4.__C4_tp ), ((struct fct *)_au0_this -> _expr__O4.__C4_tp ), (unsigned char
# 1114 ""
)0 ) == 0 );
else 
# 1116 ""
_au4_xx = _type_check ( _au2_x -> _expr__O4.__C4_tp , _au0_this -> _expr__O4.__C4_tp , (unsigned char )0 ) ;
if (_au4_xx ){ 
# 1118 ""
{ 
# 2006 ""
struct ea _au0__V26 ;

# 2006 ""
struct ea _au0__V27 ;

# 1118 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n is not aM of%n", (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1118 ""
_au0__V26 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char *)_au2_cn )), ((((struct ea *)(&
# 1118 ""
_au0__V27 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
}
}
else { 
# 1125 ""
if (_au2_x -> _name_n_stclass != 31 ){ 
# 1126 ""
{ 
# 2006 ""
struct ea _au0__V28 ;

# 1126 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"D of non staticCM %n", (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1126 ""
_au0__V28 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
if (_au0_this -> _name_n_sto ){ 
# 2006 ""
struct ea _au0__V29 ;

# 1130 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"staticCM declared%k", (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _name_n_sto )), ((((struct
# 1130 ""
ea *)(& _au0__V29 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_tbl = _au2_etbl ;
}
}
}

# 1134 ""
xdr :
# 1135 ""
if ((_au0_this -> _name_n_oper && (_au0_this -> _expr__O4.__C4_tp -> _node_base != 108 ))&& (_au0_this -> _name_n_sto != 76 ))
# 1137 ""
{ 
# 2006 ""
struct ea _au0__V30 ;

# 1137 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"operator%k not aF", (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _name_n_oper )), ((((struct
# 1137 ""
ea *)(& _au0__V30 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_this -> _name_n_stclass = _au0_this -> _name_n_sto ;
_au0_this -> _name_n_scope = _au0_scope ;
switch (_au0_this -> _name_n_sto ){ 
# 1141 ""
default : 
# 1142 ""
{ 
# 2006 ""
struct ea _au0__V31 ;

# 1142 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"unX %k", (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1142 ""
_name_n_sto )), ((((struct ea *)(& _au0__V31 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 18 : 
# 1144 ""
{ 
# 1145 ""
Pclass _au3_cl ;

# 1146 ""
struct name_list *_au0__Xthis__ctor_name_list ;

# 1145 ""
_au3_cl = cc -> _dcl_context_cot ;
switch (_au0_scope ){ 
# 1147 ""
case 0 : 
# 1148 ""
case 25 : 
# 1149 ""
break ;
default : 
# 1151 ""
{ 
# 2006 ""
struct ea _au0__V32 ;

# 2006 ""
struct ea _au0__V33 ;

# 1151 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"friend%n not inCD(%k)", (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1151 ""
_au0__V32 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_i = ((long )_au0_scope )), ((((struct ea *)(&
# 1151 ""
_au0__V33 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _node_base = 0 ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
switch (_au0_this -> _name_n_oper ){ 
# 1157 ""
case 0 : 
# 1158 ""
case 23 : 
# 1159 ""
case 9 : 
# 1160 ""
case 161 : 
# 1161 ""
case 162 :
# 1161 ""

# 1162 ""
case 97 : 
# 1163 ""
_au0_this -> _name_n_sto = 0 ;
break ;
default : 
# 1166 ""
_au0_this -> _name_n_sto = 76 ;
}
switch (_au1_tx -> _node_base ){ 
# 1169 ""
case 119 : 
# 1170 ""
_au1_nn = (((struct basetype *)_au1_tx ))-> _basetype_b_name ;
break ;
case 6 : 
# 1173 ""
_au1_nn = _au0_this ;
break ;
case 108 : 
# 1176 ""
( (cc ++ ), ((*cc )= (*(cc - 1 )))) ;
cc -> _dcl_context_not = 0 ;
cc -> _dcl_context_tot = 0 ;
cc -> _dcl_context_cot = 0 ;
friend_in_class ++ ;
_au0_this -> _name_n_sto = 0 ;
_au1_nn = _name_dcl ( _au0_this , gtbl , (unsigned char )14 ) ;
if (_au1_nn == 0 ){ 
# 1184 ""
Cdcl = _au1_odcl ;
return (struct name *)0 ;
}
friend_in_class -- ;
( (cc -- )) ;
if (_au1_nn -> _expr__O4.__C4_tp -> _node_base == 76 )_au1_nn = _gen_find ( ((struct gen *)_au1_nn -> _expr__O4.__C4_tp ), ((struct fct *)_au1_tx ), (unsigned char )1 )
# 1189 ""
;
break ;
default : 
# 1192 ""
{ 
# 2006 ""
struct ea _au0__V34 ;

# 2006 ""
struct ea _au0__V35 ;

# 1192 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badT%tof friend%n", (struct ea *)( ( (((struct ea *)(& _au0__V34 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O4.__C4_tp )), ((((struct
# 1192 ""
ea *)(& _au0__V34 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct
# 1192 ""
ea *)(& _au0__V35 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
_au1_nn -> _node_permanent = 1 ;
_au3_cl -> _classdef_friend_list = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list))) ),
# 1197 ""
( (_au0__Xthis__ctor_name_list -> _name_list_f = _au1_nn ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = _au3_cl -> _classdef_friend_list ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
# 1197 ""

# 1198 ""
Cdcl = _au1_odcl ;
return _au1_nn ;
}
case 76 : 
# 1202 ""
if (strict_opt )error ( (char *)"anachronism `overload' used") ;
_au0_this -> _name_n_sto = 0 ;
switch (_au0_this -> _expr__O4.__C4_tp -> _node_base ){ 
# 1205 ""
case 21 : 
# 1206 ""
_au0_this -> _node_base = 0 ;
Cdcl = _au1_odcl ;
return _au0_this ;
}
break ;
case 27 : 
# 1212 ""
if (_au0_this -> _expr__O4.__C4_tp -> _node_base == 108 ){ 
# 1213 ""
{ 
# 2006 ""
struct ea _au0__V36 ;

# 1213 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n: register (ignored)", (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 1213 ""
((((struct ea *)(& _au0__V36 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto ddd ;
} }
case 2 : 
# 1217 ""
switch (_au0_scope ){ 
# 1218 ""
case 0 : 
# 1219 ""
case 25 : 
# 1220 ""
case 14 : 
# 1221 ""
{ 
# 2006 ""
struct ea _au0__V37 ;
# 2006 ""

# 1221 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k not inF", (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _name_n_sto )), ((((struct
# 1221 ""
ea *)(& _au0__V37 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto ddd ;
} }
if (_au0_this -> _name_n_sto == 2 )_au0_this -> _name_n_sto = 0 ;
break ;
case 14 : 
# 1227 ""
switch (_au0_scope ){ 
# 1228 ""
case 136 : 
# 1229 ""
error ( (char *)"externA") ;
goto ddd ;
case 0 : 
# 1232 ""
case 25 : 
# 1233 ""
if (_au0_this -> _expr__O4.__C4_tp -> _node_base != 108 ){ 
# 2006 ""
struct ea _au0__V38 ;

# 1233 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"externM%n", (struct ea *)( ( (((struct ea *)(& _au0__V38 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1233 ""
_au0__V38 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} goto ddd ;
case 108 : 
# 1236 ""
{ 
# 1237 ""
Pname _au4_nn ;

# 1237 ""
_au4_nn = _table_look ( gtbl , _au0_this -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if ((_au4_nn && (_au0_this -> _expr__O4.__C4_tp -> _node_base != 108 ))&& _type_check ( _au0_this -> _expr__O4.__C4_tp , _au4_nn -> _expr__O4.__C4_tp , (unsigned char )0 )
# 1238 ""
)
# 1240 ""
{ 
# 1241 ""
{ 
# 2006 ""
struct ea _au0__V39 ;

# 2006 ""
struct ea _au0__V40 ;

# 2006 ""
struct ea _au0__V41 ;

# 1241 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of%n;Ts:%t and%t", (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1241 ""
_au0__V39 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_p = ((char *)_au4_nn -> _expr__O4.__C4_tp )), ((((struct
# 1241 ""
ea *)(& _au0__V40 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O4.__C4_tp )),
# 1241 ""
((((struct ea *)(& _au0__V41 ))))) ) , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
}
}
_au0_this -> _name_n_stclass = 31 ;
_au0_this -> _name_n_scope = 14 ;
break ;
case 31 : 
# 1251 ""
switch (_au0_scope ){ 
# 1252 ""
case 136 : 
# 1253 ""
{ 
# 2006 ""
struct ea _au0__V42 ;

# 1253 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"static used forA%n", (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1253 ""
_au0__V42 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto ddd ;
case 0 : 
# 1256 ""
case 25 : 
# 1257 ""
_au0_this -> _name_n_stclass = 31 ;
_au0_this -> _name_n_scope = _au0_scope ;
break ;
default : 
# 1261 ""
_au0_this -> _name_n_scope = 31 ;
} }
break ;
case 0 : 
# 1265 ""
ddd :
# 1266 ""
switch (_au0_scope ){ 
# 1267 ""
case 14 : 
# 1268 ""
_au0_this -> _name_n_scope = 14 ;
_au0_this -> _name_n_stclass = 31 ;
break ;
case 108 : 
# 1272 ""
if (_au0_this -> _expr__O4.__C4_tp -> _node_base == 108 ){ 
# 1273 ""
_au0_this -> _name_n_stclass = 31 ;
_au0_this -> _name_n_scope = 14 ;
}
else 
# 1277 ""
_au0_this -> _name_n_stclass = 2 ;
break ;
case 136 : 
# 1280 ""
_au0_this -> _name_n_stclass = 2 ;
break ;
case 0 : 
# 1283 ""
case 25 : 
# 1284 ""
_au0_this -> _name_n_stclass = 0 ;
break ;
}
} }
switch (_au1_tx -> _node_base ){ 
# 1289 ""
case 1 : 
# 1290 ""
{ Pbase _au3_b ;
Pname _au3_n ;

# 1290 ""
_au3_b = (((struct basetype *)_au0_this -> _expr__O4.__C4_tp ));
_au3_n = _table_insert ( _au0_tbl , _au0_this , (unsigned char )0 ) ;
_name_assign ( _au3_n ) ;
( (_au3_n -> _name_n_used ++ )) ;
{ char *_au3_s ;
int _au3_ll ;
char *_au3_s2 ;

# 1294 ""
_au3_s = (((char *)_au3_b -> _basetype_b_name ));
_au3_ll = strlen ( (char *)_au3_s ) ;
_au3_s2 = (((char *)_new ( (long )((sizeof (char ))* (_au3_ll + 1 ))) ));
strcpy ( _au3_s2 , (char *)_au3_s ) ;
_au3_b -> _basetype_b_name = (((struct name *)_au3_s2 ));
Cdcl = _au1_odcl ;
return _au0_this ;
}
}

# 1302 ""
case 6 : 
# 1303 ""
_au0_this -> _expr__O4.__C4_tp = _au1_tx ;
_au1_nn = dclass ( _au0_this , _au0_tbl ) ;
Cdcl = _au1_odcl ;
return _au1_nn ;
case 13 : 
# 1308 ""
_au0_this -> _expr__O4.__C4_tp = _au1_tx ;
_au1_nn = denum ( _au0_this , _au0_tbl ) ;
Cdcl = _au1_odcl ;
return _au1_nn ;
case 108 : 
# 1313 ""
_au0_this -> _expr__O4.__C4_tp = _au1_tx ;
_au1_nn = _name_dofct ( _au0_this , _au0_tbl , _au0_scope ) ;
if (_au1_nn == 0 ){ 
# 1316 ""
Cdcl = _au1_odcl ;
return (struct name *)0 ;
}
break ;
case 114 : 
# 1321 ""
switch (_au0_this -> _name_n_stclass ){ 
# 1322 ""
case 0 : 
# 1323 ""
case 25 : 
# 1324 ""
break ;
default : 
# 1326 ""
{ 
# 2006 ""
struct ea _au0__V43 ;

# 1326 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k field", (struct ea *)( ( (((struct ea *)(& _au0__V43 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _name_n_stclass )), ((((struct
# 1326 ""
ea *)(& _au0__V43 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _name_n_stclass = 0 ;
} }
if (((cc -> _dcl_context_not == 0 )|| (cc -> _dcl_context_cot -> _classdef_csu == 36 ))|| (cc -> _dcl_context_cot -> _classdef_csu == 167 )){ 
# 1330 ""
error (
# 1330 ""
(char *)(cc -> _dcl_context_not ? "field in union": "field not inC")) ;
_au0_this -> _expr__O4.__C4_tp -> _node_permanent = 1 ;
Cdcl = _au1_odcl ;
return _au0_this ;
}
if (_au0_this -> _expr__O5.__C5_string ){ 
# 1336 ""
_au1_nn = _table_insert ( _au0_tbl , _au0_this , (unsigned char )0 ) ;
_au0_this -> _expr__O7.__C7_n_table = _au1_nn -> _expr__O7.__C7_n_table ;
if (Nold ){ 
# 2006 ""
struct ea _au0__V44 ;

# 1338 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of field%n", (struct ea *)( ( (((struct ea *)(& _au0__V44 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1338 ""
_au0__V44 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_type_dcl ( _au0_this -> _expr__O4.__C4_tp , _au0_tbl ) ;
_name_field_align ( _au0_this ) ;
break ;
case 119 : 
# 1344 ""
{ Pclass _au3_cl ;

# 1344 ""
_au3_cl = (((struct classdef *)(((struct basetype *)_au1_tx ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
if (_au3_cl -> _classdef_lex_level > _au0_this -> _name_lex_level )
# 1346 ""
{ 
# 2006 ""
struct ea _au0__V45 ;

# 1346 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"C%t is not visible in this scope", (struct ea *)( ( (((struct ea *)(& _au0__V45 ))-> _ea__O1.__C1_p = ((char *)_au3_cl )), ((((struct ea *)(&
# 1346 ""
_au0__V45 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_cl -> _classdef_csu == 167 ){ 
# 1348 ""
if ((_au0_tbl == gtbl )&& (_au0_this -> _name_n_sto != 31 ))error ( (char *)"extern anonymous union (declare as static)") ;
# 1348 ""

# 1349 ""
{ char *_au4_p ;

# 1349 ""
_au4_p = _au3_cl -> _classdef_string ;
while ((*(_au4_p ++ ))!= 'C' );
{ int _au4_uindex ;

# 1351 ""
_au4_uindex = (((int )str_to_long ( (char *)_au4_p ) ));
(((struct basetype *)_au0_this -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _name_n_used = 1 ;
(((struct basetype *)_au0_this -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _name_n_assigned_to = 1 ;
{ Ptable _au4_mtbl ;
int _au4_i ;

# 1355 ""
int _au4_err_msg ;

# 1354 ""
_au4_mtbl = _au3_cl -> _classdef_memtbl ;
_au4_err_msg = 0 ;
{ Pname _au4_nn ;

# 1356 ""
_au4_nn = _table_get_mem ( _au4_mtbl , _au4_i = 1 ) ;

# 1356 ""
for(;_au4_nn ;_au4_nn = _table_get_mem ( _au4_mtbl , ++ _au4_i ) ) { 
# 1357 ""
if (_au4_nn -> _expr__O4.__C4_tp -> _node_base == 108 ){ 
# 1358 ""
{ 
# 2006 ""
struct
# 2006 ""
ea _au0__V46 ;

# 1358 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"FM%n for anonymous union", (struct ea *)( ( (((struct ea *)(& _au0__V46 ))-> _ea__O1.__C1_p = ((char *)_au4_nn )), ((((struct ea *)(&
# 1358 ""
_au0__V46 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
{ Ptable _au5_tb ;

# 1361 ""
_au5_tb = _au4_nn -> _expr__O7.__C7_n_table ;
_au4_nn -> _expr__O7.__C7_n_table = 0 ;
{ Pname _au5_n ;

# 1368 ""
Pclass _au5_tc ;

# 1363 ""
_au5_n = _table_insert ( _au0_tbl , _au4_nn , (unsigned char )0 ) ;
if (Nold ){ 
# 1365 ""
{ 
# 2006 ""
struct ea _au0__V47 ;

# 1365 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of%n (one in anonymous union)", (struct ea *)( ( (((struct ea *)(& _au0__V47 ))-> _ea__O1.__C1_p = ((char *)_au4_nn )), ((((struct ea *)(&
# 1365 ""
_au0__V47 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
;
if (_au5_tc = _au3_cl -> _classdef_in_class )
# 1370 ""
-- _au5_n -> _name_lex_level ;
if (_au5_tc && (_au5_tc -> _classdef_csu == 167 )){ 
# 1372 ""
if (_au5_n -> _name_n_anon ){ 
# 1373 ""
if (! _au4_err_msg )
# 1374 ""
errorFI_PC__ ( (int )'s' , (char
# 1374 ""
*)"anonymous unions nested deeper than 2 levels") ;
_au4_err_msg = 1 ;
}
_au5_n -> _name_n_anon = _au0_this -> _expr__O5.__C5_string ;
}
_au5_n -> _name_n_union = _au4_uindex ;
_au4_nn -> _expr__O7.__C7_n_table = _au5_tb ;
}
}
}
}
}
}
}
}

# 1383 ""
if (_au3_cl -> _classdef_c_abstract ){ 
# 2006 ""
struct ea _au0__V48 ;

# 1383 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"D ofO of abstractC%t", (struct ea *)( ( (((struct ea *)(& _au0__V48 ))-> _ea__O1.__C1_p = ((char *)_au3_cl )), ((((struct ea *)(&
# 1383 ""
_au0__V48 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} goto cde ;
}
case 38 : 
# 1387 ""
if (_au0_this -> _name_n_scope != 136 ){ 
# 1388 ""
{ 
# 2006 ""
struct ea _au0__V49 ;

# 2006 ""
struct ea _au0__V50 ;

# 1388 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badBT:%k%n", (struct ea *)( ( (((struct ea *)(& _au0__V49 ))-> _ea__O1.__C1_i = ((long )_au1_tx -> _node_base )), ((((struct
# 1388 ""
ea *)(& _au0__V49 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V50 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct
# 1388 ""
ea *)(& _au0__V50 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
break ;
case 125 : 
# 1394 ""
case 110 : 
# 1395 ""
case 158 : 
# 1396 ""
_type_dcl ( _au0_this -> _expr__O4.__C4_tp , _au0_tbl ) ;
default : 
# 1398 ""
cde :
# 1399 ""
_au1_nn = _table_insert ( _au0_tbl , _au0_this , (unsigned char )0 ) ;
_au0_this -> _expr__O7.__C7_n_table = _au1_nn -> _expr__O7.__C7_n_table ;
if (Nold ){ 
# 1402 ""
if (_au1_nn -> _expr__O4.__C4_tp -> _node_base == 141 )goto zzz ;
if (_type_check ( _au0_this -> _expr__O4.__C4_tp , _au1_nn -> _expr__O4.__C4_tp , (unsigned char )0 ) ){ 
# 1404 ""
{ 
# 2006 ""
struct ea _au0__V51 ;

# 2006 ""
struct ea _au0__V52 ;

# 2006 ""
struct ea _au0__V53 ;

# 1404 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of%n;Ts:%t and%t", (struct ea *)( ( (((struct ea *)(& _au0__V51 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1404 ""
_au0__V51 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V52 ))-> _ea__O1.__C1_p = ((char *)_au1_nn -> _expr__O4.__C4_tp )), ((((struct
# 1404 ""
ea *)(& _au0__V52 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V53 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O4.__C4_tp )),
# 1404 ""
((((struct ea *)(& _au0__V53 ))))) ) , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
if (_au0_this -> _name_n_sto && (_au0_this -> _name_n_sto != _au1_nn -> _name_n_scope )){ 
# 1409 ""
if ((_au0_this -> _name_n_sto == 14 )&& (_au1_nn -> _name_n_scope ==
# 1409 ""
31 )){ 
# 1410 ""
{ 
# 2006 ""
struct ea _au0__V54 ;

# 1410 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n declared extern after being declared static", (struct ea *)( ( (((struct ea *)(& _au0__V54 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 1410 ""
((((struct ea *)(& _au0__V54 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto ext_fudge ;
} }
else 
# 1414 ""
{ 
# 2006 ""
struct ea _au0__V55 ;

# 2006 ""
struct ea _au0__V56 ;

# 2006 ""
struct ea _au0__V57 ;

# 1414 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n declared as both%k and%k", (struct ea *)( ( (((struct ea *)(& _au0__V55 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1414 ""
_au0__V55 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V56 ))-> _ea__O1.__C1_i = ((long )_au0_this -> _name_n_sto )), ((((struct
# 1414 ""
ea *)(& _au0__V56 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V57 ))-> _ea__O1.__C1_i = ((long )(_au1_nn -> _name_n_sto ?
# 1414 ""
(((unsigned int )_au1_nn -> _name_n_sto )): (((unsigned int )((_au0_scope == 108 )? 2 : 14 )))))), ((((struct ea *)(& _au0__V57 ))))) )
# 1414 ""
, (struct ea *)ea0 ) ;
} }
else if ((_au1_nn -> _name_n_scope == 31 )&& (_au0_this -> _name_n_scope == 14 )){ 
# 1417 ""
{ 
# 2006 ""
struct ea _au0__V58 ;

# 1417 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"static%n followed by definition", (struct ea *)( ( (((struct ea *)(& _au0__V58 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 1417 ""
((((struct ea *)(& _au0__V58 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
ext_fudge :
# 1419 ""
if (_au0_this -> _expr__O6.__C6_n_initializer ){ 
# 1420 ""
_au0_this -> _expr__O6.__C6_n_initializer = 0 ;
}
_au0_this -> _name_n_sto = 14 ;
} }
else if ((_au1_nn -> _name_n_sto == 31 )&& (_au0_this -> _name_n_sto == 31 ))
# 1425 ""
{ 
# 2006 ""
struct ea _au0__V59 ;

# 1425 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"static%n declared twice", (struct ea *)( ( (((struct ea *)(& _au0__V59 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1425 ""
_au0__V59 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 1427 ""
if ((((_au0_this -> _name_n_sto == 0 )&& (_au1_nn -> _name_n_sto == 14 ))&& _au0_this -> _expr__O6.__C6_n_initializer )&& _type_tconst ( _au0_this ->
# 1427 ""
_expr__O4.__C4_tp ) )
# 1431 ""
_au0_this -> _name_n_sto = 14 ;
_au0_this -> _name_n_scope = _au1_nn -> _name_n_scope ;
switch (_au0_scope ){ 
# 1434 ""
case 108 : 
# 1435 ""
if (_au0_this -> _name_n_sto != 14 ){ 
# 1436 ""
{ 
# 2006 ""
struct ea _au0__V60 ;

# 1436 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of%n", (struct ea *)( ( (((struct ea *)(& _au0__V60 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1436 ""
_au0__V60 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
break ;
case 136 : 
# 1442 ""
{ 
# 2006 ""
struct ea _au0__V61 ;

# 1442 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoAs%n", (struct ea *)( ( (((struct ea *)(& _au0__V61 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1442 ""
_au0__V61 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
case 0 : 
# 1446 ""
case 25 : 
# 1447 ""
{ 
# 2006 ""
struct ea _au0__V62 ;

# 1447 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs ofM%n", (struct ea *)( ( (((struct ea *)(& _au0__V62 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1447 ""
_au0__V62 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
case 14 : 
# 1451 ""
if ((_au0_this -> _name_n_sto == 0 )&& (_au1_nn -> _name_n_sto == 0 )){ 
# 1452 ""
{ 
# 2006 ""
struct ea _au0__V63 ;

# 1452 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two definitions of%n", (struct ea *)( ( (((struct ea *)(& _au0__V63 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1452 ""
_au0__V63 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
Cdcl = _au1_odcl ;
return (struct name *)0 ;
} }
} } }
}
_au0_this -> _name_n_scope = _au1_nn -> _name_n_scope ;
if (_au0_this -> _expr__O6.__C6_n_initializer ){ 
# 1460 ""
if (_au1_nn -> _expr__O6.__C6_n_initializer || _au1_nn -> _name_n_val ){ 
# 2006 ""
struct ea _au0__V64 ;

# 1460 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoIrs for%n", (struct ea *)( ( (((struct ea *)(& _au0__V64 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1460 ""
_au0__V64 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_nn -> _expr__O6.__C6_n_initializer = _au0_this -> _expr__O6.__C6_n_initializer ;
}
if (_au0_this -> _expr__O4.__C4_tp -> _node_base == 110 ){ 
# 1464 ""
Ptype _au4_ntp ;

# 1464 ""
_au4_ntp = _au1_nn -> _expr__O4.__C4_tp ;
while (_au4_ntp -> _node_base == 97 )_au4_ntp = (((struct basetype *)_au4_ntp ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if ((((struct vec *)_au4_ntp ))-> _vec_dim == 0 )(((struct vec *)_au4_ntp ))-> _vec_dim = (((struct vec *)_au0_this -> _expr__O4.__C4_tp ))-> _vec_dim ;
if ((((struct vec *)_au4_ntp ))-> _vec_size ){ 
# 1468 ""
if ((((struct vec *)_au0_this -> _expr__O4.__C4_tp ))-> _vec_size && ((((struct vec *)_au4_ntp ))-> _vec_size != (((struct vec *)_au0_this ->
# 1468 ""
_expr__O4.__C4_tp ))-> _vec_size ))
# 1470 ""
{ 
# 2006 ""
struct ea _au0__V65 ;

# 2006 ""
struct ea _au0__V66 ;

# 2006 ""
struct ea _au0__V67 ;

# 1470 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad array size for%n: %d %dX", (struct ea *)( ( (((struct ea *)(& _au0__V65 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1470 ""
_au0__V65 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V66 ))-> _ea__O1.__C1_i = ((long )(((struct vec *)_au0_this -> _expr__O4.__C4_tp ))->
# 1470 ""
_vec_size )), ((((struct ea *)(& _au0__V66 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V67 ))-> _ea__O1.__C1_i = ((long
# 1470 ""
)(((struct vec *)_au4_ntp ))-> _vec_size )), ((((struct ea *)(& _au0__V67 ))))) ) , (struct ea *)ea0 ) ;
} }
else 
# 1473 ""
(((struct vec *)_au4_ntp ))-> _vec_size = (((struct vec *)_au0_this -> _expr__O4.__C4_tp ))-> _vec_size ;
}
}
else { 
# 1477 ""
if ((((((_au0_scope != 136 )&& (_au0_this -> _name_n_sto != 14 ))&& (! (((_au0_scope == 0 )|| (_au0_scope == 25 ))&& (_au0_this ->
# 1477 ""
_name_n_sto == 31 ))))&& (_au0_this -> _expr__O6.__C6_n_initializer == 0 ))&& (_au0_this -> _expr__O4.__C4_tp -> _node_base == 110 ))&& ((((struct vec *)_au0_this -> _expr__O4.__C4_tp ))-> _vec_size == 0 ))
# 1483 ""
{
# 1483 ""

# 2006 ""
struct ea _au0__V68 ;

# 1483 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _name_where , (char *)"dimension missing for array%n", (struct ea *)( ( (((struct ea *)(& _au0__V68 ))-> _ea__O1.__C1_p = ((char
# 1483 ""
*)_au0_this )), ((((struct ea *)(& _au0__V68 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (((((_au0_scope == 14 )&& (_au0_this -> _name_n_sto == 0 ))&& _type_tconst ( _au0_this -> _expr__O4.__C4_tp ) )&& (vec_const == 0 ))&& (fct_const ==
# 1484 ""
0 ))
# 1489 ""
_au1_nn -> _name_n_sto = (_au0_this -> _name_n_sto = 31 );
}
zzz :
# 1492 ""
if (_au0_this -> _node_base != 123 ){ 
# 1493 ""
Ptype _au3_t ;

# 1493 ""
_au3_t = _au1_nn -> _expr__O4.__C4_tp ;
if (_au3_t -> _node_base == 97 ){ 
# 1495 ""
Ptype _au4_tt ;

# 1495 ""
_au4_tt = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au4_tt -> _node_base == 108 )_au1_nn -> _expr__O4.__C4_tp = (_au3_t = _au4_tt );
}
switch (_au3_t -> _node_base ){ 
# 1499 ""
case 108 : 
# 1500 ""
case 76 : 
# 1501 ""
break ;
default : 
# 1503 ""
fake_sizeof = 1 ;
switch (_au1_nn -> _name_n_stclass ){ 
# 1505 ""
default : 
# 1506 ""
if (_au1_nn -> _name_n_scope != 136 ){ 
# 1507 ""
int _au6_x ;
int _au6_y ;

# 1507 ""
_au6_x = _type_align ( _au3_t ) ;
_au6_y = _type_tsizeof ( _au3_t ) ;
if (max_align < _au6_x )max_align = _au6_x ;
while (0 < bit_offset ){ 
# 1511 ""
byte_offset ++ ;
bit_offset -= BI_IN_BYTE ;
}
bit_offset = 0 ;
if (byte_offset && (1 < _au6_x ))byte_offset = ((((byte_offset - 1 )/ _au6_x )* _au6_x )+ _au6_x );
_au1_nn -> _name_n_offset = byte_offset ;
byte_offset += _au6_y ;
}
break ;
case 31 : 
# 1521 ""
if (((_au0_this -> _name_n_sto != 14 )&& _au1_nn -> _name_n_scope )&& (_au1_nn -> _name_n_scope != 25 ))
# 1524 ""
_type_tsizeof ( _au3_t ) ;
}
fake_sizeof = 0 ;
}
}
{ Ptype _au3_t ;
int _au3_const_old ;
bit _au3_vec_seen ;
Pexpr _au3_init ;

# 1804 ""
extern int ref_initializer ;

# 1529 ""
_au3_t = _au1_nn -> _expr__O4.__C4_tp ;
_au3_const_old = const_save ;
_au3_vec_seen = 0 ;
_au3_init = _au0_this -> _expr__O6.__C6_n_initializer ;
lll :
# 1534 ""
switch (_au3_t -> _node_base ){ 
# 1535 ""
case 119 : 
# 1536 ""
{ Pname _au5_cn ;
Pclass _au5_cl ;
Pname _au5_ctor ;
Pname _au5_dtor ;
int _au5_stct ;

# 1536 ""
_au5_cn = (((struct basetype *)_au3_t ))-> _basetype_b_name ;
_au5_cl = (((struct classdef *)_au5_cn -> _expr__O4.__C4_tp ));
_au5_ctor = ( _au5_cl -> _classdef_c_ctor ) ;
_au5_dtor = ( _au5_cl -> _classdef_c_dtor ) ;
_au5_stct = 0 ;
if (_au5_dtor ){ 
# 1542 ""
Pstmt _au6_dls ;
if (_au5_dtor -> _name_n_scope != 25 ){ 
# 1544 ""
switch (_au1_nn -> _name_n_scope ){ 
# 1545 ""
case 136 : 
# 1546 ""
case 0 : 
# 1547 ""
case 25 : 
# 1548 ""
break
# 1548 ""
;
default : 
# 1550 ""
check_visibility ( _au5_dtor , (struct name *)0 , _au5_cl , _au0_tbl , cc -> _dcl_context_nof ) ;
}
}
switch (_au1_nn -> _name_n_scope ){ 
# 1554 ""
case 0 : 
# 1555 ""
case 25 : 
# 1556 ""
if (_au0_this -> _name_n_stclass == 31 ){ 
# 1557 ""
Pclass _au8_cl ;

# 1557 ""
_au8_cl = (((struct classdef *)_au1_nn -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ));
if (_au8_cl -> _type_defined & 01 )goto dtdt ;
}
break ;
case 14 : 
# 1562 ""
if (_au0_this -> _name_n_sto == 14 )break ;
case 31 : 
# 1564 ""
{ Pexpr _au8_c ;
extern Pexpr cdvec ();
dtdt :
# 1567 ""
if (_au1_nn -> _name_lex_level && (_au1_nn -> _name_n_sto == 31 ))
# 1569 ""
{ 
# 1570 ""
if (_au5_ctor == 0 )
# 1571 ""
{ 
# 2006 ""
struct ea _au0__V69 ;

# 2006 ""
struct ea _au0__V70 ;

# 2006 ""
struct ea _au0__V71 ;

# 2006 ""
struct ea _au0__V72 ;

# 1571 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"local static%n has%n but noK(add%n::%n())", (struct ea *)( ( (((struct ea *)(& _au0__V69 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )),
# 1571 ""
((((struct ea *)(& _au0__V69 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V70 ))-> _ea__O1.__C1_p = ((char *)_au5_dtor )),
# 1571 ""
((((struct ea *)(& _au0__V70 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V71 ))-> _ea__O1.__C1_p = ((char *)_au5_cn )),
# 1571 ""
((((struct ea *)(& _au0__V71 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V72 ))-> _ea__O1.__C1_p = ((char *)_au5_cn )),
# 1571 ""
((((struct ea *)(& _au0__V72 ))))) ) ) ;
} goto stat_init ;
}
{ Ptable _au8_otbl ;

# 1575 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1574 ""
_au8_otbl = _au0_tbl ;
if (std_tbl == 0 )std_tbl = (struct table *)_table__ctor ( (struct table *)0 , (short )8 , gtbl , (struct name *)0 ) ;
_au0_tbl = std_tbl ;
if (_au3_vec_seen )
# 1578 ""
_au8_c = cdvec ( vec_del_fct , (struct expr *)_au1_nn , _au5_cl , _au5_dtor , (int )0 , zero ) ;
else 
# 1580 ""
_au8_c = call_dtor ( (struct expr *)_au1_nn , (struct expr *)_au5_dtor , (struct expr *)0 , 45 , one ) ;
_au8_c -> _expr__O4.__C4_tp = (struct type *)any_type ;
_au6_dls = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1582 ""
((unsigned char )72 ), _au1_nn -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au8_c ), ((_au0__Xthis__ctor_estmt )))
# 1582 ""
) ) ;
if (st_dlist )_au6_dls -> _stmt_s_list = st_dlist ;
st_dlist = _au6_dls ;
_au0_tbl = _au8_otbl ;
}
}
}
}

# 1589 ""
stat_init :
# 1590 ""
if (_au5_ctor ){ 
# 1591 ""
Pexpr _au6_oo ;

# 1591 ""
_au6_oo = (struct expr *)_au1_nn ;
{ int _au6_vi ;

# 1592 ""
_au6_vi = _au3_vec_seen ;

# 1592 ""
for(;_au6_vi ;_au6_vi -- ) _au6_oo = _expr_contents ( _au6_oo ) ;
{ int _au6_sti ;

# 1593 ""
_au6_sti = 0 ;
switch (_au1_nn -> _name_n_scope ){ 
# 1595 ""
case 14 : 
# 1596 ""
if ((_au3_init == 0 )&& (_au0_this -> _name_n_sto == 14 ))goto ggg ;
case 31 : 
# 1598 ""
if (_au0_tbl == gtbl )
# 1599 ""
_au6_sti = 1 ;
else 
# 1601 ""
_au5_stct = 1 ;
default : 
# 1603 ""
if (_au3_vec_seen && _au3_init ){ 
# 1604 ""
if (1 < _au3_vec_seen ){ 
# 1605 ""
if (_au3_init -> _node_base == 124 )
# 1606 ""
{ 
# 2006 ""
struct ea _au0__V73 ;
# 2006 ""
struct ea _au0__V74 ;

# 1606 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIr forO ofC %t withK%n", (struct ea *)( ( (((struct ea *)(& _au0__V73 ))-> _ea__O1.__C1_p = ((char *)_au5_cl )), ((((struct ea *)(&
# 1606 ""
_au0__V73 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V74 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1606 ""
_au0__V74 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1608 ""
{ 
# 2006 ""
struct ea _au0__V75 ;

# 2006 ""
struct ea _au0__V76 ;

# 1608 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"Ir for multi-dimensional array ofOsofC %t withK%n", (struct ea *)( ( (((struct ea *)(& _au0__V75 ))-> _ea__O1.__C1_p = ((char *)_au5_cl )),
# 1608 ""
((((struct ea *)(& _au0__V75 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V76 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 1608 ""
((((struct ea *)(& _au0__V76 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else { 
# 1611 ""
if (_au6_sti ){ 
# 1612 ""
if (sti_tbl == 0 )sti_tbl = (struct table *)_table__ctor ( (struct table *)0 , (short )8 ,
# 1612 ""
gtbl , (struct name *)0 ) ;
const_save = 1 ;
(co_array_init ( _au1_nn , sti_tbl ) );
const_save = 0 ;
_au0_this -> _expr__O6.__C6_n_initializer = (_au3_init = 0 );
}
else 
# 1619 ""
_au0_this -> _expr__O6.__C6_n_initializer = (_au3_init = co_array_init ( _au1_nn , _au0_tbl ) );
}
goto ggg ;
}
break ;
case 25 : 
# 1625 ""
case 0 : 
# 1626 ""
if (_au0_this -> _name_n_stclass == 31 ){ 
# 1627 ""
Pclass _au8_cl ;

# 1627 ""
_au8_cl = (((struct classdef *)_au1_nn -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ));
if (_au8_cl -> _type_defined & 01 ){ 
# 1629 ""
_au6_sti = 1 ;
break ;
}
}
case 136 : 
# 1634 ""
goto ggg ;
}
const_save = 1 ;
_name_assign ( _au1_nn ) ;
{ Ptable _au6_otbl ;

# 1694 ""
Pname _au6_c ;

# 1695 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1638 ""
_au6_otbl = _au0_tbl ;
if (_au6_sti ){ 
# 1640 ""
if (sti_tbl == 0 )sti_tbl = (struct table *)_table__ctor ( (struct table *)0 , (short )8 , gtbl , (struct name *)0 )
# 1640 ""
;
_au0_tbl = sti_tbl ;
if (_au0_this -> _name_n_sto == 14 )_au1_nn -> _name_n_sto = (_au0_this -> _name_n_sto = 0 );
}
if (_au3_init ){ 
# 1645 ""
if (_au3_init -> _node_base == 157 ){ 
# 1646 ""
switch (_au3_init -> _expr__O7.__C7_tp2 -> _node_base ){ 
# 1647 ""
case 6 : 
# 1648 ""
if ((((struct
# 1648 ""
classdef *)_au3_init -> _expr__O7.__C7_tp2 ))!= _au5_cl )goto inin ;
break ;
default : 
# 1651 ""
{ Pname _au9_n2 ;

# 1651 ""
_au9_n2 = _type_is_cl_obj ( _au3_init -> _expr__O7.__C7_tp2 ) ;
if ((_au9_n2 == 0 )|| ((((struct classdef *)_au9_n2 -> _expr__O4.__C4_tp ))!= _au5_cl ))goto inin ;
}
}

# 1654 ""
{ Pexpr _au8_ee ;

# 1654 ""
_au8_ee = _au3_init -> _expr__O5.__C5_e1 ;
if (_au8_ee && (_au3_vec_seen == 0 ))
# 1656 ""
switch (_au8_ee -> _node_base ){ 
# 1657 ""
case 109 : 
# 1658 ""
_au3_init = _au8_ee ;
goto inin ;
case 140 : 
# 1661 ""
if ((_au8_ee -> _expr__O5.__C5_e1 -> _node_base == 109 )&& (_au8_ee -> _expr__O6.__C6_e2 == 0 ))
# 1662 ""
{ 
# 1663 ""
_au3_init = _au8_ee -> _expr__O5.__C5_e1 ;
goto inin ;
}
}
_au3_init -> _expr__O6.__C6_e2 = _au6_oo ;
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
if (_au3_init -> _node_base == 147 )
# 1670 ""
switch (_au3_init -> _expr__O7.__C7_tp2 -> _node_base ){ 
# 1671 ""
case 6 : 
# 1672 ""
if ((((struct classdef *)_au3_init -> _expr__O7.__C7_tp2 ))!= _au5_cl )goto
# 1672 ""
inin ;
break ;
default : 
# 1675 ""
{ Pname _au9_n2 ;

# 1675 ""
_au9_n2 = _type_is_cl_obj ( _au3_init -> _expr__O7.__C7_tp2 ) ;
if ((_au9_n2 == 0 )|| ((((struct classdef *)_au9_n2 -> _expr__O4.__C4_tp ))!= _au5_cl ))goto inin ;
}
}
}
}
else 
# 1679 ""
{ 
# 1680 ""
inin :
# 1681 ""
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
if ((_au3_init -> _node_base == 147 )&& (_type_check ( _au1_nn -> _expr__O4.__C4_tp , _au3_init -> _expr__O4.__C4_tp , (unsigned char )0 ) == 0 ))
# 1684 ""
(replace_temp (
# 1684 ""
_au3_init , _expr_address ( (struct expr *)_au1_nn ) ) );
else 
# 1686 ""
_au3_init = class_init ( (struct expr *)_au1_nn , _au1_nn -> _expr__O4.__C4_tp , _au3_init , _au0_tbl ) ;
}
}
else if (_au3_vec_seen == 0 ){ 
# 1690 ""
_au3_init = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr =
# 1690 ""
(struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )157 ), ((struct expr *)0 ), (struct expr *)0 ) )) , (
# 1690 ""
(_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au5_cl )), ((_au0__Xthis__ctor_texpr ))) ) ) ;
_au3_init -> _expr__O6.__C6_e2 = _au6_oo ;
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
}
;
if (_au3_vec_seen ){ 
# 1696 ""
_au6_c = _classdef_has_ictor ( _au5_cl ) ;
if (_au6_c == 0 )
# 1698 ""
{ 
# 2006 ""
struct ea _au0__V77 ;

# 1698 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"array ofC%n that does not have aK taking noAs", (struct ea *)( ( (((struct ea *)(& _au0__V77 ))-> _ea__O1.__C1_p = ((char *)_au5_cn )), ((((struct ea *)(&
# 1698 ""
_au0__V77 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if ((((struct fct *)_au6_c -> _expr__O4.__C4_tp ))-> _fct_nargs )
# 1700 ""
{ 
# 2006 ""
struct ea _au0__V78 ;

# 1700 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"defaultAs forK for array ofC%n", (struct ea *)( ( (((struct ea *)(& _au0__V78 ))-> _ea__O1.__C1_p = ((char *)_au5_cn )),
# 1700 ""
((((struct ea *)(& _au0__V78 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au5_stct ){ 
# 1703 ""
if ((_au0_tbl != gtbl )&& (_au1_nn -> _name_n_sto == 14 )){ 
# 1704 ""
{ 
# 2006 ""
struct ea _au0__V79 ;

# 1704 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _name_where , (char *)"Id local extern%n", (struct ea *)( ( (((struct ea *)(& _au0__V79 ))-> _ea__O1.__C1_p = ((char
# 1704 ""
*)_au0_this )), ((((struct ea *)(& _au0__V79 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au3_init = 0 ;
} }
else if (_au3_vec_seen == 0 )
# 1708 ""
_au3_init -> _node_base = 186 ;
else 
# 1710 ""
{ 
# 2006 ""
struct ea _au0__V80 ;

# 1710 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"local static vector ofC%n withK", (struct ea *)( ( (((struct ea *)(& _au0__V80 ))-> _ea__O1.__C1_p = ((char *)_au5_cn )),
# 1710 ""
((((struct ea *)(& _au0__V80 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au6_sti ){ 
# 1713 ""
if (_au3_vec_seen ){ 
# 1714 ""
extern Pexpr cdvec ();
_au3_init = cdvec ( vec_new_fct , (struct expr *)_au1_nn , _au5_cl , _au6_c , -1, (struct expr *)0 ) ;
_au3_init -> _expr__O4.__C4_tp = (struct type *)any_type ;
}
else { 
# 1719 ""
switch (_au3_init -> _node_base ){ 
# 1720 ""
case 111 : 
# 1721 ""
if (_au3_init -> _expr__O5.__C5_e1 -> _node_base == 146 ){ 
# 1722 ""
Pname _au10_fn ;

# 1722 ""
_au10_fn = _au3_init -> _expr__O5.__C5_e1 -> _expr__O7.__C7_fct_name ;
if ((_au10_fn == 0 )|| (_au10_fn -> _name_n_oper != 161 ))goto as ;
_au3_init = _au3_init -> _expr__O5.__C5_e1 ;
break ;
}
goto as ;
case 147 : 
# 1729 ""
_au3_init = _au3_init -> _expr__O5.__C5_e1 ;
if (_au3_init -> _expr__O4.__C4_tp == 0 )_au3_init -> _expr__O4.__C4_tp = (struct type *)any_type ;
break ;
case 70 : 
# 1733 ""
if (_au3_init -> _expr__O5.__C5_e1 == (struct expr *)_au1_nn )break ;
as :
# 1735 ""
default : 
# 1736 ""
_au3_init = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au1_nn , _au3_init ) ;
# 1736 ""
}
}

# 1739 ""
{ Pstmt _au7_ist ;

# 1740 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1739 ""
_au7_ist = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1739 ""
((unsigned char )72 ), _au1_nn -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au3_init ), ((_au0__Xthis__ctor_estmt )))
# 1739 ""
) ) ;
if (st_ilist == 0 )
# 1741 ""
st_ilist = _au7_ist ;
else 
# 1743 ""
itail -> _stmt_s_list = _au7_ist ;
itail = _au7_ist ;
_au3_init = 0 ;
}
}

# 1747 ""
_au1_nn -> _expr__O6.__C6_n_initializer = (_au0_this -> _expr__O6.__C6_n_initializer = _au3_init );
const_save = _au3_const_old ;
_au0_tbl = _au6_otbl ;
}
}
}
}
else 
# 1751 ""
if (_au3_init == 0 )
# 1752 ""
goto str ;
else if (( (((unsigned char )((_au5_cl -> _classdef_csu == 6 )? (((unsigned int )0 )): (((unsigned int )_au5_cl ->
# 1753 ""
_classdef_csu )))))) && (_au5_cl -> _classdef_csu != 167 ))
# 1755 ""
{ 
# 1756 ""
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
if ((_type_check ( _au1_nn -> _expr__O4.__C4_tp , _au3_init -> _expr__O4.__C4_tp , (unsigned char )0 ) == 0 )&& (_au3_init -> _node_base == 147 ))
# 1759 ""
(replace_temp (
# 1759 ""
_au3_init , _expr_address ( (struct expr *)_au1_nn ) ) );
else { 
# 1761 ""
if (((ansi_opt == 0 )&& (_au3_init -> _node_base == 124 ))&& (_au5_cl -> _classdef_csu == 36 ))
# 1764 ""
errorFI_PC__ ( (int )'s' , (char
# 1764 ""
*)"initialization of union withIL") ;
goto str ;
}
}
else if (_au3_init -> _node_base == 124 ){ 
# 1769 ""
{ 
# 2006 ""
struct ea _au0__V81 ;

# 1769 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannotI%nWIrL", (struct ea *)( ( (((struct ea *)(& _au0__V81 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 1769 ""
_au0__V81 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else { 
# 1772 ""
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
if (_type_check ( _au1_nn -> _expr__O4.__C4_tp , _au3_init -> _expr__O4.__C4_tp , (unsigned char )0 ) == 0 ){ 
# 1774 ""
if (_au3_init -> _node_base ==
# 1774 ""
147 )
# 1775 ""
(replace_temp ( _au3_init , _expr_address ( (struct expr *)_au1_nn ) ) );
else 
# 1777 ""
goto str ;
}
goto str ;
}
break ;
}
case 110 : 
# 1784 ""
_au3_t = (((struct vec *)_au3_t ))-> _pvtyp_typ ;
_au3_vec_seen ++ ;
goto lll ;
case 97 : 
# 1788 ""
if ((_au3_init == 0 )&& (((struct basetype *)_au3_t ))-> _basetype_b_const ){ 
# 1789 ""
switch (_au0_this -> _name_n_scope ){ 
# 1790 ""
case 136 : 
# 1791 ""
case
# 1791 ""
0 : 
# 1792 ""
case 25 : 
# 1793 ""
break ;
default : 
# 1795 ""
if ((_au0_this -> _name_n_sto != 14 )&& (_type_is_cl_obj ( _au3_t ) == 0 )){ 
# 2006 ""
struct ea _au0__V82 ;

# 1795 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"uninitialized const%n", (struct ea *)( ( (((struct ea *)(& _au0__V82 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1795 ""
_au0__V82 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
_au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto lll ;
case 158 : 
# 1801 ""
if (_au3_init ){ 
# 1802 ""
if (_au1_nn -> _name_n_scope == 136 )break ;
if ((((struct ptr *)_au1_nn -> _expr__O4.__C4_tp ))-> _ptr_memof ){ 
# 2006 ""
struct ea _au0__V83 ;

# 2006 ""
struct ea _au0__V84 ;

# 1803 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"R toCM%n ofT%t illegal", (struct ea *)( ( (((struct ea *)(& _au0__V83 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 1803 ""
_au0__V83 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V84 ))-> _ea__O1.__C1_p = ((char *)_au1_nn -> _expr__O4.__C4_tp )), ((((struct
# 1803 ""
ea *)(& _au0__V84 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} ;
ref_initializer ++ ;
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
ref_initializer -- ;
if (((_au0_this -> _name_n_sto == 31 )&& (_expr_lval ( _au3_init , (unsigned char )0 ) == 0 ))&& (fct_const == 0 ))
# 1811 ""
{ 
# 2006 ""
struct
# 2006 ""
ea _au0__V85 ;

# 1811 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"Ir for staticR%n not an lvalue", (struct ea *)( ( (((struct ea *)(& _au0__V85 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1811 ""
_au0__V85 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1813 ""
_au1_nn -> _expr__O6.__C6_n_initializer = (_au0_this -> _expr__O6.__C6_n_initializer = (_au3_init = ref_init ( ((struct ptr *)_au3_t ), _au3_init , _au0_tbl ) ));
_name_assign ( _au1_nn ) ;
if ((_au3_init -> _node_base == 124 )&& (_au3_init -> _expr__O6.__C6_e2 == 0 )){ 
# 1816 ""
new_list ( _au3_init ) ;
list_check ( _au1_nn , _au1_nn -> _expr__O4.__C4_tp , (struct expr *)0 ) ;
if (next_elem ( ) )errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _name_where , (char *)"IrL too long", (struct ea *)ea0 , (struct ea *)ea0 , (struct
# 1818 ""
ea *)ea0 , (struct ea *)ea0 ) ;
}
}
else { 
# 1822 ""
switch (_au1_nn -> _name_n_scope ){ 
# 1823 ""
default : 
# 1824 ""
if (_au0_this -> _name_n_sto == 14 )break ;
{ 
# 2006 ""
struct ea _au0__V86 ;

# 1825 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"uninitializedR%n", (struct ea *)( ( (((struct ea *)(& _au0__V86 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1825 ""
_au0__V86 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 136 : 
# 1827 ""
break ;
case 25 : 
# 1829 ""
case 0 : 
# 1830 ""
break ;
} }
}
goto stgg ;
default : 
# 1835 ""
str :
# 1836 ""
if (_au3_init == 0 ){ 
# 1837 ""
switch (_au0_this -> _name_n_scope ){ 
# 1838 ""
case 136 : 
# 1839 ""
case 0 : 
# 1840 ""
case 25 :
# 1840 ""

# 1841 ""
break ;
default : 
# 1843 ""
if ((_au0_this -> _name_n_sto != 14 )&& _type_tconst ( _au3_t ) ){ 
# 2006 ""
struct ea _au0__V87 ;

# 1843 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"uninitialized const%n", (struct ea *)( ( (((struct ea *)(& _au0__V87 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1843 ""
_au0__V87 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
break ;
}

# 1849 ""
const_save = ((const_save || (_au0_this -> _name_n_scope == 136 ))|| (_type_tconst ( _au3_t ) && (vec_const == 0 )));
_au1_nn -> _expr__O6.__C6_n_initializer = (_au0_this -> _expr__O6.__C6_n_initializer = (_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ));
if (const_save )_au3_init -> _node_permanent = 1 ;
_name_assign ( _au1_nn ) ;
const_save = _au3_const_old ;
switch (_au3_init -> _node_base ){ 
# 1855 ""
case 124 : 
# 1856 ""
if (_au3_init -> _expr__O6.__C6_e2 )goto dfdf ;
new_list ( _au3_init ) ;
list_check ( _au1_nn , _au1_nn -> _expr__O4.__C4_tp , (struct expr *)0 ) ;
if (next_elem ( ) )errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _name_where , (char *)"IrL too long", (struct ea *)ea0 , (struct ea *)ea0 , (struct
# 1859 ""
ea *)ea0 , (struct ea *)ea0 ) ;
break ;
case 81 : 
# 1862 ""
{ Ptype _au6_v ;

# 1862 ""
_au6_v = _au1_nn -> _expr__O4.__C4_tp ;
while (_au6_v -> _node_base == 97 )_au6_v = (((struct basetype *)_au6_v ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if ((_au6_v -> _node_base == 110 )&& ((((struct vec *)_au6_v ))-> _pvtyp_typ -> _node_base == 5 )){ 
# 1865 ""
int _au7_sz ;
int _au7_isz ;

# 1865 ""
_au7_sz = (((struct vec *)_au6_v ))-> _vec_size ;
_au7_isz = (((struct vec *)_au3_init -> _expr__O4.__C4_tp ))-> _vec_size ;
if (_au7_sz == 0 )
# 1868 ""
(((struct vec *)_au6_v ))-> _vec_size = _au7_isz ;
else if (_au7_sz < _au7_isz )
# 1870 ""
{ 
# 2006 ""
struct ea _au0__V88 ;

# 2006 ""
struct ea _au0__V89 ;

# 2006 ""
struct ea _au0__V90 ;

# 1870 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _name_where , (char *)"Ir too long (%d characters) for%n[%d]", (struct ea *)( ( (((struct ea *)(& _au0__V88 ))-> _ea__O1.__C1_i = ((long
# 1870 ""
)_au7_isz )), ((((struct ea *)(& _au0__V88 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V89 ))-> _ea__O1.__C1_p = ((char
# 1870 ""
*)_au1_nn )), ((((struct ea *)(& _au0__V89 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V90 ))-> _ea__O1.__C1_i = ((long
# 1870 ""
)_au7_sz )), ((((struct ea *)(& _au0__V90 ))))) ) , (struct ea *)ea0 ) ;
} break ;
}
}
default : 
# 1875 ""
dfdf :
# 1876 ""
{ Ptype _au6_nt ;
int _au6_ntc ;

# 1876 ""
_au6_nt = _au1_nn -> _expr__O4.__C4_tp ;
_au6_ntc = (((struct basetype *)_au6_nt ))-> _basetype_b_const ;
if (_au3_vec_seen ){ 
# 1879 ""
{ 
# 2006 ""
struct ea _au0__V91 ;

# 1879 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIr for array%n", (struct ea *)( ( (((struct ea *)(& _au0__V91 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )), ((((struct ea *)(&
# 1879 ""
_au0__V91 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
tlx :
# 1883 ""
switch (_au6_nt -> _node_base ){ 
# 1884 ""
case 97 : 
# 1885 ""
_au6_nt = (((struct basetype *)_au6_nt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
_au6_ntc |= (((struct basetype *)_au6_nt ))-> _basetype_b_const ;
goto tlx ;
case 21 : 
# 1889 ""
case 5 : 
# 1890 ""
case 29 : 
# 1891 ""
case 121 : 
# 1892 ""
{ Ptype _au8_t ;

# 1892 ""
_au8_t = _au3_init -> _expr__O4.__C4_tp ;
csi :
# 1894 ""
switch (_au8_t -> _node_base ){ 
# 1895 ""
case 97 : 
# 1896 ""
_au8_t = (((struct basetype *)_au8_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1896 ""
goto csi ;
case 22 : 
# 1898 ""
case 15 : 
# 1899 ""
case 11 : 
# 1900 ""
case 181 : 
# 1901 ""
{ 
# 2006 ""
struct ea _au0__V92 ;

# 2006 ""
struct ea _au0__V93 ;

# 1901 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%tIdW %t", (struct ea *)( ( (((struct ea *)(& _au0__V92 ))-> _ea__O1.__C1_p = ((char *)_au6_nt )),
# 1901 ""
((((struct ea *)(& _au0__V92 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V93 ))-> _ea__O1.__C1_p = ((char *)_au3_init ->
# 1901 ""
_expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V93 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
case 22 : 
# 1905 ""
if (((((struct basetype *)_au6_nt ))-> _basetype_b_unsigned && (_au3_init -> _node_base == 107 ))&& (_au3_init -> _expr__O6.__C6_e2 -> _node_base == 82 ))
# 1908 ""
{
# 1908 ""

# 2006 ""
struct ea _au0__V94 ;

# 1908 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"negativeIr for unsigned%n", (struct ea *)( ( (((struct ea *)(& _au0__V94 ))-> _ea__O1.__C1_p = ((char *)_au1_nn )),
# 1908 ""
((((struct ea *)(& _au0__V94 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au6_ntc && (_au0_scope != 136 )){ 
# 1910 ""
long _au8_i ;
Neval = 0 ;
_au8_i = _expr_eval ( _au3_init ) ;
if (Neval == 0 ){ 
# 1914 ""
if (_au3_init && (_au3_init -> _node_permanent == 0 ))_expr_del ( _au3_init ) ;
_au1_nn -> _name_n_evaluated = (_au0_this -> _name_n_evaluated = 1 );
_au1_nn -> _name_n_val = (_au0_this -> _name_n_val = _au8_i );
if (_au3_init && (_au3_init -> _node_permanent == 0 ))_expr_del ( _au3_init ) ;
_au1_nn -> _expr__O6.__C6_n_initializer = (_au0_this -> _expr__O6.__C6_n_initializer = 0 );
}
}
break ;
case 125 : 
# 1923 ""
_au0_this -> _expr__O6.__C6_n_initializer = (_au3_init = ptr_init ( ((struct ptr *)_au6_nt ), _au3_init , _au0_tbl ) );
if (Pchecked )goto stgg ;
}
{ Pexpr _au7_x ;

# 1926 ""
_au7_x = try_to_coerce ( _au6_nt , _au3_init , "initializer", _au0_tbl ) ;
if (_au7_x ){ 
# 1928 ""
_au0_this -> _expr__O6.__C6_n_initializer = _au7_x ;
goto stgg ;
}
}
{ Pname _au6_c1 ;
Pname _au6_c2 ;

# 1934 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1934 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1934 ""
Ptype _au1__Xtt__ctor_texpr ;

# 1934 ""
Pexpr _au1__Xee__ctor_texpr ;

# 1932 ""
_au6_c1 = _type_is_cl_obj ( _au6_nt ) ;
_au6_c2 = _type_is_cl_obj ( _au3_init -> _expr__O4.__C4_tp ) ;
if ((_au6_c1 && _au6_c2 )&& _classdef_has_base ( ((struct classdef *)_au6_c2 -> _expr__O4.__C4_tp ), ((struct classdef *)_au6_c1 -> _expr__O4.__C4_tp )) )
# 1936 ""
{ 
# 1937 ""
_au3_init = (struct expr *)(
# 1937 ""
(_au0__Xthis__ctor_texpr = 0 ), ( (_au1__Xtt__ctor_texpr = (struct type *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof
# 1937 ""
(struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au6_nt ), ((_au0__Xthis__ctor_ptr ))) )
# 1937 ""
) ) ), ( (_au1__Xee__ctor_texpr = _expr_address ( _au3_init ) ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct
# 1937 ""
texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ), ((unsigned char )113 ), _au1__Xee__ctor_texpr , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 =
# 1937 ""
_au1__Xtt__ctor_texpr ), ((_au0__Xthis__ctor_texpr ))) ) ) ) ) ;
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
_au0_this -> _expr__O6.__C6_n_initializer = (_au3_init = _expr_contents ( _au3_init ) );
goto stgg ;
}
if (_type_check ( _au6_nt , _au3_init -> _expr__O4.__C4_tp , (unsigned char )70 ) ){ 
# 1943 ""
{ 
# 2006 ""
struct ea _au0__V95 ;

# 2006 ""
struct ea _au0__V96 ;

# 2006 ""
struct ea _au0__V97 ;

# 1943 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIrT%t for%n (%tX)", (struct ea *)( ( (((struct ea *)(& _au0__V95 ))-> _ea__O1.__C1_p = ((char *)_au3_init -> _expr__O4.__C4_tp )), ((((struct
# 1943 ""
ea *)(& _au0__V95 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V96 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct
# 1943 ""
ea *)(& _au0__V96 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V97 ))-> _ea__O1.__C1_p = ((char *)_au1_nn -> _expr__O4.__C4_tp )),
# 1943 ""
((((struct ea *)(& _au0__V97 ))))) ) , (struct ea *)ea0 ) ;
break ;
} }
}
}

# 1947 ""
stgg :
# 1948 ""
if ((_au3_init && (_au0_this -> _name_n_stclass == 31 ))&& need_sti ( _au3_init , (struct table *)0 ) ){ 
# 1949 ""
int _au6_local ;

# 1949 ""
_au6_local = (0 < _au0_this -> _name_lex_level );
if (_au6_local == 0 )need_sti ( _au3_init , _au0_tbl ) ;
{ Pptr _au6_r ;

# 1951 ""
_au6_r = _type_is_ref ( _au1_nn -> _expr__O4.__C4_tp ) ;
if (_au6_r )_au3_init = _expr_address ( _au3_init ) ;
_au3_init = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au1_nn , _au3_init ) ;
if (_au6_r )
# 1955 ""
_au3_init -> _expr__O4.__C4_tp = _au1_nn -> _expr__O4.__C4_tp ;
else if (_au1_nn -> _expr__O4.__C4_tp != _au3_init -> _expr__O4.__C4_tp ){ 
# 1957 ""
TOK _au7_t ;

# 1957 ""
_au7_t = _type_set_const ( _au1_nn -> _expr__O4.__C4_tp , (unsigned char )0 ) ;
_au3_init = _expr_typ ( _au3_init , _au0_tbl ) ;
_type_set_const ( _au1_nn -> _expr__O4.__C4_tp , _au7_t ) ;
}
if (_au6_local ){ 
# 1962 ""
if (_au3_init -> _node_base != 70 )errorFI_PC__ ( (int )'s' , (char *)"Ir for local static too complicated") ;
if (_au1_nn -> _name_n_sto == 14 ){ 
# 1964 ""
{ 
# 2006 ""
struct ea _au0__V98 ;

# 1964 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _name_where , (char *)"Id local extern%n", (struct ea *)( ( (((struct ea *)(& _au0__V98 ))-> _ea__O1.__C1_p = ((char
# 1964 ""
*)_au0_this )), ((((struct ea *)(& _au0__V98 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au3_init = 0 ;
} }
else _au3_init -> _node_base = 186 ;
_au1_nn -> _expr__O6.__C6_n_initializer = (_au0_this -> _expr__O6.__C6_n_initializer = _au3_init );
}
else { 
# 1971 ""
Pstmt _au7_ist ;

# 1972 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1971 ""
_au7_ist = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1971 ""
((unsigned char )72 ), _au1_nn -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au3_init ), ((_au0__Xthis__ctor_estmt )))
# 1971 ""
) ) ;
if (st_ilist == 0 )
# 1973 ""
st_ilist = _au7_ist ;
else 
# 1975 ""
itail -> _stmt_s_list = _au7_ist ;
itail = _au7_ist ;
_au1_nn -> _expr__O6.__C6_n_initializer = (_au0_this -> _expr__O6.__C6_n_initializer = (_au3_init = 0 ));
_au1_nn -> _name_n_val = (_au0_this -> _name_n_val = 1 );
}
}
}
}
}
}
}

# 1985 ""
ggg :
# 1986 ""
_au1_nn -> _node_permanent = 1 ;
switch (_au0_this -> _name_n_scope ){ 
# 1988 ""
case 108 : 
# 1989 ""
_au1_nn -> _expr__O6.__C6_n_initializer = _au0_this -> _expr__O6.__C6_n_initializer ;
break ;
default : 
# 1992 ""
{ Ptype _au3_t ;

# 1992 ""
_au3_t = _au1_nn -> _expr__O4.__C4_tp ;
px :
# 1994 ""
_au3_t -> _node_permanent = 1 ;
switch (_au3_t -> _node_base ){ 
# 1996 ""
case 125 : 
# 1997 ""
case 158 : 
# 1998 ""
case 110 : _au3_t = (((struct ptr *)_au3_t ))-> _pvtyp_typ ;

# 1998 ""
goto px ;
case 97 : _au3_t = (((struct basetype *)_au3_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1999 ""
goto px ;
case 108 : _au3_t = (((struct fct *)_au3_t ))-> _fct_returns ;

# 2000 ""
goto px ;
}
}
}
Cdcl = _au1_odcl ;
return _au1_nn ;
}
;

/* the end */
