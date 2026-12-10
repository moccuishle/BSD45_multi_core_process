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
Pname find_vptr ();
char fix_args (_au0_f , _au0_cl )Pfct _au0_f ;

# 833 ""
Pclass _au0_cl ;
{ 
# 835 ""
Pname _au1_a ;

# 835 ""
for(_au1_a = _au0_f -> _fct_argtype ;_au1_a ;_au1_a = _au1_a -> _name_n_list ) { 
# 836 ""
Pname _au2_n ;

# 836 ""
_au2_n = _type_is_cl_obj ( _au1_a -> _expr__O4.__C4_tp ) ;
if (_au2_n && ((((struct classdef *)_au2_n -> _expr__O4.__C4_tp ))== _au0_cl ))_au1_a -> _name_n_xref = 1 ;
}
}
;

# 840 ""
Pname merge_conv (_au0_c1 , _au0_c2 )Pname _au0_c1 ;

# 840 ""
Pname _au0_c2 ;
{ 
# 842 ""
if (_au0_c1 == 0 )return _au0_c2 ;
if (_au0_c2 == 0 )return _au0_c1 ;
if (_au0_c1 == _au0_c2 )return _au0_c1 ;
errorFI_PC__ ( (int )'s' , (char *)"cannot merge lists of conversion functions") ;
return _au0_c1 ;
}
;

# 848 ""
static int Eppp ;
char *get_classname (_au0_s )char *_au0_s ;
{ 
# 851 ""
char *_au1_s1 ;

# 851 ""
_au1_s1 = 0 ;
while (*_au0_s ){ 
# 853 ""
_au1_s1 = _au0_s ;
for(;(_au0_s [0 ])&& (((_au0_s [0 ])!= '_' )|| ((_au0_s [1 ])&& ((_au0_s [1 ])!= '_' )));_au0_s ++ ) ;
if (*_au0_s )_au0_s += 2 ;
}
return _au1_s1 ;
}
;

# 859 ""
char *drop_classname (_au0_s )char *_au0_s ;
{ 
# 861 ""
char *_au1_r ;

# 864 ""
char *_au1_s1 ;

# 861 ""
_au1_r = (((char *)_new ( (long )((sizeof (char ))* (strlen ( (char *)_au0_s ) + 1 ))) ));
sprintf ( _au1_r , (char *)_au0_s ) ;
_au0_s = _au1_r ;
_au1_s1 = _au0_s ;
while (*_au0_s ){ 
# 866 ""
for(;(_au0_s [0 ])&& (((_au0_s [0 ])!= '_' )|| ((_au0_s [1 ])&& ((_au0_s [1 ])!= '_' )));_au0_s ++ ) ;
if (*_au0_s ){ 
# 868 ""
_au1_s1 = _au0_s ;
_au0_s += 2 ;
}
}
(*_au1_s1 )= '\0' ;
return ((*_au1_r )? _au1_r : (((char *)0 )));
}
;

# 875 ""
Pbcl _classdef_get_base (_au0_this , _au0_s )
# 378 ""
struct classdef *_au0_this ;

# 875 ""
char *_au0_s ;
{ 
# 877 ""
Pbcl _au1_b ;

# 877 ""
for(_au1_b = _au0_this -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 878 ""
{ char *_au2_s1 ;

# 878 ""
char *_au2_s2 ;

# 878 ""
_au2_s1 = _au0_s ;

# 878 ""
_au2_s2 = _au1_b -> _basecl_bclass -> _classdef_string ;

# 878 ""
for(;((*_au2_s1 )&& (*_au2_s2 ))&& ((*_au2_s1 )== (*_au2_s2 ));( (_au2_s1 ++ ), (_au2_s2 ++ )) ) 
# 880 ""
;
if (! ((*_au2_s1 )|| (*_au2_s2 )))
# 882 ""
break ;
}
}

# 884 ""
return _au1_b ;
}
;

# 886 ""
int _classdef_get_offset (_au0_this , _au0_s )
# 378 ""
struct classdef *_au0_this ;

# 886 ""
char *_au0_s ;
{ 
# 889 ""
Pbcl _au1_b ;

# 888 ""
if (! _au0_s )return (int )0 ;
_au1_b = _classdef_get_base ( _au0_this , get_classname ( _au0_s ) ) ;
return (_au1_b -> _basecl_obj_offset + _classdef_get_offset ( _au1_b -> _basecl_bclass , drop_classname ( _au0_s ) ) );
}
;

# 892 ""
char *vtbl_str (_au0_s1 , _au0_s2 )char *_au0_s1 ;

# 892 ""
char *_au0_s2 ;
{ 
# 894 ""
char *_au1_s3 ;
if (_au0_s1 )
# 896 ""
if (_au0_s2 ){ 
# 897 ""
_au1_s3 = (((char *)_new ( (long )((sizeof (char ))* ((strlen ( (char *)_au0_s1 ) +
# 897 ""
strlen ( (char *)_au0_s2 ) )+ 3 ))) ));
sprintf ( _au1_s3 , (char *)"%s__%s", _au0_s1 , _au0_s2 ) ;
return _au1_s3 ;
}
else 
# 902 ""
return _au0_s1 ;
else 
# 904 ""
return _au0_s2 ;
}
;

# 906 ""
char _classdef_add_vtbl (_au0_this , _au0_v , _au0_s , _au0_virt_flag )
# 378 ""
struct classdef *_au0_this ;

# 906 ""
struct velem *_au0_v ;

# 906 ""
char *_au0_s ;

# 906 ""
bit _au0_virt_flag ;
{ 
# 908 ""
Pvirt _au1_vtab ;

# 914 ""
Pvirt _au1_vt ;

# 915 ""
struct virt *_au0__Xthis__ctor_virt ;

# 908 ""
_au1_vtab = (struct virt *)( (_au0__Xthis__ctor_virt = 0 ), ( (_au0__Xthis__ctor_virt = (struct virt *)_new ( (long )(sizeof (struct virt))) ), (
# 908 ""
(_au0__Xthis__ctor_virt -> _virt_vclass = _au0_this ), ( (_au0__Xthis__ctor_virt -> _virt_virt_init = _au0_v ), ( (_au0__Xthis__ctor_virt -> _virt_string = _au0_s ), ( (_au0__Xthis__ctor_virt -> _virt_is_vbase =
# 908 ""
_au0_virt_flag ), ( (_au0__Xthis__ctor_virt -> _virt_next = 0 ), ((_au0__Xthis__ctor_virt ))) ) ) ) ) ) ) ;
if (_au0_virt_flag )_au0_this -> _classdef_has_vvtab = 1 ;
if (! _au0_this -> _classdef_virt_list ){ 
# 911 ""
_au0_this -> _classdef_virt_list = _au1_vtab ;
return ;
}
for(_au1_vt = _au0_this -> _classdef_virt_list ;_au1_vt ;_au1_vt = _au1_vt -> _virt_next ) 
# 915 ""
if (_au1_vt -> _virt_string && (strcmp ( (char *)_au1_vt -> _virt_string , (char *)_au0_s )
# 915 ""
== 0 )){ 
# 916 ""
struct velem *_au2_ivec ;
Pname _au2_on ;
Pname _au2_nn ;
Pclass _au2_ocl ;

# 919 ""
Pclass _au2_ncl ;
int _au2_i ;

# 916 ""
_au2_ivec = _au1_vt -> _virt_virt_init ;
_au2_on = (_au2_ivec [0 ]). _velem_n ;
_au2_nn = (_au0_v [0 ]). _velem_n ;

# 920 ""
for(_au2_i = 0 ;_au2_on && _au2_nn ;( ( (_au2_i ++ ), (_au2_on = (_au2_ivec [_au2_i ]). _velem_n )) , (_au2_nn = (_au0_v [_au2_i ]). _velem_n )) )
# 920 ""
{ 
# 921 ""
_au2_ocl = (((struct fct *)_au2_on -> _expr__O4.__C4_tp ))-> _fct_memof ;
_au2_ncl = (((struct fct *)_au2_nn -> _expr__O4.__C4_tp ))-> _fct_memof ;
if (_au2_on != _au2_nn )
# 924 ""
if (! _classdef_has_base ( _au2_ocl , _au2_ncl ) )
# 925 ""
if (! _classdef_has_base ( _au2_ncl , _au2_ocl ) )
# 926 ""
break ;
# 926 ""
else 
# 927 ""
{ 
# 928 ""
(_au2_ivec [_au2_i ]). _velem_n = _au2_nn ;
(_au2_ivec [_au2_i ]). _velem_offset = (_au0_v [_au2_i ]). _velem_offset ;
}
}
if (_au2_on || _au2_nn )
# 933 ""
{ 
# 938 ""
struct ea _au0__V12 ;

# 938 ""
struct ea _au0__V13 ;

# 933 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"virtualB: ambiguous%n and%n", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)_au2_on )), ((((struct ea *)(&
# 933 ""
_au0__V12 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)_au2_nn )), ((((struct ea *)(&
# 933 ""
_au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} return ;
}
_au1_vtab -> _virt_next = _au0_this -> _classdef_virt_list -> _virt_next ;
_au0_this -> _classdef_virt_list -> _virt_next = _au1_vtab ;
}
;

# 939 ""
static int Voffset ;
extern TOK Nvirt ;
int vcounter = 0 ;
static int vmax ;

# 944 ""
int _classdef_do_virtuals (_au0_this , _au0_vtab , _au0_str , _au0_leftmost , _au0_virt_flag )
# 378 ""
struct classdef *_au0_this ;

# 944 ""
Pvirt _au0_vtab ;

# 944 ""
char *_au0_str ;

# 944 ""
int _au0_leftmost ;

# 944 ""
bit _au0_virt_flag ;
{ 
# 947 ""
int _au1_vpsz ;

# 949 ""
Pname *_au1_vp ;
struct velem *_au1_ivec ;
int _au1_vo ;
int _au1_vc ;
int _au1_changed ;

# 946 ""
if (vmax < vcounter )vmax = vcounter ;
_au1_vpsz = (((vmax + vcounter )/ 32)+ 1 );
_au1_vpsz *= 32;
_au1_vp = (((struct name **)_new ( (long )((sizeof (struct name *))* _au1_vpsz )) ));

# 949 ""
_au1_ivec = (_au0_vtab ? _au0_vtab -> _virt_virt_init : (((struct velem *)0 )));

# 949 ""
_au1_vo = Voffset ;

# 949 ""
_au1_vc = 0 ;

# 949 ""
_au1_changed = 0 ;

# 954 ""
if (_au1_ivec ){ 
# 955 ""
extern int vhack ;
extern Pname vfct ();

# 963 ""
Pname _au2_vn ;
int _au2_i ;

# 957 ""
if (_au0_vtab -> _virt_is_vbase ){ 
# 958 ""
_au0_str = 0 ;
Voffset = _classdef_get_offset ( _au0_this , _au0_vtab -> _virt_string ) ;
}
else 
# 962 ""
Voffset = (Voffset + _classdef_get_offset ( _au0_vtab -> _virt_vclass , _au0_vtab -> _virt_string ) );
;
for(_au2_i = 0 ;_au2_vn = (_au1_ivec [_au2_i ]). _velem_n ;_au2_i ++ ) { 
# 965 ""
if (_au2_i >= _au1_vpsz ){ 
# 966 ""
int _au4_tvpsz ;
Pname *_au4_tvp ;
int _au4_j ;

# 966 ""
_au4_tvpsz = (_au1_vpsz + 32);
_au4_tvp = (((struct name **)_new ( (long )((sizeof (struct name *))* _au4_tvpsz )) ));
for(_au4_j = 0 ;_au4_j < _au2_i ;++ _au4_j ) 
# 969 ""
(_au4_tvp [_au4_j ])= (_au1_vp [_au4_j ]);
_delete ( (char *)_au1_vp ) ;
_au1_vp = _au4_tvp ;
_au1_vpsz = _au4_tvpsz ;
}
{ char *_au3_s ;
Pname _au3_n ;

# 974 ""
_au3_s = (((char *)_au2_vn -> _name_n_tbl_list ));
_au3_n = _table_look ( _au0_this -> _classdef_memtbl , _au3_s ? _au3_s : _au2_vn -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au3_n == 0 ){ 
# 977 ""
inher :
# 978 ""
if (_au2_vn -> _expr__O6.__C6_n_initializer ){ 
# 1133 ""
struct ea _au0__V14 ;

# 978 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannot inherit pure virtualF%n", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au2_vn )), ((((struct ea *)(&
# 978 ""
_au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} (_au1_vp [_au2_i ])= _au2_vn ;
if ((_au1_ivec [_au2_i ]). _velem_offset && _au0_vtab -> _virt_is_vbase )
# 981 ""
(_au1_vp [_au2_i ])-> _name_n_offset = (Voffset - _au1_vo );
else 
# 983 ""
(_au1_vp [_au2_i ])-> _name_n_offset = (_au1_ivec [_au2_i ]). _velem_offset ;
continue ;
}
{ Pfct _au3_f ;

# 986 ""
_au3_f = (((struct fct *)_au3_n -> _expr__O4.__C4_tp ));
if (_au3_f == 0 )continue ;
if (_au3_s && (_au3_f -> _node_base == 76 )){ 
# 989 ""
{ Plist _au4_gl ;

# 989 ""
_au4_gl = (((struct gen *)_au3_f ))-> _gen_fct_list ;

# 989 ""
for(;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) 
# 990 ""
if (_au4_gl -> _name_list_f == _au2_vn )goto inher ;
}
}

# 992 ""
{ extern int Vcheckerror ;
Pfct _au3_vnf ;

# 993 ""
_au3_vnf = (((struct fct *)_au2_vn -> _expr__O4.__C4_tp ));
switch (_au3_f -> _node_base ){ 
# 995 ""
default : 
# 996 ""
{ 
# 1133 ""
struct ea _au0__V15 ;

# 1133 ""
struct ea _au0__V16 ;

# 996 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'w' , & _au3_n -> _name_where , (char *)"%n hides virtual%n", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))->
# 996 ""
_ea__O1.__C1_p = ((char *)_au3_n )), ((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V16 ))->
# 996 ""
_ea__O1.__C1_p = ((char *)_au2_vn )), ((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
case 108 : 
# 999 ""
{ 
# 1000 ""
vhack = 1 ;
if (_type_check ( (struct type *)_au3_vnf , (struct type *)_au3_f , (unsigned char )77 ) == 0 ){ 
# 1002 ""
if (Vcheckerror ){ 
# 1133 ""
struct
# 1133 ""
ea _au0__V17 ;

# 1002 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad virtualT match for %n", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)_au2_vn )), ((((struct ea *)(&
# 1002 ""
_au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_f -> _fct_f_virtual == 22222 )_au3_f -> _fct_f_virtual = (_au2_i + 1 );
(_au1_vp [_au2_i ])= _au3_n ;
(_au1_vp [_au2_i ])-> _name_n_offset = Voffset ;
_au1_changed = 1 ;
}
else { 
# 1009 ""
if (Vcheckerror )
# 1010 ""
{ 
# 1133 ""
struct ea _au0__V18 ;

# 1010 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad virtualT match for %n", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_p = ((char *)_au2_vn )), ((((struct ea *)(&
# 1010 ""
_au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1012 ""
switch (_au3_f -> _fct_f_virtual ){ 
# 1013 ""
case 0 : 
# 1014 ""
case 22222 : 
# 1015 ""
{ 
# 1133 ""
struct ea _au0__V19 ;

# 1133 ""
struct ea _au0__V20 ;

# 1015 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'w' , & _au3_n -> _name_where , (char *)"%n hides virtual%n", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))->
# 1015 ""
_ea__O1.__C1_p = ((char *)_au3_n )), ((((struct ea *)(& _au0__V19 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V20 ))->
# 1015 ""
_ea__O1.__C1_p = ((char *)_au2_vn )), ((((struct ea *)(& _au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
(_au1_vp [_au2_i ])= _au2_vn ;
if ((_au1_ivec [_au2_i ]). _velem_offset && _au0_vtab -> _virt_is_vbase )
# 1019 ""
(_au1_vp [_au2_i ])-> _name_n_offset = (Voffset - _au1_vo );
else 
# 1021 ""
(_au1_vp [_au2_i ])-> _name_n_offset = (_au1_ivec [_au2_i ]). _velem_offset ;
}
vhack = 0 ;
break ;
}
case 76 : 
# 1027 ""
{ 
# 1028 ""
vhack = 1 ;
{ int _au5_hit ;

# 1029 ""
_au5_hit = 0 ;
{ Plist _au5_gl ;

# 1030 ""
_au5_gl = (((struct gen *)_au3_f ))-> _gen_fct_list ;

# 1030 ""
for(;_au5_gl ;_au5_gl = _au5_gl -> _name_list_l ) { 
# 1031 ""
Pname _au6_fn ;
Pfct _au6_f ;

# 1031 ""
_au6_fn = _au5_gl -> _name_list_f ;
_au6_f = (((struct fct *)_au6_fn -> _expr__O4.__C4_tp ));
if (_type_check ( (struct type *)_au6_f , (struct type *)_au3_vnf , (unsigned char )77 ) == 0 ){ 
# 1034 ""
if (Vcheckerror ){ 
# 1133 ""
struct
# 1133 ""
ea _au0__V21 ;

# 1034 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad virtualT match for %n", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char *)_au2_vn )), ((((struct ea *)(&
# 1034 ""
_au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au6_f -> _fct_f_virtual == 22222 )_au6_f -> _fct_f_virtual = (_au2_i + 1 );
(_au1_vp [_au2_i ])= _au6_fn ;
(_au1_vp [_au2_i ])-> _name_n_offset = Voffset ;
_au1_changed = 1 ;
goto found ;
}
else { 
# 1042 ""
if (Vcheckerror ){ 
# 1133 ""
struct ea _au0__V22 ;

# 1042 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad virtualT match for %n", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)_au2_vn )), ((((struct ea *)(&
# 1042 ""
_au0__V22 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (Vcheckerror == 0 )
# 1045 ""
switch (_au6_f -> _fct_f_virtual ){ 
# 1046 ""
case 0 : 
# 1047 ""
case 22222 : 
# 1048 ""
_au5_hit = 1 ;
}
}
if (_au5_hit ){ 
# 1133 ""
struct ea _au0__V23 ;

# 1133 ""
struct ea _au0__V24 ;

# 1133 ""
struct ea _au0__V25 ;

# 1051 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'w' , & _au3_n -> _name_where , (char *)"%n hides virtual%n ofT %t", (struct ea *)( ( (((struct ea *)(& _au0__V23 ))->
# 1051 ""
_ea__O1.__C1_p = ((char *)_au3_n )), ((((struct ea *)(& _au0__V23 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V24 ))->
# 1051 ""
_ea__O1.__C1_p = ((char *)_au2_vn )), ((((struct ea *)(& _au0__V24 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V25 ))->
# 1051 ""
_ea__O1.__C1_p = ((char *)_au2_vn -> _expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V25 ))))) ) , (struct ea *)ea0 ) ;
} (_au1_vp [_au2_i ])= _au2_vn ;
if ((_au1_ivec [_au2_i ]). _velem_offset && _au0_vtab -> _virt_is_vbase )
# 1054 ""
(_au1_vp [_au2_i ])-> _name_n_offset = (Voffset - _au1_vo );
else 
# 1056 ""
(_au1_vp [_au2_i ])-> _name_n_offset = (_au1_ivec [_au2_i ]). _velem_offset ;
found :
# 1058 ""
vhack = 0 ;
break ;
}
}
}
} }
}
}
}
}

# 1063 ""
Voffset = _au1_vo ;
_au1_vc = _au2_i ;
}
if (_au0_leftmost ){ 
# 1067 ""
int _au2_i ;
{ Pname _au2_nn ;

# 1068 ""
_au2_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , _au2_i = 1 ) ;

# 1068 ""
for(;_au2_nn ;_au2_nn = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au2_i ) ) { 
# 1069 ""
Pfct _au3_f ;

# 1069 ""
_au3_f = (((struct fct *)_au2_nn -> _expr__O4.__C4_tp ));
if (_au1_vc >= _au1_vpsz ){ 
# 1071 ""
int _au4_tvpsz ;
Pname *_au4_tvp ;

# 1071 ""
_au4_tvpsz = (_au1_vpsz + 32);
_au4_tvp = (((struct name **)_new ( (long )((sizeof (struct name *))* _au4_tvpsz )) ));
{ int _au4_j ;

# 1073 ""
_au4_j = 0 ;

# 1073 ""
for(;_au4_j < _au1_vc ;++ _au4_j ) 
# 1074 ""
(_au4_tvp [_au4_j ])= (_au1_vp [_au4_j ]);
_delete ( (char *)_au1_vp ) ;
_au1_vp = _au4_tvp ;
_au1_vpsz = _au4_tvpsz ;
}
}

# 1079 ""
if (_au3_f )
# 1080 ""
switch (_au3_f -> _node_base ){ 
# 1081 ""
case 108 : 
# 1082 ""
if (_au3_f -> _fct_f_virtual == 22222 ){ 
# 1083 ""
_au3_f -> _fct_f_virtual = (++ _au1_vc );
# 1083 ""

# 1084 ""
(_au1_vp [_au3_f -> _fct_f_virtual - 1 ])= _au2_nn ;
(_au1_vp [_au3_f -> _fct_f_virtual - 1 ])-> _name_n_offset = 0 ;
_au3_f -> _fct_f_vdef = 1 ;
_au1_changed = 2 ;
}
break ;
case 76 : 
# 1091 ""
{ { Plist _au5_gl ;

# 1091 ""
_au5_gl = (((struct gen *)_au3_f ))-> _gen_fct_list ;

# 1091 ""
for(;_au5_gl ;_au5_gl = _au5_gl -> _name_list_l ) { 
# 1092 ""
Pname _au6_fn ;
Pfct _au6_f ;

# 1092 ""
_au6_fn = _au5_gl -> _name_list_f ;
_au6_f = (((struct fct *)_au6_fn -> _expr__O4.__C4_tp ));
if (_au6_f -> _fct_f_virtual == 22222 ){ 
# 1095 ""
_au6_f -> _fct_f_virtual = (++ _au1_vc );
(_au1_vp [_au6_f -> _fct_f_virtual - 1 ])= _au6_fn ;
(_au1_vp [_au6_f -> _fct_f_virtual - 1 ])-> _name_n_offset = 0 ;
_au6_f -> _fct_f_vdef = 1 ;
_au1_changed = 2 ;
}
}
break ;
}
}
}
}

# 1106 ""
_au0_this -> _classdef_virt_count = 0 ;
if (_au1_changed )
# 1108 ""
_au0_this -> _classdef_virt_count = _au1_vc ;
else if (_au0_this -> _classdef_has_vvtab ){ 
# 1110 ""
_au0_this -> _classdef_virt_merge = 1 ;
if (_au1_vc && _au0_vtab -> _virt_is_vbase )
# 1112 ""
_au0_leftmost = 0 ;
}
}
}

# 1115 ""
if (_au1_changed || (! _au0_leftmost )){ 
# 1116 ""
struct velem *_au2_v ;

# 1116 ""
_au2_v = (((struct velem *)_new ( (long )((sizeof (struct velem ))* (_au1_vc + 1 ))) ));
{ int _au2_i ;

# 1117 ""
_au2_i = 0 ;

# 1117 ""
for(;_au2_i < _au1_vc ;_au2_i ++ ) { 
# 1118 ""
(_au2_v [_au2_i ]). _velem_n = (_au1_vp [_au2_i ]);
(_au2_v [_au2_i ]). _velem_offset = (_au1_vp [_au2_i ])-> _name_n_offset ;
}
(_au2_v [_au1_vc ]). _velem_n = 0 ;
if (_au0_leftmost )
# 1123 ""
_classdef_add_vtbl ( _au0_this , _au2_v , (char *)0 , (unsigned char )0 ) ;
else 
# 1125 ""
_classdef_add_vtbl ( _au0_this , _au2_v , vtbl_str ( _au0_vtab -> _virt_string , _au0_str ) , (unsigned char )(_au0_virt_flag || _au0_vtab -> _virt_is_vbase ))
# 1125 ""
;
_delete ( (char *)_au1_vp ) ;
vcounter = 0 ;
return 1 ;
}
}

# 1130 ""
_delete ( (char *)_au1_vp ) ;
vcounter = 0 ;
return (int )0 ;
}
;

# 1134 ""
int _classdef_all_virt (_au0_this , _au0_bcl , _au0_s , _au0_leftmost , _au0_virt_flag )
# 378 ""
struct classdef *_au0_this ;

# 1134 ""
Pclass _au0_bcl ;

# 1134 ""
char *_au0_s ;

# 1134 ""
int _au0_leftmost ;

# 1134 ""
bit _au0_virt_flag ;
{ 
# 1136 ""
int _au1_i ;

# 1138 ""
Pvirt _au1_blist ;

# 1147 ""
Pbcl _au1_b ;

# 1136 ""
_au1_i = 0 ;
if (_au0_bcl -> _classdef_virt_count )
# 1138 ""
for(_au1_blist = _au0_bcl -> _classdef_virt_list ;_au1_blist ;_au1_blist = _au1_blist -> _virt_next ) { 
# 1139 ""
if (_au0_this -> _classdef_virt_merge && (! (_au0_virt_flag || _au1_blist ->
# 1139 ""
_virt_is_vbase )))
# 1140 ""
continue ;
_au1_i += _classdef_do_virtuals ( _au0_this , _au1_blist , _au0_s , _au0_leftmost , _au0_virt_flag ) ;
if (((! _au1_i )&& _au0_leftmost )&& (! _au0_this -> _classdef_virt_merge ))
# 1143 ""
return (int )0 ;
_au0_leftmost = 0 ;
}
if (_au1_i )return _au1_i ;
for(_au1_b = _au0_bcl -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1148 ""
if (_au1_b -> _basecl_promoted )continue ;
if (_au0_leftmost && (_au1_b -> _node_base == 77 )){ 
# 1150 ""
_au1_i += _classdef_do_virtuals ( _au0_this , (struct virt *)0 , (char *)0 , 1 , (unsigned
# 1150 ""
char )0 ) ;
if ((! _au1_i )&& (! _au0_this -> _classdef_virt_merge ))
# 1152 ""
return (int )0 ;
_au0_leftmost = 0 ;
}
{ int _au2_vo ;

# 1155 ""
_au2_vo = Voffset ;
Voffset += _au1_b -> _basecl_obj_offset ;
if (_au1_b -> _node_base == 77 )
# 1158 ""
_au1_i += _classdef_all_virt ( _au0_this , _au1_b -> _basecl_bclass , _au1_b -> _basecl_bclass -> _classdef_string , _au0_leftmost , (unsigned char
# 1158 ""
)1 ) ;
else 
# 1160 ""
_au1_i += _classdef_all_virt ( _au0_this , _au1_b -> _basecl_bclass , vtbl_str ( _au1_b -> _basecl_bclass -> _classdef_string , _au0_s ) , _au0_leftmost , _au0_virt_flag )
# 1160 ""
;
if (((! _au1_i )&& _au0_leftmost )&& (! _au0_this -> _classdef_virt_merge ))
# 1162 ""
return (int )0 ;
Voffset = _au2_vo ;
_au0_leftmost = 0 ;
}
}

# 1166 ""
if (_au1_i )return _au1_i ;
if (_au0_leftmost )
# 1168 ""
return _classdef_do_virtuals ( _au0_this , (struct virt *)0 , (char *)0 , 1 , (unsigned char )0 ) ;
else 
# 1170 ""
return (int )0 ;
}
;

# 1172 ""
Pexpr copy_obj (_au0_l , _au0_r , _au0_sz )Pexpr _au0_l ;

# 1172 ""
Pexpr _au0_r ;

# 1172 ""
int _au0_sz ;
{ 
# 1175 ""
char *_au1_s ;

# 1177 ""
Pname _au1_n ;
Ptype _au1_t ;

# 1179 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1179 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1174 ""
if (! _au0_sz )_au0_sz = 1 ;
_au1_s = make_name ( (unsigned char )'S' ) ;
fprintf ( out_file , (char *)"struct %s { char v[%d]; };\n", _au1_s , _au0_sz ) ;
_au1_n = (struct name *)_name__ctor ( (struct name *)0 , _au1_s ) ;

# 1177 ""
_au1_t = (struct type *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )119 , _au1_n ) ;

# 1179 ""
_au1_t = (struct type *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), (
# 1179 ""
(_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au1_t ), ((_au0__Xthis__ctor_ptr ))) ) ) ) ;
# 1179 ""

# 1180 ""
_au0_l = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 1180 ""
((unsigned char )113 ), _au0_l , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au1_t ), ((_au0__Xthis__ctor_texpr ))) )
# 1180 ""
) ;
_au0_l = _expr_contents ( _au0_l ) ;
_au0_r = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 1182 ""
((unsigned char )113 ), _au0_r , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au1_t ), ((_au0__Xthis__ctor_texpr ))) )
# 1182 ""
) ;
_au0_r = _expr_contents ( _au0_r ) ;
return (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au0_l , _au0_r ) ;
}
;

# 1186 ""
Ptype find_arg_type (_au0_cl )Pclass _au0_cl ;
{ 
# 1188 ""
int _au1_i ;
int _au1_mod ;
Pbcl _au1_b ;

# 1189 ""
_au1_mod = 0 ;
for(_au1_b = _au0_cl -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1191 ""
Pclass _au2_bcl ;

# 1191 ""
_au2_bcl = _au1_b -> _basecl_bclass ;
switch (_au1_b -> _node_base ){ 
# 1193 ""
case 77 : 
# 1194 ""
case 85 : 
# 1195 ""
{ 
# 1196 ""
Pname _au4_itor ;

# 1196 ""
_au4_itor = ( _au2_bcl -> _classdef_c_itor ) ;
if (_au4_itor && (_au4_itor -> _expr__O4.__C4_tp -> _node_base == 108 )){ 
# 1198 ""
Pname _au5_a ;
Pptr _au5_p ;

# 1198 ""
_au5_a = (((struct fct *)_au4_itor -> _expr__O4.__C4_tp ))-> _fct_argtype ;
_au5_p = _type_is_ref ( _au5_a -> _expr__O4.__C4_tp ) ;
if (_au5_p && (_type_tconst ( _au5_p -> _pvtyp_typ ) == 0 )){ 
# 1201 ""
_au1_mod = 1 ;
goto ll1 ;
}
}
}
}
}
ll1 :
# 1209 ""
if (_au1_mod == 0 )
# 1210 ""
{ Pname _au1_m ;

# 1210 ""
_au1_m = _table_get_mem ( _au0_cl -> _classdef_memtbl , _au1_i = 1 ) ;

# 1210 ""
for(;_au1_m ;_au1_m = _table_get_mem ( _au0_cl -> _classdef_memtbl , ++ _au1_i ) ) { 
# 1211 ""
Pname _au2_cln ;
if (_au1_m -> _name_n_evaluated || (_au1_m -> _name_n_stclass == 31 ))continue ;
if (_au2_cln = _type_is_cl_obj ( _au1_m -> _expr__O4.__C4_tp ) ){ 
# 1214 ""
Pname _au3_itor ;

# 1214 ""
_au3_itor = ( (((struct classdef *)_au2_cln -> _expr__O4.__C4_tp ))-> _classdef_c_itor ) ;
if (_au3_itor && (_au3_itor -> _expr__O4.__C4_tp -> _node_base == 108 )){ 
# 1216 ""
Pname _au4_a ;
Pptr _au4_p ;

# 1216 ""
_au4_a = (((struct fct *)_au3_itor -> _expr__O4.__C4_tp ))-> _fct_argtype ;
_au4_p = _type_is_ref ( _au4_a -> _expr__O4.__C4_tp ) ;
if (_au4_p && (_type_tconst ( _au4_p -> _pvtyp_typ ) == 0 )){ 
# 1219 ""
_au1_mod = 1 ;
goto ll2 ;
}
}
}
}
}

# 1225 ""
ll2 :
# 1226 ""
{ Pbase _au1_bp ;

# 1227 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1226 ""
_au1_bp = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )21 , (struct name *)0 ) ;
(*_au1_bp )= (*(((struct basetype *)(((struct ptr *)_au0_cl -> _classdef_this_type ))-> _pvtyp_typ )));
if (_au1_mod == 0 )_au1_bp -> _basetype_b_const = 1 ;
return (struct type *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), (
# 1229 ""
(_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )158 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)_au1_bp )), ((_au0__Xthis__ctor_ptr ))) ) ) )
# 1229 ""
;
}
}
;

# 1231 ""
Pname _classdef_make_itor (_au0_this , _au0_def )
# 378 ""
struct classdef *_au0_this ;

# 1231 ""
int _au0_def ;
{ 
# 1233 ""
Pstmt _au1_s ;
Pname _au1_e ;
int _au1_i ;
Pname _au1_arg ;

# 1236 ""
_au1_arg = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'A' ) ) ;
_au1_arg -> _expr__O4.__C4_tp = find_arg_type ( _au0_this ) ;
_au0_this -> _classdef_c_xref |= 2;
if (_au0_def ){ 
# 1240 ""
int _au2_slow ;
int _au2_first ;
Pexpr _au2_es ;

# 1249 ""
Pbcl _au2_b ;

# 1270 ""
Pname _au2_m ;

# 1271 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1240 ""
_au2_slow = 0 ;
_au2_first = 1 ;
_au2_es = 0 ;
_au1_s = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1243 ""
((unsigned char )72 ), no_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = ((struct expr *)0 )), ((_au0__Xthis__ctor_estmt )))
# 1243 ""
) ) ;
_au1_e = 0 ;
if (warning_opt && (128 < _au0_this -> _classdef_obj_size ))
# 1246 ""
{ 
# 1353 ""
struct ea _au0__V26 ;

# 1353 ""
struct ea _au0__V27 ;

# 1246 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"copying a %d byte object (ofC%n)", (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1246 ""
_classdef_obj_size )), ((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char
# 1246 ""
*)_au0_this )), ((((struct ea *)(& _au0__V27 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _classdef_baselist )_au2_slow = 1 ;
if (_au2_slow )
# 1249 ""
for(_au2_b = _au0_this -> _classdef_baselist ;_au2_b ;_au2_b = _au2_b -> _basecl_next ) { 
# 1250 ""
Pclass _au3_bcl ;
Ptype _au3_pt ;

# 1250 ""
_au3_bcl = _au2_b -> _basecl_bclass ;
_au3_pt = _au3_bcl -> _classdef_this_type ;
switch (_au2_b -> _node_base ){ 
# 1253 ""
case 77 : 
# 1254 ""
case 85 : 
# 1255 ""
{ 
# 1256 ""
Pexpr _au5_b2 ;

# 1261 ""
Pname _au5_ee ;

# 1262 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1256 ""
_au5_b2 = (struct expr *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string ) ;
_au5_b2 = _expr_address ( _au5_b2 ) ;
_au5_b2 = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 1258 ""
((unsigned char )113 ), _au5_b2 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au3_pt ), ((_au0__Xthis__ctor_texpr ))) )
# 1258 ""
) ;
_au5_b2 -> _expr__O6.__C6_i2 = 1 ;
_au5_b2 = _expr_contents ( _au5_b2 ) ;
_au5_ee = (struct name *)_name__ctor ( (struct name *)0 , _au3_bcl -> _classdef_string ) ;
_au5_ee -> _node_base = 123 ;
_au5_ee -> _expr__O6.__C6_n_initializer = _au5_b2 ;
if (_au1_e )_au5_ee -> _name_n_list = _au1_e ;
_au1_e = _au5_ee ;
break ;
}
}
}
for(_au2_m = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au2_m ;_au2_m = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
# 1270 ""

# 1271 ""
if (_au2_m -> _name_n_evaluated || (_au2_m -> _name_n_stclass == 31 ))continue ;
{ Ptype _au3_mt ;

# 1272 ""
_au3_mt = _au2_m -> _expr__O4.__C4_tp ;
tx :
# 1274 ""
switch (_au3_mt -> _node_base ){ 
# 1275 ""
case 97 : 
# 1276 ""
_au3_mt = (((struct basetype *)_au3_mt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto tx ;
case 110 : 
# 1279 ""
{ Pname _au5_cn ;

# 1279 ""
_au5_cn = _type_is_cl_obj ( (((struct vec *)_au3_mt ))-> _pvtyp_typ ) ;
if (_au5_cn && ((((struct classdef *)_au5_cn -> _expr__O4.__C4_tp ))-> _classdef_c_xref & 10)){ 
# 1281 ""
{ 
# 1353 ""
struct ea _au0__V28 ;

# 1353 ""
struct ea _au0__V29 ;

# 1281 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"copy of %n[], no memberwise copy for%n", (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_p = ((char *)_au5_cn )),
# 1281 ""
((((struct ea *)(& _au0__V28 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_p = ((char *)_au5_cn )),
# 1281 ""
((((struct ea *)(& _au0__V29 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au2_slow = 1 ;
} }
if (_au2_slow && _type_tsizeof ( _au3_mt ) ){ 
# 1285 ""
Pexpr _au6_l ;
Pexpr _au6_r ;

# 1287 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1287 ""
Pexpr _au1__Xa__ctor_ref ;

# 1285 ""
_au6_l = (struct expr *)_name__ctor ( (struct name *)0 , _au2_m -> _expr__O5.__C5_string ) ;
_au6_r = (struct expr *)_name__ctor ( (struct name *)0 , _au2_m -> _expr__O5.__C5_string ) ;
_au6_r = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( (_au1__Xa__ctor_ref = (struct expr *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string ) ),
# 1287 ""
( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), _au1__Xa__ctor_ref , (struct
# 1287 ""
expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = _au6_r ), ((_au0__Xthis__ctor_ref ))) ) ) ) ;
{ Pexpr _au6_ee ;

# 1288 ""
_au6_ee = copy_obj ( _au6_l , _au6_r , _type_tsizeof ( _au3_mt ) ) ;
_au2_es = (_au2_es ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_es , _au6_ee ) : _au6_ee );
break ;
}
}
}

# 1293 ""
case 108 : 
# 1294 ""
case 76 : 
# 1295 ""
case 6 : 
# 1296 ""
case 13 : 
# 1297 ""
break ;
case 119 : 
# 1299 ""
{ Pclass _au5_mcl ;

# 1299 ""
_au5_mcl = (((struct classdef *)(((struct basetype *)_au3_mt ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
if ((_au2_slow == 0 )&& (_au5_mcl -> _classdef_c_xref & 10))
# 1301 ""
{ 
# 1302 ""
_au2_slow = 1 ;
if ((_au2_first == 0 )&& _au2_m -> _name_n_offset ){ 
# 1304 ""
Pexpr _au7_th ;
Pexpr _au7_a ;

# 1304 ""
_au7_th = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )34 , (struct expr *)0 , (struct expr *)0 ) ;
_au7_a = (struct expr *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string ) ;
_au7_a = _expr_address ( _au7_a ) ;
{ Pexpr _au7_ee ;

# 1307 ""
_au7_ee = copy_obj ( _au7_th , _au7_a , _au2_m -> _name_n_offset ) ;
_au2_es = (_au2_es ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_es , _au7_ee ) : _au7_ee );
}
}
}
}

# 1312 ""
default : 
# 1313 ""
if (_au2_slow ){ 
# 1314 ""
Pname _au5_ee ;

# 1315 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1315 ""
Pexpr _au1__Xa__ctor_ref ;

# 1315 ""
Pexpr _au1__Xb__ctor_ref ;

# 1314 ""
_au5_ee = (struct name *)_name__ctor ( (struct name *)0 , _au2_m -> _expr__O5.__C5_string ) ;
_au5_ee -> _expr__O6.__C6_n_initializer = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( (_au1__Xa__ctor_ref = (struct expr *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string )
# 1315 ""
), ( (_au1__Xb__ctor_ref = (struct expr *)_name__ctor ( (struct name *)0 , _au2_m -> _expr__O5.__C5_string ) ), ( ( (_au0__Xthis__ctor_ref = 0 ),
# 1315 ""
(_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), _au1__Xa__ctor_ref , (struct expr *)0 ) )) , (
# 1315 ""
(_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = _au1__Xb__ctor_ref ), ((_au0__Xthis__ctor_ref ))) ) ) ) ) ;
if (_au1_e )_au5_ee -> _name_n_list = _au1_e ;
_au1_e = _au5_ee ;
}
}
_au2_first = 0 ;
}
}

# 1322 ""
if (_au2_slow == 0 ){ 
# 1323 ""
Pexpr _au3_th ;
Pexpr _au3_a ;

# 1323 ""
_au3_th = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )34 , (struct expr *)0 , (struct expr *)0 ) ;
_au3_a = (struct expr *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string ) ;
_au3_a = _expr_address ( _au3_a ) ;
{ Pexpr _au3_ee ;

# 1326 ""
_au3_ee = copy_obj ( _au3_th , _au3_a , _au0_this -> _classdef_obj_size ) ;
_au2_es = (_au2_es ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_es , _au3_ee ) : _au3_ee );
}
}

# 1329 ""
_au1_s -> _stmt__O10.__C10_e = _au2_es ;
{ Pname _au2_cn ;

# 1330 ""
_au2_cn = _table_look ( ktbl , _au0_this -> _classdef_string , (unsigned char )0 ) ;
if (_au2_cn )_au2_cn = (((struct basetype *)_au2_cn -> _expr__O4.__C4_tp ))-> _basetype_b_name ;
( (cc ++ ), ((*cc )= (*(cc - 1 )))) ;
cc -> _dcl_context_not = _au2_cn ;
cc -> _dcl_context_cot = _au0_this ;
}
}

# 1336 ""
{ Pname _au1_fn ;
Pfct _au1_f ;

# 1338 ""
struct block *_au0__Xthis__ctor_block ;

# 1336 ""
_au1_fn = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _classdef_string ) ;
_au1_f = (struct fct *)_fct__ctor ( (struct fct *)0 , (struct type *)defa_type , _au1_arg , (unsigned char )1 ) ;
_au1_fn -> _expr__O4.__C4_tp = (struct type *)_au1_f ;
_au1_fn -> _name_n_oper = 123 ;
(((struct fct *)_au1_f ))-> _fct_f_inline = (_au0_def ? 1 : 77 );
if (_au0_def ){ 
# 1342 ""
_au1_f -> _fct_body = (struct block *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct
# 1342 ""
block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , curloc , _au1_s ) )) , ( (_au0__Xthis__ctor_block -> _stmt__O9.__C9_d = ((struct
# 1342 ""
name *)0 )), ((_au0__Xthis__ctor_block ))) ) ) ;
_au1_f -> _fct_f_init = _au1_e ;
}
{ Pname _au1_nn ;

# 1345 ""
_au1_nn = _name_dcl ( _au1_fn , _au0_this -> _classdef_memtbl , (unsigned char )25 ) ;
_name__dtor ( _au1_fn , 1) ;
if (_au0_def ){ 
# 1348 ""
( (cc -- )) ;
_name_simpl ( _au1_nn ) ;
if (debug_opt )_name_dcl_print ( _au1_nn , (unsigned char )0 ) ;
}
return _au1_nn ;
}
}
}
;

# 1354 ""
extern int make_assignment (_au0_cn )Pname _au0_cn ;
{ 
# 1356 ""
Pclass _au1_cl ;
Pstmt _au1_s ;
Pexpr _au1_e ;
Pname _au1_arg ;
struct basetype *_au1_bp ;

# 1361 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1356 ""
_au1_cl = (((struct classdef *)_au0_cn -> _expr__O4.__C4_tp ));
_au1_s = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1357 ""
((unsigned char )72 ), no_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = ((struct expr *)0 )), ((_au0__Xthis__ctor_estmt )))
# 1357 ""
) ) ;
_au1_e = 0 ;
_au1_arg = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'A' ) ) ;
_au1_bp = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )21 , (struct name *)0 ) ;
(*_au1_bp )= (*(((struct basetype *)(((struct ptr *)_au1_cl -> _classdef_this_type ))-> _pvtyp_typ )));
_au1_bp -> _basetype_b_const = 1 ;
_au1_arg -> _expr__O4.__C4_tp = find_arg_type ( _au1_cl ) ;
if (warning_opt && (128 < _au1_cl -> _classdef_obj_size ))
# 1365 ""
{ 
# 1502 ""
struct ea _au0__V30 ;

# 1502 ""
struct ea _au0__V31 ;

# 1365 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"copying a %d byte object (ofC%n)", (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_i = ((long )_au1_cl ->
# 1365 ""
_classdef_obj_size )), ((((struct ea *)(& _au0__V30 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_p = ((char
# 1365 ""
*)_au1_cl )), ((((struct ea *)(& _au0__V31 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} { 
# 1367 ""
int _au2_slow ;
int _au2_first ;

# 1371 ""
Pbcl _au2_b ;

# 1410 ""
int _au2_i ;
Pname _au2_m ;

# 1367 ""
_au2_slow = 0 ;
_au2_first = 1 ;
if (_au1_cl -> _classdef_baselist )_au2_slow = 1 ;
if (_au2_slow )
# 1371 ""
for(_au2_b = _au1_cl -> _classdef_baselist ;_au2_b ;_au2_b = _au2_b -> _basecl_next ) { 
# 1372 ""
Pclass _au3_bcl ;
Ptype _au3_pt ;

# 1372 ""
_au3_bcl = _au2_b -> _basecl_bclass ;
_au3_pt = _au3_bcl -> _classdef_this_type ;
switch (_au2_b -> _node_base ){ 
# 1375 ""
case 85 : 
# 1376 ""
{ 
# 1377 ""
Pexpr _au5_b1 ;

# 1380 ""
Pexpr _au5_b2 ;

# 1385 ""
Pexpr _au5_ee ;

# 1386 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1377 ""
_au5_b1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )34 , (struct expr *)0 , (struct expr *)0 ) ;
_au5_b1 = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 1378 ""
((unsigned char )113 ), _au5_b1 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au3_pt ), ((_au0__Xthis__ctor_texpr ))) )
# 1378 ""
) ;
_au5_b1 = _expr_contents ( _au5_b1 ) ;
_au5_b2 = (struct expr *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string ) ;
_au5_b2 = _expr_address ( _au5_b2 ) ;
_au5_b2 = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 1382 ""
((unsigned char )113 ), _au5_b2 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au3_pt ), ((_au0__Xthis__ctor_texpr ))) )
# 1382 ""
) ;
_au5_b2 -> _expr__O6.__C6_i2 = 1 ;
_au5_b2 = _expr_contents ( _au5_b2 ) ;
_au5_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au5_b1 , _au5_b2 ) ;
_au1_e = (_au1_e ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au1_e , _au5_ee ) : _au5_ee );
break ;
}
case 77 : 
# 1390 ""
if (warning_opt )
# 1391 ""
{ 
# 1502 ""
struct ea _au0__V32 ;

# 1391 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"copying an object ofC%n with s virtualBC", (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)_au1_cl )),
# 1391 ""
((((struct ea *)(& _au0__V32 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au2_b -> _basecl_ptr_offset ){ 
# 1393 ""
Pexpr _au5_b1 ;

# 1398 ""
Pexpr _au5_b2 ;

# 1404 ""
Pexpr _au5_ee ;

# 1405 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1393 ""
_au5_b1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )34 , (struct expr *)0 , (struct expr *)0 ) ;
_au5_b1 = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1394 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = _au3_bcl -> _classdef_string ),
# 1394 ""
( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au5_b1 ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au5_b1 -> _expr__O5.__C5_i1 = 3 ;
_au5_b1 -> _expr__O4.__C4_tp = _au3_pt ;
_au5_b1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au5_b1 , (struct expr *)0 ) ;
_au5_b2 = (struct expr *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string ) ;
_au5_b2 = _expr_address ( _au5_b2 ) ;
_au5_b2 = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1400 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = _au3_bcl -> _classdef_string ),
# 1400 ""
( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au5_b2 ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au5_b2 -> _expr__O5.__C5_i1 = 3 ;
_au5_b2 -> _expr__O4.__C4_tp = _au3_pt ;
_au5_b2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au5_b2 , (struct expr *)0 ) ;
_au5_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au5_b1 , _au5_b2 ) ;
_au1_e = (_au1_e ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au1_e , _au5_ee ) : _au5_ee );
}
break ;
}
}
;
for(_au2_m = _table_get_mem ( _au1_cl -> _classdef_memtbl , _au2_i = 1 ) ;_au2_m ;_au2_m = _table_get_mem ( _au1_cl -> _classdef_memtbl , ++ _au2_i ) ) {
# 1411 ""

# 1412 ""
if (_au2_m -> _name_n_evaluated || (_au2_m -> _name_n_stclass == 31 ))continue ;
if (strcmp ( (char *)_au2_m -> _expr__O5.__C5_string , (char *)"__vptr") == 0 ){ 
# 1414 ""
if ((_au2_first == 0 )&& _au2_m -> _name_n_offset ){
# 1414 ""

# 1415 ""
Pexpr _au5_th ;
Pexpr _au5_a ;

# 1418 ""
Pexpr _au5_ee ;

# 1415 ""
_au5_th = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )34 , (struct expr *)0 , (struct expr *)0 ) ;
_au5_a = (struct expr *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string ) ;
_au5_a = _expr_address ( _au5_a ) ;
_au5_ee = copy_obj ( _au5_th , _au5_a , _au2_m -> _name_n_offset ) ;
_au1_e = (_au1_e ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au1_e , _au5_ee ) : _au5_ee );
}
_au2_slow = 1 ;
_au2_first = 0 ;
continue ;
}
{ Ptype _au3_mt ;

# 1425 ""
_au3_mt = _au2_m -> _expr__O4.__C4_tp ;
tx :
# 1427 ""
switch (_au3_mt -> _node_base ){ 
# 1428 ""
case 97 : 
# 1429 ""
_au3_mt = (((struct basetype *)_au3_mt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto tx ;
case 110 : 
# 1432 ""
{ Pname _au5_cn ;

# 1432 ""
_au5_cn = _type_is_cl_obj ( (((struct vec *)_au3_mt ))-> _pvtyp_typ ) ;
if (_au5_cn && ((((struct classdef *)_au5_cn -> _expr__O4.__C4_tp ))-> _classdef_c_xref & 12)){ 
# 1434 ""
{ 
# 1502 ""
struct ea _au0__V33 ;

# 1502 ""
struct ea _au0__V34 ;

# 1434 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"copy of %n[], no memberwise copy for%n", (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_p = ((char *)_au5_cn )),
# 1434 ""
((((struct ea *)(& _au0__V33 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V34 ))-> _ea__O1.__C1_p = ((char *)_au5_cn )),
# 1434 ""
((((struct ea *)(& _au0__V34 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au2_slow = 1 ;
} }
if (_au2_slow && _type_tsizeof ( _au3_mt ) ){ 
# 1438 ""
Pexpr _au6_l ;
Pexpr _au6_r ;

# 1440 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1440 ""
Pexpr _au1__Xa__ctor_ref ;

# 1438 ""
_au6_l = (struct expr *)_name__ctor ( (struct name *)0 , _au2_m -> _expr__O5.__C5_string ) ;
_au6_r = (struct expr *)_name__ctor ( (struct name *)0 , _au2_m -> _expr__O5.__C5_string ) ;
_au6_r = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( (_au1__Xa__ctor_ref = (struct expr *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string ) ),
# 1440 ""
( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), _au1__Xa__ctor_ref , (struct
# 1440 ""
expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = _au6_r ), ((_au0__Xthis__ctor_ref ))) ) ) ) ;
{ Pexpr _au6_ee ;

# 1441 ""
_au6_ee = copy_obj ( _au6_l , _au6_r , _type_tsizeof ( _au3_mt ) ) ;
_au1_e = (_au1_e ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au1_e , _au6_ee ) : _au6_ee );
break ;
}
}
}

# 1446 ""
case 108 : 
# 1447 ""
case 76 : 
# 1448 ""
case 6 : 
# 1449 ""
case 13 : 
# 1450 ""
break ;
case 158 : 
# 1452 ""
{ 
# 1502 ""
struct ea _au0__V35 ;

# 1502 ""
struct ea _au0__V36 ;

# 1452 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannot assignC%t:RM%n", (struct ea *)( ( (((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_p = ((char *)_au1_cl )), ((((struct ea *)(&
# 1452 ""
_au0__V35 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_p = ((char *)_au2_m )), ((((struct ea *)(&
# 1452 ""
_au0__V36 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
case 119 : 
# 1455 ""
if ((_au2_slow == 0 )&& ((((struct classdef *)(((struct basetype *)_au3_mt ))-> _basetype_b_name -> _expr__O4.__C4_tp ))-> _classdef_c_xref & 12))
# 1456 ""
{ 
# 1457 ""
if ((_au2_first ==
# 1457 ""
0 )&& _au2_m -> _name_n_offset ){ 
# 1458 ""
Pexpr _au6_th ;
Pexpr _au6_a ;

# 1458 ""
_au6_th = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )34 , (struct expr *)0 , (struct expr *)0 ) ;
_au6_a = (struct expr *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string ) ;
_au6_a = _expr_address ( _au6_a ) ;
_au1_e = copy_obj ( _au6_th , _au6_a , _au2_m -> _name_n_offset ) ;
}
_au2_slow = 1 ;
}
default : 
# 1466 ""
if (_au2_slow ){ 
# 1467 ""
if (_type_tconst ( _au2_m -> _expr__O4.__C4_tp ) ){ 
# 1502 ""
struct ea _au0__V37 ;

# 1502 ""
struct ea _au0__V38 ;

# 1467 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannot assignC%t: const M%n", (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_p = ((char *)_au1_cl )), ((((struct ea *)(&
# 1467 ""
_au0__V37 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V38 ))-> _ea__O1.__C1_p = ((char *)_au2_m )), ((((struct ea *)(&
# 1467 ""
_au0__V38 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} { Pname _au5_ms ;
Pname _au5_as ;
Pexpr _au5_ee ;

# 1471 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1471 ""
Pexpr _au1__Xb__ctor_ref ;

# 1468 ""
_au5_ms = (struct name *)_name__ctor ( (struct name *)0 , _au2_m -> _expr__O5.__C5_string ) ;
_au5_as = (struct name *)_name__ctor ( (struct name *)0 , _au1_arg -> _expr__O5.__C5_string ) ;
_au5_ee = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( (_au1__Xb__ctor_ref = (struct expr *)_name__ctor ( (struct name *)0 , _au2_m -> _expr__O5.__C5_string ) ),
# 1470 ""
( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), ((struct expr *)_au5_as ),
# 1470 ""
(struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = _au1__Xb__ctor_ref ), ((_au0__Xthis__ctor_ref ))) ) ) ) ;
_au5_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au5_ms , _au5_ee ) ;
_au1_e = (_au1_e ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au1_e , _au5_ee ) : _au5_ee );
}
}
} }

# 1475 ""
_au2_first = 0 ;
}
}

# 1477 ""
if (_au2_slow == 0 ){ 
# 1478 ""
return (int )0 ;
}
}
{ Pexpr _au1_rv ;

# 1482 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1481 ""
_au1_rv = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )34 , (struct expr *)0 , (struct expr *)0 ) ;
_au1_rv = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au1_rv , (struct expr *)0 ) ;
_au1_s -> _stmt__O10.__C10_e = (_au1_e ? _expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au1_e , _au1_rv ) : _au1_e );
_au1_s -> _stmt_s_list = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct
# 1484 ""
stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )28 ), no_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au1_rv ), ((_au0__Xthis__ctor_estmt )))
# 1484 ""
) ) ;
( (cc ++ ), ((*cc )= (*(cc - 1 )))) ;
cc -> _dcl_context_not = _au0_cn ;
cc -> _dcl_context_cot = _au1_cl ;
_au1_cl -> _classdef_c_xref |= 4;
{ Pname _au1_fn ;
Pfct _au1_f ;

# 1491 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1489 ""
_au1_fn = (struct name *)_name__ctor ( (struct name *)0 , oper_name ( (unsigned char )70 ) ) ;
_au1_f = (struct fct *)_fct__ctor ( (struct fct *)0 , (struct type *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long
# 1490 ""
)(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )158 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = (((struct ptr *)_au1_cl ->
# 1490 ""
_classdef_this_type ))-> _pvtyp_typ ), ((_au0__Xthis__ctor_ptr ))) ) ) ) , _au1_arg , (unsigned char )1 ) ;
_au1_f -> _fct_f_inline = 1 ;
_au1_fn -> _expr__O4.__C4_tp = (struct type *)_au1_f ;
_au1_fn -> _name_n_oper = 70 ;
_au1_fn -> _name_n_sto = 31 ;
{ Pname _au1_nn ;

# 1496 ""
struct block *_au0__Xthis__ctor_block ;

# 1495 ""
_au1_nn = _name_dcl ( _au1_fn , _au1_cl -> _classdef_memtbl , (unsigned char )25 ) ;
_name__dtor ( _au1_fn , 1) ;
(((struct fct *)_au1_nn -> _expr__O4.__C4_tp ))-> _fct_body = (struct block *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct
# 1497 ""
block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , curloc , _au1_s ) )) , ( (_au0__Xthis__ctor_block -> _stmt__O9.__C9_d = ((struct
# 1497 ""
name *)0 )), ((_au0__Xthis__ctor_block ))) ) ) ;
_fct_dcl ( ((struct fct *)_au1_nn -> _expr__O4.__C4_tp ), _au1_nn ) ;
( (cc -- )) ;
_name_simpl ( _au1_nn ) ;
return 1 ;
}
}
}
}
;

# 1503 ""
char _classdef_dcl (_au0_this , _au0_cname , _au0_tbl )
# 378 ""
struct classdef *_au0_this ;

# 1503 ""
Pname _au0_cname ;

# 1503 ""
Ptable _au0_tbl ;
{ 
# 1505 ""
int _au1_bvirt ;
int _au1_dvirt ;
int _au1_scope ;
int _au1_protect ;
int _au1_st ;
int _au1_byte_old ;
int _au1_bit_old ;
int _au1_max_old ;
int _au1_boff ;
int _au1_in_union ;
int _au1_usz ;
int _au1_make_ctor ;
int _au1_make_dtor ;

# 1505 ""
_au1_bvirt = 0 ;
_au1_dvirt = 0 ;
_au1_scope = 25 ;
_au1_protect = 0 ;
_au1_st = 1 ;
_au1_byte_old = byte_offset ;
_au1_bit_old = bit_offset ;
_au1_max_old = max_align ;
_au1_boff = 0 ;
_au1_in_union = 0 ;

# 1516 ""
_au1_make_ctor = 0 ;
_au1_make_dtor = 0 ;
if (_au0_this == 0 ){ 
# 2182 ""
struct ea _au0__V39 ;

# 1518 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"0->Cdef::dcl(%p)", (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_p = ((char *)_au0_tbl )),
# 1518 ""
((((struct ea *)(& _au0__V39 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _node_base != 6 ){ 
# 2182 ""
struct ea _au0__V40 ;

# 1519 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"Cdef::dcl(%d)", (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1519 ""
_node_base )), ((((struct ea *)(& _au0__V40 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_cname == 0 )errorFI_PC__ ( (int )'i' , (char *)"unNdC") ;
if (_au0_cname -> _expr__O4.__C4_tp != (struct type *)_au0_this )errorFI_PC__ ( (int )'i' , (char *)"badCdef") ;
if (_au0_tbl == 0 ){ 
# 2182 ""
struct ea _au0__V41 ;

# 1522 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"Cdef::dcl(%n,0)", (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_p = ((char *)_au0_cname )),
# 1522 ""
((((struct ea *)(& _au0__V41 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_tbl -> _node_base != 142 ){ 
# 2182 ""
struct ea _au0__V42 ;

# 2182 ""
struct ea _au0__V43 ;

# 1523 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"Cdef::dcl(%n,tbl=%d)", (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_p = ((char *)_au0_cname )),
# 1523 ""
((((struct ea *)(& _au0__V42 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V43 ))-> _ea__O1.__C1_i = ((long )_au0_tbl ->
# 1523 ""
_node_base )), ((((struct ea *)(& _au0__V43 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} switch (_au0_this -> _classdef_csu ){ 
# 1525 ""
case 36 : 
# 1526 ""
case 167 : 
# 1527 ""
_au1_in_union = 1 ;
break ;
case 6 : 
# 1530 ""
_au1_scope = 0 ;
}
max_align = AL_STRUCT ;
if (_au0_this -> _classdef_lex_level ){ 
# 1534 ""
_au0_this -> _classdef_in_fct = cc -> _dcl_context_nof ;
if (_au0_this -> _classdef_lcl == 0 )_au0_this -> _classdef_lcl = make_name ( (unsigned char )'L' ) ;
}
if (_au0_this -> _classdef_strlen == 0 )_au0_this -> _classdef_strlen = strlen ( (char *)_au0_this -> _classdef_string ) ;
if (_au0_this -> _classdef_baselist ){ 
# 1539 ""
Pbcl _au2_ll ;
Pbcl _au2_lll ;
Pbcl _au2_vlist ;
Pbcl _au2_lx ;

# 1542 ""
Pbcl _au2_l ;

# 1539 ""
_au2_ll = 0 ;
_au2_lll = 0 ;
_au2_vlist = 0 ;
{ ;

# 1542 ""
_au2_l = _au0_this -> _classdef_baselist ;
for(;_au2_l ;_au2_l = _au2_lx ) 
# 1542 ""
{ 
# 1543 ""
Pclass _au3_cl ;

# 1543 ""
_au3_cl = _au2_l -> _basecl_bclass ;
_au2_lx = _au2_l -> _basecl_next ;
if (_au2_l -> _basecl_ppp == 0 ){ 
# 1546 ""
_au2_l -> _basecl_ppp = ((_au0_this -> _classdef_csu == 6 )? 174 : 25 );
if (_au2_l -> _basecl_ppp == 174 ){ 
# 2182 ""
struct ea _au0__V44 ;

# 2182 ""
struct ea _au0__V45 ;

# 1547 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"B%t private by default: please be explicit ``: private%t", (struct ea *)( ( (((struct ea *)(& _au0__V44 ))-> _ea__O1.__C1_p = ((char *)_au3_cl )),
# 1547 ""
((((struct ea *)(& _au0__V44 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V45 ))-> _ea__O1.__C1_p = ((char *)_au3_cl )),
# 1547 ""
((((struct ea *)(& _au0__V45 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au3_cl && (_au3_cl -> _classdef_csu == 6 ))_au1_st = 0 ;
if ((_au3_cl -> _type_defined & 3)== 0 ){ 
# 1551 ""
{ 
# 2182 ""
struct ea _au0__V46 ;

# 1551 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"BC %sU", (struct ea *)( ( (((struct ea *)(& _au0__V46 ))-> _ea__O1.__C1_p = ((char *)_au3_cl -> _classdef_string )), ((((struct
# 1551 ""
ea *)(& _au0__V46 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
continue ;
} }
else 
# 1555 ""
(_type_tsizeof ( (struct type *)_au3_cl ) );
if ((_au3_cl -> _classdef_csu == 36 )|| (_au3_cl -> _classdef_csu == 167 )){ 
# 1557 ""
error ( (char *)"C derived from union") ;
continue ;
}
if (_au1_in_union ){ 
# 1561 ""
error ( (char *)"derived union") ;
continue ;
}
if (_au2_l -> _node_base == 77 ){ 
# 1565 ""
if ((_classdef_has_ictor ( _au3_cl ) == 0 )&& ( _au3_cl -> _classdef_c_ctor ) ){ 
# 1566 ""
{
# 1566 ""

# 2182 ""
struct ea _au0__V47 ;

# 1566 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"virtualB%t has no defaultIr", (struct ea *)( ( (((struct ea *)(& _au0__V47 ))-> _ea__O1.__C1_p = ((char *)_au3_cl )), ((((struct ea *)(&
# 1566 ""
_au0__V47 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
continue ;
} }
_au2_l -> _basecl_next = _au2_vlist ;
_au2_vlist = _au2_l ;
}
else { 
# 1573 ""
if (_au2_ll == 0 ){ 
# 1574 ""
_au2_lll = _au2_l ;
_au2_l -> _basecl_next = 0 ;
}
else 
# 1578 ""
_au2_ll -> _basecl_next = _au2_l ;
_au2_ll = _au2_l ;
}
}
} if (_au2_ll ){ 
# 1583 ""
_au2_ll -> _basecl_next = _au2_vlist ;
_au0_this -> _classdef_baselist = _au2_lll ;
}
else 
# 1587 ""
_au0_this -> _classdef_baselist = _au2_vlist ;
_au2_lll = 0 ;
for(_au2_l = _au0_this -> _classdef_baselist ;_au2_l ;_au2_l = _au2_l -> _basecl_next ) { 
# 1590 ""
Pclass _au3_b ;

# 1590 ""
_au3_b = _au2_l -> _basecl_bclass ;
for(_au2_ll = _au0_this -> _classdef_baselist ;_au2_ll ;_au2_ll = _au2_ll -> _basecl_next ) 
# 1592 ""
if ((_au3_b != _au2_ll -> _basecl_bclass )&& _classdef_check_dup ( _au2_ll -> _basecl_bclass , _au3_b , _au2_l ->
# 1592 ""
_node_base ) ){ 
# 1593 ""
if (_au2_lll )
# 1594 ""
_au2_lll -> _basecl_next = _au2_l -> _basecl_next ;
else 
# 1596 ""
_au0_this -> _classdef_baselist = _au2_l -> _basecl_next ;
goto mmm ;
}
_au2_lll = _au2_l ;
mmm :;
}
for(_au2_l = _au0_this -> _classdef_baselist ;_au2_l ;_au2_l = _au2_l -> _basecl_next ) { 
# 1603 ""
Pclass _au3_b ;

# 1603 ""
_au3_b = _au2_l -> _basecl_bclass ;
for(_au2_ll = _au3_b -> _classdef_baselist ;_au2_ll ;_au2_ll = _au2_ll -> _basecl_next ) { 
# 1605 ""
if (_au2_ll -> _node_base == 77 ){ 
# 1606 ""
Pclass _au5_v ;

# 1606 ""
_au5_v = _au2_ll -> _basecl_bclass ;
{ Pbcl _au5_lll ;

# 1608 ""
struct basecl *_au0__Xthis__ctor_basecl ;

# 1607 ""
_au5_lll = _au0_this -> _classdef_baselist ;

# 1607 ""
for(;_au5_lll ;_au5_lll = _au5_lll -> _basecl_next ) 
# 1608 ""
if (_au5_lll -> _basecl_bclass == _au5_v )goto nnn ;
_au0_this -> _classdef_baselist = (struct basecl *)( (_au0__Xthis__ctor_basecl = 0 ), ( (_au0__Xthis__ctor_basecl = (struct basecl *)_new ( (long )(sizeof (struct basecl))) ),
# 1609 ""
( (_au0__Xthis__ctor_basecl -> _basecl_bclass = _au5_v ), ( (_au0__Xthis__ctor_basecl -> _basecl_next = _au0_this -> _classdef_baselist ), ( (_au0__Xthis__ctor_basecl -> _basecl_promoted = 0 ), ((_au0__Xthis__ctor_basecl )))
# 1609 ""
) ) ) ) ;
_au0_this -> _classdef_baselist -> _node_base = 77 ;
_au0_this -> _classdef_baselist -> _basecl_promoted = 1 ;
_au0_this -> _classdef_baselist -> _basecl_ppp = _au2_ll -> _basecl_ppp ;
}
}

# 1614 ""
nnn :;
}
}
_au2_ll = 0 ;
_au2_lll = 0 ;
_au2_l = _au0_this -> _classdef_baselist ;
_au0_this -> _classdef_baselist = 0 ;
_au2_vlist = 0 ;
for(;_au2_l ;_au2_l = _au2_lx ) { 
# 1623 ""
_au2_lx = _au2_l -> _basecl_next ;
if (_au2_l -> _node_base == 77 ){ 
# 1625 ""
if (_au2_vlist == 0 ){ 
# 1626 ""
_au2_vlist = _au2_l ;
_au2_l -> _basecl_next = 0 ;
}
else { 
# 1630 ""
Pclass _au5_lb ;
Pbcl _au5_v_prev ;

# 1630 ""
_au5_lb = _au2_l -> _basecl_bclass ;
_au5_v_prev = 0 ;
{ Pbcl _au5_vx ;

# 1632 ""
Pbcl _au5_v ;

# 1632 ""
_au5_v = _au2_vlist ;

# 1632 ""
for(;_au5_v ;_au5_v = _au5_vx ) { 
# 1633 ""
Pclass _au6_vb ;

# 1633 ""
_au6_vb = _au5_v -> _basecl_bclass ;
_au5_vx = _au5_v -> _basecl_next ;
if (_classdef_has_base ( _au5_lb , _au6_vb ) ){ 
# 1636 ""
_au2_l -> _basecl_next = _au5_v ;
if (_au5_v_prev )
# 1638 ""
_au5_v_prev -> _basecl_next = _au2_l ;
else 
# 1640 ""
_au2_vlist = _au2_l ;
break ;
}
if (_au5_vx == 0 ){ 
# 1644 ""
_au5_v -> _basecl_next = _au2_l ;
_au2_l -> _basecl_next = 0 ;
break ;
}
_au5_v_prev = _au5_v ;
}
}
}
}
else 
# 1652 ""
{ 
# 1653 ""
if (_au2_ll == 0 ){ 
# 1654 ""
_au2_lll = _au2_l ;
_au2_l -> _basecl_next = 0 ;
}
else 
# 1658 ""
_au2_ll -> _basecl_next = _au2_l ;
_au2_ll = _au2_l ;
}
}
if (_au2_ll ){ 
# 1663 ""
_au2_ll -> _basecl_next = _au2_vlist ;
_au0_this -> _classdef_baselist = _au2_lll ;
}
else 
# 1667 ""
_au0_this -> _classdef_baselist = _au2_vlist ;
for(_au2_l = _au0_this -> _classdef_baselist ;_au2_l ;_au2_l = _au2_l -> _basecl_next ) { 
# 1669 ""
Pclass _au3_cl ;

# 1669 ""
_au3_cl = _au2_l -> _basecl_bclass ;
if (_au2_l -> _node_base == 77 ){ 
# 1671 ""
_au0_this -> _classdef_c_xref |= 8;
_au1_dvirt += _au3_cl -> _classdef_virt_count ;
}
else { 
# 1675 ""
int _au4_ba ;

# 1675 ""
_au4_ba = _type_align ( (struct type *)_au3_cl ) ;
if (max_align < _au4_ba )max_align = _au4_ba ;
if (_au3_cl == _au0_this -> _classdef_baselist -> _basecl_bclass ){ 
# 1678 ""
_au1_boff = _au3_cl -> _classdef_real_size ;
{ int _au5_xtra ;

# 1679 ""
_au5_xtra = (_au1_boff % _au4_ba );
if (_au5_xtra )_au1_boff += (_au4_ba - _au5_xtra );
}
}
else 
# 1682 ""
{ 
# 1683 ""
int _au5_xtra ;

# 1683 ""
_au5_xtra = (_au1_boff % _au4_ba );
if (_au5_xtra )_au1_boff += (_au4_ba - _au5_xtra );
_au2_l -> _basecl_obj_offset = _au1_boff ;
_au1_boff += _au3_cl -> _classdef_obj_size ;
}
_au1_bvirt += _au3_cl -> _classdef_virt_count ;
}
if (_au3_cl -> _classdef_has_vvtab )_au0_this -> _classdef_has_vvtab = 1 ;
_au0_this -> _classdef_c_xref |= _au3_cl -> _classdef_c_xref ;
_au0_this -> _classdef_conv = merge_conv ( _au0_this -> _classdef_conv , _au3_cl -> _classdef_conv ) ;
}
}
( (_au0_this -> _classdef_memtbl -> _table_t_name = _au0_cname )) ;
{ int _au1_nmem ;
int _au1_fct_mem ;

# 1696 ""
_au1_nmem = 0 ;
_au1_fct_mem = 0 ;
{ { Pname _au2_m ;

# 1698 ""
_au2_m = _au0_this -> _classdef_mem_list ;

# 1698 ""
for(;_au2_m ;_au2_m = _au2_m -> _name_n_list ) { 
# 1699 ""
_au1_nmem ++ ;
if (_au2_m -> _expr__O4.__C4_tp && (_au2_m -> _expr__O4.__C4_tp -> _node_base == 108 ))_au1_fct_mem ++ ;
}
}
}

# 1703 ""
if (_au1_nmem )_table_grow ( _au0_this -> _classdef_memtbl , (_au1_nmem <= 2 )? 3 : _au1_nmem ) ;
( (cc ++ ), ((*cc )= (*(cc - 1 )))) ;
cc -> _dcl_context_not = _au0_cname ;
cc -> _dcl_context_cot = _au0_this ;
byte_offset = (_au1_usz = _au1_boff );
bit_offset = 0 ;
{ Pbase _au1_bt ;

# 1709 ""
_au1_bt = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )119 , _au0_cname ) ;
_au1_bt -> _basetype_b_table = _au0_this -> _classdef_memtbl ;
{ Ptype _au1_cct ;

# 1712 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1711 ""
_au1_cct = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 1711 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)_au1_bt )), ((_au0__Xthis__ctor_ptr ))) )
# 1711 ""
) ) ))) ;
if (strict_opt )(((struct ptr *)_au1_cct ))-> _ptr_rdo = 1 ;
_au0_this -> _classdef_this_type = (cc -> _dcl_context_tot = _au1_cct );
_au1_cct -> _node_permanent = 1 ;
_au1_bt -> _node_permanent = 1 ;
{ Pname _au1_px ;

# 1716 ""
Pname _au1_p ;

# 1836 ""
extern Ptable lcl_tbl ;

# 1716 ""
_au1_p = _au0_this -> _classdef_mem_list ;

# 1716 ""
for(;_au1_p ;_au1_p = _au1_px ) { 
# 1717 ""
_au1_px = _au1_p -> _name_n_list ;
switch (_au1_p -> _node_base ){ 
# 1719 ""
case 25 : 
# 1720 ""
_au1_scope = 25 ;
_au1_protect = 0 ;
goto prpr ;
case 174 : 
# 1724 ""
_au1_scope = 0 ;
_au1_protect = 0 ;
goto prpr ;
case 79 : 
# 1728 ""
_au1_scope = 0 ;
_au1_protect = 79 ;
prpr :
# 1731 ""
if (_au1_in_union ){ 
# 2182 ""
struct ea _au0__V48 ;

# 1731 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%k in unionD", (struct ea *)( ( (((struct ea *)(& _au0__V48 ))-> _ea__O1.__C1_i = ((long )_au1_p -> _node_base )), ((((struct
# 1731 ""
ea *)(& _au0__V48 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} continue ;
case 175 : 
# 1734 ""
{ 
# 1735 ""
char *_au4_qs ;
char *_au4_ms ;
TOK _au4_ppp ;

# 1742 ""
extern int ppbase ;

# 1735 ""
_au4_qs = _au1_p -> _name__O8.__C8_n_qualifier -> _expr__O5.__C5_string ;
_au4_ms = _au1_p -> _expr__O5.__C5_string ;
_au4_ppp = (_au1_scope ? 25 : (_au1_protect ? 79 : 174 ));
_au1_p -> _node_base = 85 ;
_au1_p -> _name_n_scope = _au1_scope ;
_au1_p -> _name_n_protect = _au1_protect ;
if (strcmp ( (char *)_au4_ms , (char *)_au4_qs ) == 0 )_au4_ms = "__ct";
;
ppbase = 25 ;
if (_classdef_is_base ( _au0_this , _au4_qs ) == 0 ){ 
# 1745 ""
{ 
# 2182 ""
struct ea _au0__V49 ;

# 2182 ""
struct ea _au0__V50 ;

# 2182 ""
struct ea _au0__V51 ;

# 1745 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%kQr %s not aBC of %s", (struct ea *)( ( (((struct ea *)(& _au0__V49 ))-> _ea__O1.__C1_i = ((long )_au4_ppp )), ((((struct ea *)(&
# 1745 ""
_au0__V49 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V50 ))-> _ea__O1.__C1_p = ((char *)_au4_qs )), ((((struct ea *)(&
# 1745 ""
_au0__V50 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V51 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _classdef_string )), ((((struct
# 1745 ""
ea *)(& _au0__V51 ))))) ) , (struct ea *)ea0 ) ;
continue ;
} }
{ extern int mex ;
extern Pclass mec ;
extern Pclass tcl ;
extern Pname me ;
extern Pfct mef ;
mex = 1 ;
tcl = (mec = _au0_this );
me = 0 ;
mef = 0 ;
_au0_this -> _classdef_c_body = 0 ;
{ Pname _au4_os ;

# 1758 ""
_au4_os = Cdcl ;
Cdcl = _au1_p ;
{ Pexpr _au4_ee ;

# 1760 ""
_au4_ee = _classdef_find_name ( _au0_this , _au4_ms , (struct classdef *)0 ) ;
Cdcl = _au4_os ;
_au0_this -> _classdef_c_body = 1 ;
while (_au4_ee && ((_au4_ee -> _node_base == 177 )|| (_au4_ee -> _node_base == 44 )))
# 1764 ""
_au4_ee = _au4_ee -> _expr__O7.__C7_mem ;
{ Pname _au4_mx ;

# 1765 ""
_au4_mx = (((struct name *)_au4_ee ));
if (_au4_mx == 0 ){ 
# 1767 ""
{ 
# 2182 ""
struct ea _au0__V52 ;

# 2182 ""
struct ea _au0__V53 ;

# 1767 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"C %s does not have aM %s", (struct ea *)( ( (((struct ea *)(& _au0__V52 ))-> _ea__O1.__C1_p = ((char *)_au4_qs )), ((((struct ea *)(&
# 1767 ""
_au0__V52 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V53 ))-> _ea__O1.__C1_p = ((char *)_au4_ms )), ((((struct ea *)(&
# 1767 ""
_au0__V53 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
continue ;
} }
if (_au4_mx -> _expr__O4.__C4_tp -> _node_base == 76 ){ 
# 1771 ""
{ 
# 2182 ""
struct ea _au0__V54 ;

# 2182 ""
struct ea _au0__V55 ;

# 1771 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"%k specification of overloaded%n", (struct ea *)( ( (((struct ea *)(& _au0__V54 ))-> _ea__O1.__C1_i = ((long )_au4_ppp )),
# 1771 ""
((((struct ea *)(& _au0__V54 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V55 ))-> _ea__O1.__C1_p = ((char *)_au4_mx )),
# 1771 ""
((((struct ea *)(& _au0__V55 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
continue ;
} }
{ TOK _au4_pp ;

# 1774 ""
_au4_pp = (_au4_mx -> _name_n_scope ? 25 : (_au4_mx -> _name_n_protect ? 79 : 174 ));
if (_au4_ppp != _au4_pp ){ 
# 1776 ""
{ 
# 2182 ""
struct ea _au0__V56 ;

# 2182 ""
struct ea _au0__V57 ;

# 2182 ""
struct ea _au0__V58 ;

# 1776 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au1_p -> _name_where , (char *)"%kM%n specified%k", (struct ea *)( ( (((struct ea *)(& _au0__V56 ))-> _ea__O1.__C1_i = ((long
# 1776 ""
)_au4_pp )), ((((struct ea *)(& _au0__V56 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V57 ))-> _ea__O1.__C1_p = ((char
# 1776 ""
*)_au4_mx )), ((((struct ea *)(& _au0__V57 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V58 ))-> _ea__O1.__C1_i = ((long
# 1776 ""
)_au4_ppp )), ((((struct ea *)(& _au0__V58 ))))) ) , (struct ea *)ea0 ) ;
continue ;
} }
_au1_p -> _name__O8.__C8_n_qualifier = _au4_mx ;
{ Pname _au4_m ;

# 1780 ""
_au4_m = _table_insert ( _au0_this -> _classdef_memtbl , _au1_p , (unsigned char )0 ) ;
_au4_m -> _node_base = 25 ;
if (Nold ){ 
# 2182 ""
struct ea _au0__V59 ;

# 1782 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"twoDs of CM%n", (struct ea *)( ( (((struct ea *)(& _au0__V59 ))-> _ea__O1.__C1_p = ((char *)_au1_p )), ((((struct ea *)(&
# 1782 ""
_au0__V59 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} continue ;
}
}
}
}
}
}
}
}

# 1786 ""
if (_au1_scope == 0 )_au1_st = 0 ;
if (_au1_p -> _expr__O4.__C4_tp -> _node_base == 108 ){ 
# 1788 ""
int _au3_ff ;
Pfct _au3_f ;
Pblock _au3_b ;

# 1788 ""
_au3_ff = 0 ;
_au3_f = (((struct fct *)_au1_p -> _expr__O4.__C4_tp ));
_au3_b = _au3_f -> _fct_body ;
_au3_f -> _fct_body = 0 ;
if (_au3_b )_au3_f -> _fct_f_inline = 1 ;
switch (_au1_p -> _name_n_sto ){ 
# 1794 ""
case 18 : 
# 1795 ""
_au3_ff = 1 ;
break ;
case 31 : 
# 1798 ""
_au3_f -> _fct_f_static = 1 ;
_au1_p -> _name_n_sto = 0 ;
break ;
case 2 : 
# 1802 ""
case 27 : 
# 1803 ""
case 14 : 
# 1804 ""
{ 
# 2182 ""
struct ea _au0__V60 ;

# 2182 ""
struct ea _au0__V61 ;

# 1804 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"M%n cannot be%k", (struct ea *)( ( (((struct ea *)(& _au0__V60 ))-> _ea__O1.__C1_p = ((char *)_au1_p )), ((((struct ea *)(&
# 1804 ""
_au0__V60 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V61 ))-> _ea__O1.__C1_i = ((long )_au1_p -> _name_n_sto )), ((((struct
# 1804 ""
ea *)(& _au0__V61 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_p -> _name_n_sto = 0 ;
} }
{ Pname _au3_m ;

# 1807 ""
_au3_m = _name_dcl ( _au1_p , _au0_this -> _classdef_memtbl , (unsigned char )_au1_scope ) ;
if (_au3_m == 0 )continue ;
if (_au3_m -> _expr__O6.__C6_n_initializer )_au0_this -> _classdef_c_abstract = 1 ;
if (_au3_ff == 0 )_au3_m -> _name_n_protect = _au1_protect ;
if (_au3_b ){ 
# 1812 ""
if (_au3_m -> _expr__O4.__C4_tp -> _type_defined & 3)
# 1813 ""
{ 
# 2182 ""
struct ea _au0__V62 ;

# 1813 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"two definitions of%n", (struct ea *)( ( (((struct ea *)(& _au0__V62 ))-> _ea__O1.__C1_p = ((char *)_au3_m )), ((((struct ea *)(&
# 1813 ""
_au0__V62 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1815 ""
(((struct fct *)_au3_m -> _expr__O4.__C4_tp ))-> _fct_body = _au3_b ;
}
if ((_au3_ff == 0 )&& (_au1_p -> _name_where . _loc_line != _au3_m -> _name_where . _loc_line ))
# 1818 ""
{ 
# 2182 ""
struct ea _au0__V63 ;

# 1818 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n cannot be redeclared inCD", (struct ea *)( ( (((struct ea *)(& _au0__V63 ))-> _ea__O1.__C1_p = ((char *)_au1_p )), ((((struct ea *)(&
# 1818 ""
_au0__V63 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
else 
# 1820 ""
{ 
# 1821 ""
Eppp = (_au1_scope ? _au1_scope : (_au1_protect ? _au1_protect : 0));
if (_au1_p -> _node_base == 123 ){ 
# 1823 ""
_name_dcl ( _au1_p , _au0_tbl , (unsigned char )_au1_scope ) ;
if (_au1_p -> _expr__O4.__C4_tp && ((((struct basetype *)_au1_p -> _expr__O4.__C4_tp ))-> _node_base != 119 )){ 
# 1825 ""
Pname _au5_n ;

# 1825 ""
_au5_n = _table_look ( gtbl , _au1_p -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if ((_au5_n && (_au0_this -> _classdef_lex_level == 0 ))&& (_au5_n -> _node_base != 123 ))
# 1827 ""
{ 
# 2182 ""
struct ea _au0__V64 ;

# 1827 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nredefined: identifier and typedef", (struct ea *)( ( (((struct ea *)(& _au0__V64 ))-> _ea__O1.__C1_p = ((char *)_au1_p )), ((((struct ea *)(&
# 1827 ""
_au0__V64 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _name_dcl_print ( _au1_p , (unsigned char )0 ) ;
}
continue ;
}

# 1831 ""
;
if (_au1_p -> _expr__O6.__C6_n_initializer ){ 
# 1833 ""
{ 
# 2182 ""
struct ea _au0__V65 ;

# 1833 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"Ir forM%n", (struct ea *)( ( (((struct ea *)(& _au0__V65 ))-> _ea__O1.__C1_p = ((char *)_au1_p )), ((((struct ea *)(&
# 1833 ""
_au0__V65 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au1_p -> _expr__O6.__C6_n_initializer = 0 ;
} }
;
if (_au0_this -> _classdef_lex_level && (_au1_p -> _expr__O4.__C4_tp -> _node_base == 110 ))lcl_tbl = _au0_tbl ;
{ Pname _au3_m ;

# 1838 ""
_au3_m = _name_dcl ( _au1_p , _au0_this -> _classdef_memtbl , (unsigned char )_au1_scope ) ;
lcl_tbl = 0 ;
Eppp = 0 ;
if (_au3_m == 0 )continue ;
_au3_m -> _name_n_protect = _au1_protect ;
if (_au3_m -> _name_n_stclass == 31 ){ 
# 1844 ""
extern Plist stat_mem_list ;

# 1845 ""
struct name_list *_au0__Xthis__ctor_name_list ;
if (_au1_in_union ){ 
# 2182 ""
struct ea _au0__V66 ;

# 1845 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"staticM%n in union", (struct ea *)( ( (((struct ea *)(& _au0__V66 ))-> _ea__O1.__C1_p = ((char *)_au3_m )), ((((struct ea *)(&
# 1845 ""
_au0__V66 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au3_m -> _name_n_sto = 14 ;
if (_au0_tbl == gtbl )stat_mem_list = (struct name_list *)( (_au0__Xthis__ctor_name_list = 0 ), ( (_au0__Xthis__ctor_name_list = (struct name_list *)_new ( (long )(sizeof (struct name_list)))
# 1847 ""
), ( (_au0__Xthis__ctor_name_list -> _name_list_f = _au3_m ), ( (_au0__Xthis__ctor_name_list -> _name_list_l = stat_mem_list ), ((_au0__Xthis__ctor_name_list ))) ) ) ) ;
# 1847 ""

# 1848 ""
if (_au3_m -> _expr__O6.__C6_n_initializer ){ 
# 2182 ""
struct ea _au0__V67 ;

# 1848 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"staticM%nWIr", (struct ea *)( ( (((struct ea *)(& _au0__V67 ))-> _ea__O1.__C1_p = ((char *)_au3_m )),
# 1848 ""
((((struct ea *)(& _au0__V67 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au1_in_union ){ 
# 1851 ""
if (_au1_usz < byte_offset )_au1_usz = byte_offset ;
byte_offset = 0 ;
}
}
}
}

# 1856 ""
if (_au1_st && (_au0_this -> _classdef_csu == 6 ))_au0_this -> _classdef_csu = 32 ;
if (_au1_in_union )byte_offset = _au1_usz ;
{ Pname _au1_ct ;
Pname _au1_dt ;
int _au1_i ;
extern int mex ;
int _au1_omex ;

# 1858 ""
_au1_ct = ( _au0_this -> _classdef_c_ctor ) ;
_au1_dt = ( _au0_this -> _classdef_c_dtor ) ;

# 1862 ""
_au1_omex = mex ;

# 1862 ""
mex = 0 ;
{ Pname _au1_on ;
Pname _au1_od ;

# 1863 ""
_au1_on = _classdef_has_oper ( _au0_this , (unsigned char )23 ) ;
_au1_od = _classdef_has_oper ( _au0_this , (unsigned char )9 ) ;
mex = _au1_omex ;
if (_au1_dt && (_au1_ct == 0 )){ 
# 2182 ""
struct ea _au0__V68 ;

# 2182 ""
struct ea _au0__V69 ;

# 1866 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%s has%n but noK", (struct ea *)( ( (((struct ea *)(& _au0__V68 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1866 ""
_classdef_string )), ((((struct ea *)(& _au0__V68 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V69 ))-> _ea__O1.__C1_p = ((char
# 1866 ""
*)_au1_dt )), ((((struct ea *)(& _au0__V69 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_on && (_au1_od == 0 )){ 
# 2182 ""
struct ea _au0__V70 ;

# 2182 ""
struct ea _au0__V71 ;

# 1867 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%s has%n but no operator delete()", (struct ea *)( ( (((struct ea *)(& _au0__V70 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1867 ""
_classdef_string )), ((((struct ea *)(& _au0__V70 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V71 ))-> _ea__O1.__C1_p = ((char
# 1867 ""
*)_au1_on )), ((((struct ea *)(& _au0__V71 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au1_od && (_au1_on == 0 )){ 
# 2182 ""
struct ea _au0__V72 ;

# 2182 ""
struct ea _au0__V73 ;

# 1868 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%s has%n but no operator new()", (struct ea *)( ( (((struct ea *)(& _au0__V72 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1868 ""
_classdef_string )), ((((struct ea *)(& _au0__V72 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V73 ))-> _ea__O1.__C1_p = ((char
# 1868 ""
*)_au1_od )), ((((struct ea *)(& _au0__V73 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if ((((_au1_dt == 0 )&& _au1_od )&& _au1_od )&& (_au1_od -> _expr__O7.__C7_n_table == _au0_this -> _classdef_memtbl ))_au1_make_dtor = 1 ;
{ Pname _au1_m ;

# 1870 ""
_au1_m = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;

# 1870 ""
for(;_au1_m ;_au1_m = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) { 
# 1871 ""
Ptype _au2_t ;

# 1871 ""
_au2_t = _au1_m -> _expr__O4.__C4_tp ;
if (_au2_t == 0 )continue ;
switch (_au2_t -> _node_base ){ 
# 1874 ""
default : 
# 1875 ""
if (((_au1_ct == 0 )&& (_au1_m -> _name_n_stclass != 13 ))&& (_au1_m -> _name_n_stclass != 31 ))
# 1877 ""
{
# 1877 ""

# 1878 ""
if (_type_is_ref ( _au2_t ) ){ 
# 2182 ""
struct ea _au0__V74 ;

# 2182 ""
struct ea _au0__V75 ;

# 1878 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"R%n inC %sWoutK", (struct ea *)( ( (((struct ea *)(& _au0__V74 ))-> _ea__O1.__C1_p = ((char *)_au1_m )), ((((struct ea *)(&
# 1878 ""
_au0__V74 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V75 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _classdef_string )), ((((struct
# 1878 ""
ea *)(& _au0__V75 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if ((_type_tconst ( _au2_t ) && (vec_const == 0 ))&& (_au1_m -> _name_n_evaluated == 0 ))
# 1882 ""
{ 
# 2182 ""
struct ea _au0__V76 ;

# 2182 ""
struct ea _au0__V77 ;

# 1882 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"const%n inC %sWoutK", (struct ea *)( ( (((struct ea *)(& _au0__V76 ))-> _ea__O1.__C1_p = ((char *)_au1_m )), ((((struct ea *)(&
# 1882 ""
_au0__V76 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V77 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _classdef_string )), ((((struct
# 1882 ""
ea *)(& _au0__V77 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
case 110 : 
# 1885 ""
break ;
case 108 : 
# 1887 ""
case 76 : 
# 1888 ""
case 6 : 
# 1889 ""
case 13 : 
# 1890 ""
continue ;
}
{ Pname _au2_cn ;

# 1892 ""
_au2_cn = _type_is_cl_obj ( _au2_t ) ;
if (_au2_cn == 0 )_au2_cn = cl_obj_vec ;
if (_au2_cn == 0 )continue ;
{ Pclass _au2_cl ;

# 1895 ""
_au2_cl = (((struct classdef *)_au2_cn -> _expr__O4.__C4_tp ));
_au0_this -> _classdef_c_xref |= _au2_cl -> _classdef_c_xref ;
if (( _au2_cl -> _classdef_c_ctor ) ){ 
# 1898 ""
if (_au1_m -> _name_n_stclass == 31 )
# 1899 ""
;
else if (_au1_in_union )
# 1901 ""
{ 
# 2182 ""
struct ea _au0__V78 ;

# 2182 ""
struct ea _au0__V79 ;

# 1901 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"M%n ofC%nWK in union", (struct ea *)( ( (((struct ea *)(& _au0__V78 ))-> _ea__O1.__C1_p = ((char *)_au1_m )), ((((struct ea *)(&
# 1901 ""
_au0__V78 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V79 ))-> _ea__O1.__C1_p = ((char *)_au2_cn )), ((((struct ea *)(&
# 1901 ""
_au0__V79 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au1_ct == 0 ){ 
# 1903 ""
if ((_au1_make_ctor == 0 )&& (_classdef_has_ictor ( _au2_cl ) == 0 ))
# 1904 ""
{ 
# 2182 ""
struct ea _au0__V80 ;
# 2182 ""

# 1904 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%t needs aK; it has aMWK requiringAs", (struct ea *)( ( (((struct ea *)(& _au0__V80 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1904 ""
_au0__V80 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_make_ctor = 1 ;
}
}
if (( _au2_cl -> _classdef_c_dtor ) ){ 
# 1909 ""
if (_au1_m -> _name_n_stclass == 31 )
# 1910 ""
;
else if (_au1_in_union )
# 1912 ""
{ 
# 2182 ""
struct ea _au0__V81 ;

# 2182 ""
struct ea _au0__V82 ;

# 1912 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"M%n ofC%nW destructor in union", (struct ea *)( ( (((struct ea *)(& _au0__V81 ))-> _ea__O1.__C1_p = ((char *)_au1_m )), ((((struct ea *)(&
# 1912 ""
_au0__V81 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V82 ))-> _ea__O1.__C1_p = ((char *)_au2_cn )), ((((struct ea *)(&
# 1912 ""
_au0__V82 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (_au1_dt == 0 )
# 1914 ""
_au1_make_dtor = 1 ;
}
}
}
}

# 1917 ""
if ((( _au0_this -> _classdef_c_dtor ) == 0 )&& (_au1_make_dtor == 0 )){ 
# 1918 ""
Pclass _au2_bcl ;

# 1918 ""
_au2_bcl = 0 ;
{ Pbcl _au2_b ;

# 1919 ""
_au2_b = _au0_this -> _classdef_baselist ;

# 1919 ""
for(;_au2_b ;_au2_b = _au2_b -> _basecl_next ) { 
# 1920 ""
switch (_au2_b -> _node_base ){ 
# 1921 ""
case 85 : 
# 1922 ""
if (_au2_bcl == 0 ){ 
# 1923 ""
Pname _au5_d ;

# 1923 ""
_au5_d = ( _au2_b -> _basecl_bclass -> _classdef_c_dtor ) ;
if (_au5_d == 0 )break ;
if (strict_opt == 0 ){ 
# 1926 ""
if ((_au5_d -> _name_n_scope == 25 )&& ((((struct fct *)_au5_d -> _expr__O4.__C4_tp ))-> _fct_f_virtual == 0 ))
# 1927 ""
{ 
# 1928 ""
_au2_bcl = _au2_b ->
# 1928 ""
_basecl_bclass ;
break ;
}
}
}
_au1_make_dtor = 1 ;
goto zbzb ;
case 77 : 
# 1936 ""
if (( _au2_b -> _basecl_bclass -> _classdef_c_dtor ) )_au1_make_dtor = 1 ;
goto zbzb ;
}
}
if (_au2_bcl )_au0_this -> _classdef_c_dtor = ( _au2_bcl -> _classdef_c_dtor ) ;
zbzb :;
}
}

# 1943 ""
if (_au1_make_dtor && (_au1_dt == 0 )){ 
# 1944 ""
Pname _au2_n ;
Pfct _au2_f ;

# 1946 ""
struct block *_au0__Xthis__ctor_block ;

# 1944 ""
_au2_n = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _classdef_string ) ;
_au2_f = (struct fct *)_fct__ctor ( (struct fct *)0 , (struct type *)defa_type , (struct name *)0 , (unsigned char )1 ) ;
_au2_f -> _fct_f_inline = 1 ;
_au2_n -> _expr__O4.__C4_tp = (struct type *)_au2_f ;
_au2_n -> _name_n_oper = 162 ;
_au1_dt = _name_dcl ( _au2_n , _au0_this -> _classdef_memtbl , (unsigned char )25 ) ;
_name__dtor ( _au2_n , 1) ;
(((struct fct *)_au1_dt -> _expr__O4.__C4_tp ))-> _fct_body = (struct block *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct
# 1951 ""
block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_block -> _stmt__O9.__C9_d =
# 1951 ""
((struct name *)0 )), ((_au0__Xthis__ctor_block ))) ) ) ;
_au1_dt = ( _au0_this -> _classdef_c_dtor ) ;
}
if (_au0_this -> _classdef_virt_count && (find_vptr ( _au0_this ) == 0 )){ 
# 1955 ""
extern Ptype Pvptr_type ;
Pname _au2_vp ;

# 1956 ""
_au2_vp = (struct name *)_name__ctor ( (struct name *)0 , "__vptr") ;
_au2_vp -> _expr__O4.__C4_tp = Pvptr_type ;
(_name_dcl ( _au2_vp , _au0_this -> _classdef_memtbl , (unsigned char )0 ) );
_name__dtor ( _au2_vp , 1) ;
_au0_this -> _classdef_c_xref |= 1;
}
else 
# 1963 ""
if (bit_offset )byte_offset += ((bit_offset / BI_IN_BYTE )+ 1 );
{ Pbcl _au1_b ;

# 1964 ""
_au1_b = _au0_this -> _classdef_baselist ;

# 1964 ""
for(;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1965 ""
if (_au1_b -> _node_base != 77 )continue ;
{ Pclass _au2_bcl ;

# 1966 ""
_au2_bcl = _au1_b -> _basecl_bclass ;
{ Pbcl _au2_bb ;

# 1967 ""
_au2_bb = _au0_this -> _classdef_baselist ;

# 1967 ""
for(;_au2_bb ;_au2_bb = _au2_bb -> _basecl_next ) 
# 1968 ""
if (_au2_bb -> _node_base == 85 ){ 
# 1969 ""
{ Pbcl _au3_l ;

# 1969 ""
_au3_l = _au2_bb -> _basecl_bclass -> _classdef_baselist ;

# 1969 ""
for(;_au3_l ;_au3_l = _au3_l -> _basecl_next ) 
# 1970 ""
if ((_au3_l -> _node_base == 77 )&& (_au3_l -> _basecl_bclass == _au2_bcl ))goto eee ;
}
}

# 1972 ""
{ 
# 1973 ""
if (_au0_this -> _classdef_obj_align < AL_WPTR )_au0_this -> _classdef_obj_align = AL_WPTR ;
if (max_align < AL_WPTR )max_align = AL_WPTR ;
{ int _au3_waste ;

# 1975 ""
_au3_waste = (byte_offset % AL_WPTR );
if (_au3_waste )byte_offset += (AL_WPTR - _au3_waste );
_au1_b -> _basecl_ptr_offset = (byte_offset + 1 );
byte_offset += (sizeof (int *));
}
}

# 1980 ""
eee :;
}
}
}

# 1982 ""
_au0_this -> _classdef_real_size = byte_offset ;
for(_au1_b = _au0_this -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1984 ""
if (_au1_b -> _node_base != 77 )continue ;
{ Pclass _au2_bcl ;

# 1985 ""
_au2_bcl = _au1_b -> _basecl_bclass ;
if (_au1_b -> _basecl_obj_offset = _classdef_has_allocated_base ( _au0_this , _au2_bcl ) )continue ;
{ int _au2_ba ;

# 1987 ""
_au2_ba = _type_align ( (struct type *)_au2_bcl ) ;
if (_au0_this -> _classdef_obj_align < _au2_ba )_au0_this -> _classdef_obj_align = _au2_ba ;
if (max_align < _au2_ba )max_align = _au2_ba ;
{ int _au2_waste ;

# 1990 ""
_au2_waste = (byte_offset % _au2_ba );
if (_au2_waste )byte_offset += (_au2_ba - _au2_waste );
_au1_b -> _basecl_obj_offset = byte_offset ;
_au1_b -> _basecl_allocated = 1 ;
byte_offset += _type_tsizeof ( (struct type *)_au2_bcl ) ;
}
}
}
}

# 1996 ""
if (byte_offset == 0 ){ 
# 1997 ""
Pname _au2_c ;

# 1997 ""
_au2_c = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'W' ) ) ;
_au2_c -> _expr__O4.__C4_tp = (struct type *)char_type ;
(_name_dcl ( _au2_c , _au0_this -> _classdef_memtbl , (unsigned char )0 ) );
_au0_this -> _classdef_real_size = (byte_offset = 1 );
}
if (byte_offset < SZ_STRUCT )byte_offset = SZ_STRUCT ;
{ int _au1_waste ;

# 2003 ""
_au1_waste = (byte_offset % max_align );
if (_au1_waste )byte_offset += (max_align - _au1_waste );
_au0_this -> _classdef_obj_size = byte_offset ;
_au0_this -> _classdef_obj_align = max_align ;
if (_classdef_all_virt ( _au0_this , _au0_this , (char *)0 , 1 , (unsigned char )0 ) ){ 
# 2008 ""
if (( _au0_this ->
# 2008 ""
_classdef_c_ctor ) == 0 )_au1_make_ctor = 1 ;
}
else if (_au0_this -> _classdef_has_vvtab )
# 2011 ""
error ( (char *)"virtualB: conflicting vtable initialization") ;
{ Pname _au1_hito ;

# 2012 ""
_au1_hito = ( _au0_this -> _classdef_c_itor ) ;
if (_au1_hito )_au0_this -> _classdef_c_xref |= 2;
if ((_au1_hito == 0 )&& (_au0_this -> _classdef_c_xref & 11)){ 
# 2015 ""
_au1_hito = _classdef_make_itor ( _au0_this , (int )0 ) ;
if (_au0_this -> _classdef_baselist ){ 
# 2017 ""
int _au3_mc ;

# 2017 ""
_au3_mc = 1 ;
{ Pbcl _au3_b ;

# 2018 ""
_au3_b = _au0_this -> _classdef_baselist ;

# 2018 ""
for(;_au3_b ;_au3_b = _au3_b -> _basecl_next ) { 
# 2019 ""
if (( _au3_b -> _basecl_bclass -> _classdef_c_ctor ) && (_classdef_has_ictor ( _au3_b -> _basecl_bclass ) ==
# 2019 ""
0 ))
# 2021 ""
_au3_mc = 0 ;
}
_au1_make_ctor = _au3_mc ;
}
}
else _au1_make_ctor = 1 ;
}
if ((_au0_this -> _classdef_c_ctor == 0 )&& (_au1_make_ctor == 0 )){ 
# 2029 ""
Pname _au2_btor ;
Pclass _au2_bc ;

# 2029 ""
_au2_btor = 0 ;
_au2_bc = 0 ;
{ Pbcl _au2_b ;

# 2031 ""
_au2_b = _au0_this -> _classdef_baselist ;

# 2031 ""
for(;_au2_b ;_au2_b = _au2_b -> _basecl_next ) { 
# 2032 ""
switch (_au2_b -> _node_base ){ 
# 2033 ""
case 85 : 
# 2034 ""
{ Pname _au5_c ;

# 2034 ""
_au5_c = ( _au2_b -> _basecl_bclass -> _classdef_c_ctor ) ;
if (_au5_c == 0 )break ;
if ((_au5_c -> _name_n_scope == 25 )&& (_au2_b == _au0_this -> _classdef_baselist )){ 
# 2037 ""
_au2_bc = _au2_b -> _basecl_bclass ;
_au2_btor = _classdef_has_ictor ( _au2_bc ) ;
break ;
}
}
case 77 : 
# 2043 ""
_au1_make_ctor = 1 ;
goto zaza ;
}
}
if (_au2_bc ){ 
# 2048 ""
if (_au2_btor )
# 2049 ""
_au1_make_ctor = 1 ;
else 
# 2051 ""
{ 
# 2182 ""
struct ea _au0__V83 ;

# 2182 ""
struct ea _au0__V84 ;

# 2051 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"K needed for %s, BC%t hasK", (struct ea *)( ( (((struct ea *)(& _au0__V83 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _classdef_string )), ((((struct
# 2051 ""
ea *)(& _au0__V83 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V84 ))-> _ea__O1.__C1_p = ((char *)_au2_bc )), ((((struct
# 2051 ""
ea *)(& _au0__V84 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
zaza :;
}
}

# 2055 ""
if (_au1_make_ctor && (_au1_ct == 0 )){ 
# 2056 ""
Pname _au2_n ;
Pfct _au2_f ;

# 2058 ""
struct block *_au0__Xthis__ctor_block ;

# 2056 ""
_au2_n = (struct name *)_name__ctor ( (struct name *)0 , _au0_this -> _classdef_string ) ;
_au2_f = (struct fct *)_fct__ctor ( (struct fct *)0 , (struct type *)defa_type , (struct name *)0 , (unsigned char )1 ) ;
_au2_f -> _fct_f_inline = 1 ;
_au2_n -> _expr__O4.__C4_tp = (struct type *)_au2_f ;
_au2_n -> _name_n_oper = 123 ;
_au1_ct = _name_dcl ( _au2_n , _au0_this -> _classdef_memtbl , (unsigned char )25 ) ;
_name__dtor ( _au2_n , 1) ;
(((struct fct *)_au1_ct -> _expr__O4.__C4_tp ))-> _fct_body = (struct block *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct
# 2063 ""
block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_block -> _stmt__O9.__C9_d =
# 2063 ""
((struct name *)0 )), ((_au0__Xthis__ctor_block ))) ) ) ;
}
_au0_this -> _type_defined |= 01 ;
if (ansi_opt ){ 
# 2067 ""
char *_au2_s ;

# 2067 ""
_au2_s = (((_au0_this -> _classdef_csu == 36 )|| (_au0_this -> _classdef_csu == 167 ))? "union": "struct");
fprintf ( out_file , (char *)"%s %s;", _au2_s , _au0_this -> _classdef_string ) ;
}
for(_au1_p = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_p ;_au1_p = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
# 2070 ""

# 2071 ""
Pfct _au2_f ;

# 2071 ""
_au2_f = (((struct fct *)_au1_p -> _expr__O4.__C4_tp ));
if (_au2_f == 0 )continue ;
switch (_au2_f -> _node_base ){ 
# 2074 ""
case 108 : 
# 2075 ""
if (_au1_hito && _au2_f -> _fct_argtype )fix_args ( _au2_f , _au0_this ) ;
if (_au1_p -> _name_n_oper == 161 )_au2_f -> _fct_s_returns = _au0_this -> _classdef_this_type ;
if (_au2_f -> _fct_body ){ 
# 2078 ""
_au1_p -> _name_n_sto = 31 ;
}
break ;
case 76 : 
# 2082 ""
{ Pgen _au4_g ;

# 2082 ""
_au4_g = (((struct gen *)_au2_f ));
{ Plist _au4_gl ;

# 2083 ""
_au4_gl = _au4_g -> _gen_fct_list ;

# 2083 ""
for(;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) { 
# 2084 ""
Pname _au5_n ;
Pfct _au5_f ;

# 2084 ""
_au5_n = _au4_gl -> _name_list_f ;
_au5_f = (((struct fct *)_au5_n -> _expr__O4.__C4_tp ));
if (_au1_hito && _au5_f -> _fct_argtype )fix_args ( _au5_f , _au0_this ) ;
if (_au5_n -> _name_n_oper == 161 )_au5_f -> _fct_s_returns = _au0_this -> _classdef_this_type ;
if (_au5_f -> _fct_body ){ 
# 2089 ""
_au5_n -> _name_n_sto = 31 ;
}
}
}
}
}
}

# 2095 ""
for(_au1_p = _table_get_mem ( _au0_this -> _classdef_memtbl , _au1_i = 1 ) ;_au1_p ;_au1_p = _table_get_mem ( _au0_this -> _classdef_memtbl , ++ _au1_i ) ) {
# 2095 ""

# 2096 ""
Pfct _au2_f ;

# 2096 ""
_au2_f = (((struct fct *)_au1_p -> _expr__O4.__C4_tp ));
if (_au2_f == 0 )continue ;
switch (_au2_f -> _node_base ){ 
# 2099 ""
case 108 : 
# 2100 ""
if (_au2_f -> _fct_body ){ 
# 2101 ""
_fct_dcl ( _au2_f , _au1_p ) ;
_name_simpl ( _au1_p ) ;
if (debug_opt )_name_dcl_print ( _au1_p , (unsigned char )0 ) ;
}
break ;
case 76 : 
# 2107 ""
{ Pgen _au4_g ;

# 2107 ""
_au4_g = (((struct gen *)_au2_f ));
{ Plist _au4_gl ;

# 2108 ""
_au4_gl = _au4_g -> _gen_fct_list ;

# 2108 ""
for(;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) { 
# 2109 ""
Pname _au5_n ;
Pfct _au5_f ;

# 2109 ""
_au5_n = _au4_gl -> _name_list_f ;
_au5_f = (((struct fct *)_au5_n -> _expr__O4.__C4_tp ));
if (_au5_f -> _fct_body ){ 
# 2112 ""
_fct_dcl ( _au5_f , _au5_n ) ;
_name_simpl ( _au5_n ) ;
if (debug_opt )_name_dcl_print ( _au1_p , (unsigned char )0 ) ;
}
}
}
}
}
}

# 2120 ""
byte_offset = _au1_byte_old ;
bit_offset = _au1_bit_old ;
max_align = _au1_max_old ;
( (cc -- )) ;
{ Plist _au1_fl ;

# 2177 ""
extern Pname statStat ;

# 2124 ""
_au1_fl = _au0_this -> _classdef_friend_list ;

# 2124 ""
for(;_au1_fl ;_au1_fl = _au1_fl -> _name_list_l ) { 
# 2125 ""
Pname _au2_p ;
Pfct _au2_f ;

# 2125 ""
_au2_p = _au1_fl -> _name_list_f ;
_au2_f = (((struct fct *)_au2_p -> _expr__O4.__C4_tp ));
switch (_au2_f -> _node_base ){ 
# 2128 ""
case 108 : 
# 2129 ""
if (_au1_hito && _au2_f -> _fct_argtype )fix_args ( _au2_f , _au0_this ) ;
if (_au2_f -> _fct_body && ((_au2_f -> _type_defined & 3)== 0 ))
# 2131 ""
{ 
# 2132 ""
_au2_p -> _name_n_sto = 31 ;
}
break ;
case 76 : 
# 2136 ""
{ Pgen _au4_g ;

# 2136 ""
_au4_g = (((struct gen *)_au2_f ));
{ Plist _au4_gl ;

# 2137 ""
_au4_gl = _au4_g -> _gen_fct_list ;

# 2137 ""
for(;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) { 
# 2138 ""
Pname _au5_n ;
Pfct _au5_f ;

# 2138 ""
_au5_n = _au4_gl -> _name_list_f ;
_au5_f = (((struct fct *)_au5_n -> _expr__O4.__C4_tp ));
if (_au1_hito && _au5_f -> _fct_argtype )fix_args ( _au5_f , _au0_this ) ;
if (_au5_f -> _fct_body && ((_au5_f -> _type_defined & 3)== 0 ))
# 2142 ""
{ 
# 2143 ""
_au5_n -> _name_n_sto = 31 ;
}
}
}
}
}
}

# 2149 ""
for(_au1_fl = _au0_this -> _classdef_friend_list ;_au1_fl ;_au1_fl = _au1_fl -> _name_list_l ) { 
# 2150 ""
Pname _au2_p ;
Pfct _au2_f ;

# 2150 ""
_au2_p = _au1_fl -> _name_list_f ;
_au2_f = (((struct fct *)_au2_p -> _expr__O4.__C4_tp ));
switch (_au2_f -> _node_base ){ 
# 2153 ""
case 108 : 
# 2154 ""
if (_au2_f -> _fct_body && ((_au2_f -> _type_defined & 3)== 0 ))
# 2155 ""
{ 
# 2156 ""
_fct_dcl ( _au2_f ,
# 2156 ""
_au2_p ) ;
_name_simpl ( _au2_p ) ;
if (debug_opt )_name_dcl_print ( _au2_p , (unsigned char )0 ) ;
}
break ;
case 76 : 
# 2162 ""
{ Pgen _au4_g ;

# 2162 ""
_au4_g = (((struct gen *)_au2_f ));
{ Plist _au4_gl ;

# 2163 ""
_au4_gl = _au4_g -> _gen_fct_list ;

# 2163 ""
for(;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) { 
# 2164 ""
Pname _au5_n ;
Pfct _au5_f ;

# 2164 ""
_au5_n = _au4_gl -> _name_list_f ;
_au5_f = (((struct fct *)_au5_n -> _expr__O4.__C4_tp ));
if (_au5_f -> _fct_body && ((_au5_f -> _type_defined & 3)== 0 ))
# 2167 ""
{ 
# 2168 ""
_fct_dcl ( _au5_f , _au5_n ) ;
_name_simpl ( _au5_n ) ;
if (debug_opt )_name_dcl_print ( _au2_p , (unsigned char )0 ) ;
}
}
}
}
}
}

# 2176 ""
if (_au0_tbl != gtbl )_classdef_simpl ( _au0_this ) ;
;
if (statStat && (strcmp ( (char *)statStat -> _expr__O5.__C5_string , (char *)_au0_this -> _classdef_string ) == 0 )){ 
# 2179 ""
_name_hide ( statStat ) ;
# 2179 ""

# 2180 ""
statStat = 0 ;
}
}
}
}
}
}
}
}
}
}
}
}
}
;

# 2183 ""
char _enumdef_dcl (_au0_this , _au0_n , _au0_tbl )
# 302 ""
struct enumdef *_au0_this ;

# 2183 ""
Pname _au0_n ;

# 2183 ""
Ptable _au0_tbl ;
{ 
# 2185 ""
Pname _au1_px ;
Pname _au1_p ;
Pbase _au1_b ;

# 2189 ""
int _au1_enum_count ;

# 2191 ""
int _au1_largest ;

# 2186 ""
_au1_p = _au0_this -> _enumdef_mem ;
_au1_b = (struct basetype *)_basetype__ctor ( (struct basetype *)0 , (unsigned char )121 , _au0_n ) ;
_au1_b -> _basetype_b_const = 1 ;
_au1_enum_count = 0 ;
_au0_this -> _enumdef_no_of_enumerators = _name_no_of_names ( _au0_this -> _enumdef_mem ) ;
_au1_largest = 0 ;
if (_au1_p == 0 )_au0_this -> _enumdef_mem = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'e' ) ) ;
# 2192 ""

# 2193 ""
for(;_au1_p ;_au1_p = _au1_px ) { 
# 2194 ""
_au1_px = _au1_p -> _name_n_list ;
if (_au1_p -> _expr__O6.__C6_n_initializer ){ 
# 2196 ""
Pexpr _au3_i ;

# 2198 ""
long _au3_ii ;

# 2196 ""
_au3_i = _expr_typ ( _au1_p -> _expr__O6.__C6_n_initializer , _au0_tbl ) ;
Neval = 0 ;
_au3_ii = _expr_eval ( _au3_i ) ;
if (largest_int < _au3_ii )error ( (char *)"long enumerator") ;
_au1_enum_count = (((int )_au3_ii ));
if (Neval ){ 
# 2228 ""
struct ea _au0__V85 ;

# 2201 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s", (struct ea *)( ( (((struct ea *)(& _au0__V85 ))-> _ea__O1.__C1_p = ((char *)Neval )), ((((struct ea *)(&
# 2201 ""
_au0__V85 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au3_i && (_au3_i -> _node_permanent == 0 ))_expr_del ( _au3_i ) ;
_au1_p -> _expr__O6.__C6_n_initializer = 0 ;
}
_au1_p -> _name_n_evaluated = 1 ;
_au1_largest |= _au1_enum_count ;
_au1_p -> _name_n_val = (_au1_enum_count ++ );
_au1_p -> _expr__O4.__C4_tp = (struct type *)_au1_b ;
{ Pname _au2_nn ;

# 2209 ""
_au2_nn = _table_insert ( _au0_tbl , _au1_p , (unsigned char )0 ) ;
if (Nold ){ 
# 2211 ""
if (_au2_nn -> _name_n_stclass == 13 ){ 
# 2212 ""
{ 
# 2228 ""
struct ea _au0__V86 ;

# 2212 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"enumerator%n declared twice", (struct ea *)( ( (((struct ea *)(& _au0__V86 ))-> _ea__O1.__C1_p = ((char *)_au2_nn )), ((((struct ea *)(&
# 2212 ""
_au0__V86 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else 
# 2215 ""
{ 
# 2228 ""
struct ea _au0__V87 ;

# 2215 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"incompatibleDs of%n", (struct ea *)( ( (((struct ea *)(& _au0__V87 ))-> _ea__O1.__C1_p = ((char *)_au2_nn )), ((((struct ea *)(&
# 2215 ""
_au0__V87 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else { 
# 2218 ""
_au2_nn -> _name_n_stclass = 13 ;
if (Eppp == 79 )
# 2220 ""
_au2_nn -> _name_n_protect = 79 ;
else if (Eppp == 25 )
# 2222 ""
_au2_nn -> _name_n_scope = 25 ;
}
_au1_p -> _expr__O5.__C5_string = _au2_nn -> _expr__O5.__C5_string ;
}
}

# 2226 ""
_au0_this -> _enumdef_e_type = int_type ;
_au0_this -> _type_defined |= 01 ;
}
;

/* the end */
