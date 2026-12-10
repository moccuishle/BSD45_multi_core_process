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
Ptable Scope ;
char *temp (_au0_vn , _au0_fn )char *_au0_vn ;

# 804 ""
Pname _au0_fn ;
{ 
# 806 ""
if ((((_au0_vn [0 ])!= '_' )|| ((_au0_vn [1 ])!= '_' ))|| ((_au0_vn [2 ])!= 'X' )){ 
# 807 ""
unsigned long _au2_a ;
unsigned long _au2_aa ;
int _au2_al ;

# 814 ""
int _au2_ll ;
char *_au2_s ;
register char *_au2_p ;

# 807 ""
_au2_a = (((unsigned long )_au0_fn -> _expr__O4.__C4_tp ));
_au2_aa = _au2_a ;
_au2_al = 0 ;
while (_au2_aa ){ 
# 811 ""
_au2_al ++ ;
_au2_aa >>= 5 ;
}
_au2_ll = strlen ( (char *)_au0_vn ) ;

# 814 ""
_au2_s = (((char *)_new ( (long )((sizeof (char ))* ((_au2_ll + _au2_al )+ 8 ))) ));

# 814 ""
_au2_p = _au2_s ;

# 817 ""
(*(_au2_p ++ ))= '_' ;
(*(_au2_p ++ ))= '_' ;
(*(_au2_p ++ ))= 'X' ;
strcpy ( _au2_p , (char *)_au0_vn ) ;
_au2_p += _au2_ll ;
(*(_au2_p ++ ))= '0' ;
(*(_au2_p ++ ))= '0' ;
while (_au2_a ){ 
# 825 ""
(*(_au2_p ++ ))= ("abcdefghijklmnopqrstuvwxyz012345"[_au2_a & 037 ]);
_au2_a >>= 5 ;
}
(*(_au2_p ++ ))= ('a' + (((((int )Scope ))>> 4 )& 15 ));
(*(_au2_p ++ ))= ('a' + (((((int )Scope ))>> 8 )& 15 ));
(*_au2_p )= '\0' ;
return _au2_s ;
}
else 
# 834 ""
return _au0_vn ;
}
;

# 836 ""
Pname dcl_local (_au0_scope , _au0_an , _au0_fn )Ptable _au0_scope ;

# 836 ""
Pname _au0_an ;

# 836 ""
Pname _au0_fn ;
{ 
# 846 ""
Pname _au1_cn ;
char *_au1_s ;
Pname _au1_nx ;
Ptype _au1_atp ;

# 868 ""
Pname _au1_r ;

# 838 ""
if (_au0_scope == 0 ){ 
# 839 ""
if (sti_tbl == 0 )sti_tbl = (struct table *)_table__ctor ( (struct table *)0 , (short )8 , gtbl , (struct
# 839 ""
name *)0 ) ;
_au0_scope = sti_tbl ;
}
if (_au0_an -> _name_n_stclass == 31 ){ 
# 843 ""
if (_au0_an -> _expr__O4.__C4_tp -> _node_base != 108 ){ 
# 883 ""
struct ea _au0__V12 ;

# 843 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"cannot expand inlineF with static%n", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)_au0_an )),
# 843 ""
((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} return _au0_an ;
}
_au1_cn = _au0_fn -> _expr__O7.__C7_n_table -> _table_t_name ;

# 846 ""
_au1_s = temp ( _au0_an -> _expr__O5.__C5_string , _au0_fn ) ;

# 846 ""
_au1_nx = (struct name *)_name__ctor ( (struct name *)0 , _au1_s ) ;

# 846 ""
_au1_atp = _au0_an -> _expr__O4.__C4_tp ;

# 850 ""
while (_au1_atp -> _node_base == 97 )_au1_atp = (((struct basetype *)_au1_atp ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au1_atp -> _node_base == 110 ){ 
# 852 ""
if (_au0_an -> _name_n_scope == 136 ){ 
# 853 ""
Pptr _au3_t ;

# 854 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 853 ""
_au3_t = (struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), (
# 853 ""
(_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = (((struct vec *)_au1_atp ))-> _pvtyp_typ ), ((_au0__Xthis__ctor_ptr ))) ) )
# 853 ""
) ;
_au1_nx -> _expr__O4.__C4_tp = (struct type *)_au3_t ;
}
else { 
# 857 ""
errorFI_PC__ ( (int )'s' , (char *)"cannot expand inlineF needing temporaryV of vectorT") ;
return _au0_an ;
}
}
else 
# 862 ""
_au1_nx -> _expr__O4.__C4_tp = _au1_atp ;
_au1_nx -> _expr__O4.__C4_tp -> _node_permanent = 1 ;
_au1_nx -> _name_n_used = _au0_an -> _name_n_used ;
_au1_nx -> _name_n_assigned_to = _au0_an -> _name_n_assigned_to ;
_au1_nx -> _name_n_addr_taken = _au0_an -> _name_n_addr_taken ;
_au1_nx -> _name_n_xref = _au0_an -> _name_n_xref ;
_au1_r = _table_look ( _au0_scope , _au1_nx -> _expr__O5.__C5_string , (unsigned char )0 ) ;
if (_au1_r ){ 
# 870 ""
if (_type_check ( _au1_r -> _expr__O4.__C4_tp , _au1_nx -> _expr__O4.__C4_tp , (unsigned char )0 ) )
# 871 ""
{ 
# 883 ""
struct ea _au0__V13 ;
# 883 ""
struct ea _au0__V14 ;

# 871 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"cannot expand inlineF %n with two local variables with the sameN (%s)", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)_au0_fn )),
# 871 ""
((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au0_an ->
# 871 ""
_expr__O5.__C5_string )), ((((struct ea *)(& _au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 873 ""
_au1_r = 0 ;
}
if (_au1_r == 0 ){ 
# 876 ""
_au1_r = _table_insert ( _au0_scope , _au1_nx , (unsigned char )0 ) ;
_au1_r -> _name_n_stclass = _au0_an -> _name_n_stclass ;
_au1_r -> _name_lex_level = _au0_an -> _name_lex_level ;
_name__dtor ( _au1_nx , 1) ;
_au1_r -> _name_where . _loc_line = 0 ;
}
return _au1_r ;
}
;

# 884 ""
int ck_cast (_au0_t1 , _au0_t2 )Ptype _au0_t1 ;

# 884 ""
Ptype _au0_t2 ;
{ 
# 886 ""
st :
# 887 ""
while (_au0_t1 -> _node_base == 97 )_au0_t1 = (((struct basetype *)_au0_t1 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
while (_au0_t2 -> _node_base == 97 )_au0_t2 = (((struct basetype *)_au0_t2 ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au0_t1 == _au0_t2 )return (int )0 ;
if (_au0_t1 -> _node_base != _au0_t2 -> _node_base )return 1 ;
switch (_au0_t1 -> _node_base ){ 
# 892 ""
case 158 : 
# 893 ""
case 125 : 
# 894 ""
{ _au0_t1 = (((struct ptr *)_au0_t1 ))-> _pvtyp_typ ;
if (_au0_t1 -> _node_base == 38 )return 1 ;
_au0_t2 = (((struct ptr *)_au0_t2 ))-> _pvtyp_typ ;
goto st ;
}
case 5 : 
# 900 ""
case 29 : 
# 901 ""
case 21 : 
# 902 ""
case 22 : 
# 903 ""
if ((((struct basetype *)_au0_t1 ))-> _basetype_b_unsigned != (((struct basetype *)_au0_t2 ))->
# 903 ""
_basetype_b_unsigned )return 1 ;
break ;
case 119 : 
# 906 ""
{ 
# 907 ""
Pname _au3_nn ;

# 907 ""
_au3_nn = (((struct basetype *)_au0_t1 ))-> _basetype_b_name ;
if ((((struct classdef *)_au3_nn -> _expr__O4.__C4_tp ))-> _classdef_csu == 36 )return (int )0 ;
if ((_au0_t2 -> _node_base == 119 )&& (_au3_nn -> _expr__O4.__C4_tp == (((struct basetype *)_au0_t2 ))-> _basetype_b_name -> _expr__O4.__C4_tp ))return (int )0 ;
return 1 ;
}
}
return (int )0 ;
}
;

# 915 ""
int makeCM (_au0_t )Ptype _au0_t ;
{ 
# 917 ""
while (_au0_t -> _node_base == 97 )
# 918 ""
_au0_t = (((struct basetype *)_au0_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
switch (_au0_t -> _node_base ){ 
# 920 ""
case 15 : 
# 921 ""
case 11 : 
# 922 ""
case 181 : 
# 923 ""
case 5 : 
# 924 ""
case 29 : 
# 925 ""
case
# 925 ""
21 : 
# 926 ""
case 22 : 
# 927 ""
case 121 : 
# 928 ""
return (int )0 ;
default : 
# 930 ""
return 1 ;
}
}
;

# 933 ""
static int ret_seen = 0 ;
Pstmt _stmt_expand (_au0_this )
# 675 ""
struct stmt *_au0_this ;

# 935 ""
{ 
# 936 ""
if (_au0_this == 0 ){ 
# 1112 ""
struct ea _au0__V15 ;

# 936 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"0->S::expand() for%n", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)expand_fn )),
# 936 ""
((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_this -> _stmt_memtbl ){ 
# 938 ""
register Ptable _au2_t ;
register int _au2_i ;
register Pname _au2_n ;

# 938 ""
_au2_t = _au0_this -> _stmt_memtbl ;

# 940 ""
for(_au2_n = _table_get_mem ( _au2_t , _au2_i = 1 ) ;_au2_n ;_au2_n = _table_get_mem ( _au2_t , ++ _au2_i ) ) { 
# 941 ""
if (_au2_n ->
# 941 ""
_name_n_stclass == 31 ){ 
# 942 ""
if (_au2_n -> _expr__O4.__C4_tp -> _node_base == 108 )continue ;
{ 
# 1112 ""
struct ea _au0__V16 ;

# 943 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"cannot expand inlineF with static%n", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char *)_au2_n )),
# 943 ""
((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au2_n -> _name_n_stclass = 2 ;
} }
_au2_n -> _name_where . _loc_line = 0 ;
}
}
if (expand_tbl ){ 
# 950 ""
Pexpr _au2_ee ;
if (_au0_this -> _stmt_memtbl ){ 
# 952 ""
int _au3_i ;
Pname _au3_n ;

# 953 ""
for(_au3_n = _table_get_mem ( _au0_this -> _stmt_memtbl , _au3_i = 1 ) ;_au3_n ;_au3_n = _table_get_mem ( _au0_this -> _stmt_memtbl , ++ _au3_i ) ) {
# 953 ""

# 954 ""
if ((_au3_n -> _node_base != 85 )|| (_au3_n -> _expr__O4.__C4_tp == (struct type *)any_type ))continue ;
if ((((_au0_this -> _node_base == 116 )&& (_au0_this -> _stmt_memtbl -> _table_real_block == _au0_this ))&& (_au3_n -> _name_lex_level < 2 ))&& ((((_au3_n -> _expr__O5.__C5_string [0 ])!= '_' )||
# 955 ""
((_au3_n -> _expr__O5.__C5_string [1 ])!= '_' ))|| ((_au3_n -> _expr__O5.__C5_string [2 ])!= 'X' )))
# 962 ""
continue ;
if (_au0_this -> _stmt_memtbl != scope )
# 964 ""
{ 
# 965 ""
Pname _au5_nn ;

# 965 ""
_au5_nn = dcl_local ( scope , _au3_n , expand_fn ) ;
_au5_nn -> _node_base = 85 ;
_au3_n -> _expr__O5.__C5_string = _au5_nn -> _expr__O5.__C5_string ;
}
else if ((_au3_n -> _expr__O4.__C4_tp -> _node_base != 108 )&& (_au3_n -> _expr__O4.__C4_tp -> _node_base != 76 )){ 
# 970 ""
_au3_n -> _expr__O5.__C5_string = temp ( _au3_n ->
# 970 ""
_expr__O5.__C5_string , expand_fn ) ;
_au3_n -> _name_where . _loc_line = 0 ;
}
}
}
switch (_au0_this -> _node_base ){ 
# 976 ""
default : 
# 977 ""
{ 
# 1112 ""
struct ea _au0__V17 ;

# 1112 ""
struct ea _au0__V18 ;

# 977 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"cannot expand inlineF%n with %kS in inline", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)expand_fn )),
# 977 ""
((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 977 ""
_node_base )), ((((struct ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (((struct stmt *)dummy ));
case 116 : 
# 980 ""
if (_au0_this -> _stmt_s_list ){ 
# 981 ""
_au2_ee = (((struct expr *)_stmt_expand ( _au0_this -> _stmt_s_list ) ));
if (_au0_this -> _stmt_s ){ 
# 983 ""
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , ((struct expr *)_stmt_expand ( _au0_this ->
# 983 ""
_stmt_s ) ), _au2_ee ) ;
_au2_ee -> _expr__O4.__C4_tp = _au2_ee -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
_au2_ee -> _node_permanent = 1 ;
}
return (((struct stmt *)_au2_ee ));
}
if (_au0_this -> _stmt_s )return _stmt_expand ( _au0_this -> _stmt_s ) ;
return (((struct stmt *)zero ));
case 166 : 
# 992 ""
_au2_ee = (_au0_this -> _stmt__O10.__C10_s2 ? (((struct expr *)_stmt_expand ( _au0_this -> _stmt__O10.__C10_s2 ) )): (((struct expr *)0 )));
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au0_this -> _stmt_s ? (((struct expr *)_stmt_expand ( _au0_this -> _stmt_s )
# 993 ""
)): (((struct expr *)0 )), _au2_ee ) ;
_au2_ee -> _expr__O4.__C4_tp = _au2_ee -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
if (_au0_this -> _stmt_s_list ){ 
# 996 ""
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_ee , ((struct expr *)_stmt_expand (
# 996 ""
_au0_this -> _stmt_s_list ) )) ;
_au2_ee -> _expr__O4.__C4_tp = _au2_ee -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
}
_au2_ee -> _node_permanent = 1 ;
return (((struct stmt *)_au2_ee ));
case 28 : 
# 1002 ""
ret_seen = 1 ;
_au0_this -> _stmt_s_list = 0 ;
if (_au0_this -> _stmt__O10.__C10_e == 0 )
# 1005 ""
_au2_ee = zero ;
else { 
# 1007 ""
_au2_ee = _expr_expand ( _au0_this -> _stmt__O10.__C10_e ) ;
{ Ptype _au4_tt ;

# 1009 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1008 ""
_au4_tt = (((struct fct *)expand_fn -> _expr__O4.__C4_tp ))-> _fct_returns ;
if (_au4_tt == 0 )_au4_tt = (((struct fct *)expand_fn -> _expr__O4.__C4_tp ))-> _fct_returns ;
if ((_au4_tt != _au2_ee -> _expr__O4.__C4_tp )&& ck_cast ( _au4_tt , _au2_ee -> _expr__O4.__C4_tp ) )_au2_ee = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), (
# 1010 ""
( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au2_ee , (struct expr *)0 )
# 1010 ""
)) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au4_tt )), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
}

# 1012 ""
return (((struct stmt *)_au2_ee ));
case 72 : 
# 1014 ""
if ((_au0_this -> _stmt__O10.__C10_e == 0 )|| (_au0_this -> _stmt__O10.__C10_e == dummy ))
# 1015 ""
_au2_ee = zero ;
else { 
# 1017 ""
if (_au0_this -> _stmt__O10.__C10_e -> _node_base == 111 )_au0_this -> _stmt__O10.__C10_e = _au0_this -> _stmt__O10.__C10_e -> _expr__O5.__C5_e1 ;
_au2_ee = _expr_expand ( _au0_this -> _stmt__O10.__C10_e ) ;
}
case 1 : 
# 1021 ""
if (_au0_this -> _stmt_s_list ){ 
# 1022 ""
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_ee ,
# 1022 ""
((struct expr *)_stmt_expand ( _au0_this -> _stmt_s_list ) )) ;
_au2_ee -> _expr__O4.__C4_tp = _au2_ee -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
_au2_ee -> _node_permanent = 1 ;
}
return (((struct stmt *)_au2_ee ));
case 20 : 
# 1028 ""
{ 
# 1029 ""
int _au4_ors ;

# 1031 ""
Pexpr _au4_qq ;
int _au4_ret1 ;

# 1036 ""
int _au4_ret2 ;

# 1042 ""
Ptype _au4_t1 ;
Ptype _au4_t2 ;

# 1048 ""
Pname _au4_c1 ;
Pname _au4_c2 ;
int _au4_z1 ;
int _au4_z2 ;

# 1029 ""
_au4_ors = ret_seen ;
ret_seen = 0 ;
_au4_qq = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )68 , ((struct expr *)_stmt_expand ( _au0_this -> _stmt_s ) ), (struct
# 1031 ""
expr *)0 ) ;

# 1031 ""
_au4_ret1 = ret_seen ;

# 1033 ""
ret_seen = 0 ;
_au4_qq -> _expr__O7.__C7_cond = _expr_expand ( _au0_this -> _stmt__O10.__C10_e ) ;
_au4_qq -> _expr__O6.__C6_e2 = (_au0_this -> _stmt__O11.__C11_else_stmt ? (((struct expr *)_stmt_expand ( _au0_this -> _stmt__O11.__C11_else_stmt ) )): zero );
_au4_ret2 = ret_seen ;
if ((_au4_ret1 + _au4_ret2 )&& _au0_this -> _stmt_s_list ){ 
# 1038 ""
{ 
# 1112 ""
struct ea _au0__V19 ;

# 1038 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"cannot expand inlineF%n with S after \"return\"", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)expand_fn )),
# 1038 ""
((((struct ea *)(& _au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
ret_seen = 0 ;
} }
ret_seen += _au4_ors ;
_au4_t1 = _au4_qq -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;

# 1042 ""
_au4_t2 = _au4_qq -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;

# 1044 ""
if (_au4_t1 && (_au4_t1 -> _node_base == 108 ))
# 1045 ""
_au4_t1 = ((((struct fct *)_au4_t1 ))-> _fct_s_returns ? (((struct fct *)_au4_t1 ))-> _fct_s_returns : (((struct fct *)_au4_t1 ))-> _fct_returns );
# 1045 ""

# 1046 ""
if (_au4_t2 && (_au4_t2 -> _node_base == 108 ))
# 1047 ""
_au4_t2 = ((((struct fct *)_au4_t2 ))-> _fct_s_returns ? (((struct fct *)_au4_t2 ))-> _fct_s_returns : (((struct fct *)_au4_t2 ))-> _fct_returns );
# 1047 ""

# 1048 ""
_au4_c1 = (_au4_t1 ? _type_is_cl_obj ( _au4_t1 ) : (((struct name *)0 )));

# 1048 ""
_au4_c2 = (_au4_t2 ? _type_is_cl_obj ( _au4_t2 ) : (((struct name *)0 )));

# 1048 ""
_au4_z1 = (_au4_c1 && (_au4_c1 != _au4_c2 ));

# 1048 ""
_au4_z2 = (_au4_c2 && (_au4_c1 != _au4_c2 ));

# 1052 ""
if ((((((_au4_c1 == 0 )&& (_au4_c2 == 0 ))&& _au4_t1 )&& _au4_t2 )&& _type_check ( _au4_t2 , _au4_t1 , (unsigned char )70 ) )&&
# 1052 ""
_type_check ( _au4_t1 , _au4_t2 , (unsigned char )70 ) )
# 1057 ""
{ 
# 1058 ""
_au4_z1 = makeCM ( _au4_t1 ) ;
_au4_z2 = makeCM ( _au4_t2 ) ;
if ((_au4_z1 && _au4_ret1 )|| (_au4_z2 && _au4_ret2 ))
# 1061 ""
errorFI_PC__ ( (int )'s' , (char *)"cannot expand inlineF with return in ifS") ;
}
if (_au4_t1 && (_au4_z1 == 0 )){ 
# 1067 ""
_au4_z1 = (((_type_is_ptr_or_ref ( _au4_t1 ) && _au4_t2 )&& _type_is_ptr_or_ref ( _au4_t2 ) )&& _type_check ( _au4_t1 ,
# 1067 ""
_au4_t2 , (unsigned char )0 ) );
}
if (_au4_z1 ){ 
# 1070 ""
Pexpr _au5_v ;

# 1071 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1070 ""
_au5_v = (struct expr *)(((_au4_z2 == 0 )&& _type_is_ptr_or_ref ( _au4_t2 ) )? ( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ),
# 1070 ""
(_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , zero , (struct expr *)0 ) )) , (
# 1070 ""
(_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au4_t2 )), ((_au0__Xthis__ctor_cast ))) ) ) : (((struct cast *)zero )));
_au4_qq -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au4_qq -> _expr__O5.__C5_e1 , _au5_v ) ;
_au4_qq -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp = _au4_qq -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
}
if (_au4_z2 ){ 
# 1075 ""
Pexpr _au5_v ;

# 1076 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1075 ""
_au5_v = (struct expr *)(((_au4_z1 == 0 )&& _type_is_ptr_or_ref ( _au4_t1 ) )? ( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ),
# 1075 ""
(_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , zero , (struct expr *)0 ) )) , (
# 1075 ""
(_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au4_t1 )), ((_au0__Xthis__ctor_cast ))) ) ) : (((struct cast *)zero )));
_au4_qq -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au4_qq -> _expr__O6.__C6_e2 , _au5_v ) ;
_au4_qq -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp = _au4_qq -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
}
if (_au0_this -> _stmt_s_list ){ 
# 1080 ""
_au4_qq = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au4_qq , ((struct expr *)_stmt_expand (
# 1080 ""
_au0_this -> _stmt_s_list ) )) ;
_au4_qq -> _expr__O4.__C4_tp = _au4_qq -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
}
else 
# 1084 ""
_au4_qq -> _expr__O4.__C4_tp = _au4_qq -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
_au4_qq -> _node_permanent = 1 ;
return (((struct stmt *)_au4_qq ));
}
} }
}
_au0_this -> _stmt_where . _loc_line = 0 ;
switch (_au0_this -> _node_base ){ 
# 1092 ""
default : 
# 1093 ""
if (_au0_this -> _stmt__O10.__C10_e )_au0_this -> _stmt__O10.__C10_e = _expr_expand ( _au0_this -> _stmt__O10.__C10_e ) ;
break ;
case 166 : 
# 1096 ""
if (_au0_this -> _stmt__O10.__C10_s2 )_au0_this -> _stmt__O10.__C10_s2 = _stmt_expand ( _au0_this -> _stmt__O10.__C10_s2 ) ;
break ;
case 116 : 
# 1099 ""
break ;
case 16 : 
# 1101 ""
if (_au0_this -> _stmt__O11.__C11_for_init )_au0_this -> _stmt__O11.__C11_for_init = _stmt_expand ( _au0_this -> _stmt__O11.__C11_for_init ) ;
if (_au0_this -> _stmt__O9.__C9_e2 )_au0_this -> _stmt__O9.__C9_e2 = _expr_expand ( _au0_this -> _stmt__O9.__C9_e2 ) ;
case 1 : 
# 1104 ""
break ;
case 28 : 
# 1106 ""
{ 
# 1112 ""
struct ea _au0__V20 ;

# 1112 ""
struct ea _au0__V21 ;

# 1106 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"cannot expand inlineF%n with %kS", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)expand_fn )),
# 1106 ""
((((struct ea *)(& _au0__V20 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1106 ""
_node_base )), ((((struct ea *)(& _au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_au0_this -> _stmt_s )_au0_this -> _stmt_s = _stmt_expand ( _au0_this -> _stmt_s ) ;
if (_au0_this -> _stmt_s_list )_au0_this -> _stmt_s_list = _stmt_expand ( _au0_this -> _stmt_s_list ) ;
_au0_this -> _node_permanent = 1 ;
return _au0_this ;
}
;

# 1113 ""
Pexpr _expr_expand (_au0_this )
# 557 ""
struct expr *_au0_this ;

# 1114 ""
{ 
# 1115 ""
if (_au0_this == 0 )errorFI_PC__ ( (int )'i' , (char *)"E::expand(0)") ;
switch (_au0_this -> _node_base ){ 
# 1117 ""
case 85 : 
# 1118 ""
if (expand_tbl && ((((struct name *)_au0_this ))-> _name_n_scope == 108 )){ 
# 1119 ""
Pname _au3_n ;
char *_au3_s ;

# 1122 ""
Pname _au3_cn ;

# 1119 ""
_au3_n = (((struct name *)_au0_this ));
_au3_s = _au3_n -> _expr__O5.__C5_string ;
if ((((_au3_s [0 ])== '_' )&& ((_au3_s [1 ])== '_' ))&& ((_au3_s [2 ])== 'X' ))break ;
_au3_cn = expand_fn -> _expr__O7.__C7_n_table -> _table_t_name ;
_au3_n -> _expr__O5.__C5_string = temp ( _au3_s , expand_fn ) ;
}
case 144 : 
# 1126 ""
case 82 : 
# 1127 ""
case 83 : 
# 1128 ""
case 84 : 
# 1129 ""
case 150 : 
# 1130 ""
case 151 : 
# 1131 ""
case 152 :
# 1131 ""

# 1132 ""
case 81 : 
# 1133 ""
case 86 : 
# 1134 ""
case 165 : 
# 1135 ""
case 169 : 
# 1136 ""
case 177 : 
# 1137 ""
break ;
case 168 : 
# 1139 ""
if (expand_tbl && (_au0_this -> _expr__O5.__C5_e1 == 0 )){ 
# 1140 ""
int _au3_ors ;

# 1142 ""
Pname _au3_fn ;
Pfct _au3_f ;

# 1140 ""
_au3_ors = ret_seen ;
ret_seen = 0 ;
_au3_fn = _au0_this -> _expr__O7.__C7_il -> _iline_fct_name ;

# 1142 ""
_au3_f = (((struct fct *)_au3_fn -> _expr__O4.__C4_tp ));

# 1144 ""
if (_au3_f -> _fct_f_expr == 0 )
# 1146 ""
{ 
# 1171 ""
struct ea _au0__V22 ;

# 1171 ""
struct ea _au0__V23 ;

# 1146 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"cannot expand value-returning inline%n with call of non-value-returning inline%n", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)expand_fn )),
# 1146 ""
((((struct ea *)(& _au0__V22 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au3_fn )),
# 1146 ""
((((struct ea *)(& _au0__V23 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} ret_seen = _au3_ors ;
}
break ;
case 30 : 
# 1151 ""
case 113 : 
# 1152 ""
if (_au0_this -> _expr__O7.__C7_tp2 )_au0_this -> _expr__O7.__C7_tp2 -> _node_permanent = 1 ;
goto rrr ;
case 68 : 
# 1155 ""
_au0_this -> _expr__O7.__C7_cond = _expr_expand ( _au0_this -> _expr__O7.__C7_cond ) ;
default : 
# 1157 ""
if (_au0_this -> _expr__O6.__C6_e2 )_au0_this -> _expr__O6.__C6_e2 = _expr_expand ( _au0_this -> _expr__O6.__C6_e2 ) ;
case 44 : 
# 1159 ""
case 45 : 
# 1160 ""
rrr :
# 1161 ""
if (_au0_this -> _expr__O5.__C5_e1 )_au0_this -> _expr__O5.__C5_e1 = _expr_expand ( _au0_this -> _expr__O5.__C5_e1 ) ;
break ;
}
switch (_au0_this -> _node_base ){ 
# 1165 ""
case 71 : 
# 1166 ""
case 147 : 
# 1167 ""
if (_au0_this -> _expr__O4.__C4_tp == 0 )_au0_this -> _expr__O4.__C4_tp = _au0_this -> _expr__O6.__C6_e2 ->
# 1167 ""
_expr__O4.__C4_tp ;
}
_au0_this -> _node_permanent = 1 ;
return _au0_this ;
}
;

# 1172 ""
int nin = 0 ;
bit _expr_not_simple (_au0_this )
# 557 ""
struct expr *_au0_this ;

# 1174 ""
{ 
# 1175 ""
int _au1_s ;
switch (_au0_this -> _node_base ){ 
# 1177 ""
default : 
# 1178 ""
return (unsigned char )2 ;
case 85 : 
# 1180 ""
if ((nin == 0 )&& ((((struct name *)_au0_this ))-> _expr__O7.__C7_n_table == gtbl ))return (unsigned char )2 ;
case 86 : 
# 1182 ""
case 150 : 
# 1183 ""
case 151 : 
# 1184 ""
case 82 : 
# 1185 ""
case 84 : 
# 1186 ""
case 83 : 
# 1187 ""
case 81 :
# 1187 ""

# 1188 ""
return (unsigned char )0 ;
case 177 : 
# 1190 ""
return _expr_not_simple ( _au0_this -> _expr__O7.__C7_mem ) ;
case 30 : 
# 1192 ""
return (unsigned char )(((_au0_this -> _expr__O5.__C5_e1 == 0 )|| (_au0_this -> _expr__O5.__C5_e1 == dummy ))? (((unsigned int )0 )):
# 1192 ""
(((unsigned int )_expr_not_simple ( _au0_this -> _expr__O5.__C5_e1 ) )));
case 145 : 
# 1194 ""
case 112 : 
# 1195 ""
return _expr_not_simple ( _au0_this -> _expr__O6.__C6_e2 ) ;
case 113 : 
# 1197 ""
case 45 : 
# 1198 ""
case 44 : 
# 1199 ""
return _expr_not_simple ( _au0_this -> _expr__O5.__C5_e1 ) ;
case 107 : 
# 1201 ""
case 46 : 
# 1202 ""
case 47 : 
# 1203 ""
return _expr_not_simple ( _au0_this -> _expr__O6.__C6_e2 ) ;
case 111 : 
# 1205 ""
_au1_s = _expr_not_simple ( _au0_this -> _expr__O5.__C5_e1 ) ;
if (1 < _au1_s )return (unsigned char )2 ;
if (_au0_this -> _expr__O6.__C6_e2 == 0 )return (unsigned char )_au1_s ;
return (unsigned char )(_au1_s |= _expr_not_simple ( _au0_this -> _expr__O6.__C6_e2 ) );
case 50 : 
# 1210 ""
case 51 : 
# 1211 ""
case 53 : 
# 1212 ""
case 54 : 
# 1213 ""
case 55 : 
# 1214 ""
case 56 : 
# 1215 ""
case 57 :
# 1215 ""

# 1216 ""
case 52 : 
# 1217 ""
case 65 : 
# 1218 ""
case 64 : 
# 1219 ""
case 58 : 
# 1220 ""
case 59 : 
# 1221 ""
case 60 : 
# 1222 ""
case 61 :
# 1222 ""

# 1223 ""
case 62 : 
# 1224 ""
case 63 : 
# 1225 ""
case 66 : 
# 1226 ""
case 67 : 
# 1227 ""
case 71 : 
# 1228 ""
_au1_s = _expr_not_simple ( _au0_this -> _expr__O5.__C5_e1 )
# 1228 ""
;
if (1 < _au1_s )return (unsigned char )2 ;
return (unsigned char )(_au1_s |= _expr_not_simple ( _au0_this -> _expr__O6.__C6_e2 ) );
case 68 : 
# 1232 ""
_au1_s = _expr_not_simple ( _au0_this -> _expr__O7.__C7_cond ) ;
if (1 < _au1_s )return (unsigned char )2 ;
_au1_s |= _expr_not_simple ( _au0_this -> _expr__O5.__C5_e1 ) ;
if (1 < _au1_s )return (unsigned char )2 ;
return (unsigned char )(_au1_s |= _expr_not_simple ( _au0_this -> _expr__O6.__C6_e2 ) );
case 169 : 
# 1238 ""
if (curr_icall ){ 
# 1239 ""
Pname _au3_n ;
int _au3_argno ;
Pin _au3_il ;

# 1239 ""
_au3_n = (((struct name *)_au0_this ));
_au3_argno = (((int )_au3_n -> _name_n_val ));
for(_au3_il = curr_icall ;_au3_il ;_au3_il = _au3_il -> _iline_i_next ) 
# 1242 ""
if (_au3_n -> _expr__O7.__C7_n_table == _au3_il -> _iline_i_table )goto aok ;
goto bok ;
aok :
# 1245 ""
return (unsigned char )((_au3_il -> _iline_i_args [_au3_argno ]). _ia_local ? (((unsigned int )0 )): (((unsigned int )_expr_not_simple ( (_au3_il -> _iline_i_args [_au3_argno ]).
# 1245 ""
_ia_arg ) )));
}
bok :{ 
# 1270 ""
struct ea _au0__V24 ;

# 1247 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"expand aname%n", (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)_au0_this )),
# 1247 ""
((((struct ea *)(& _au0__V24 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 147 : 
# 1249 ""
case 157 : 
# 1250 ""
case 23 : 
# 1251 ""
case 184 : 
# 1252 ""
case 109 : 
# 1253 ""
case 146 : 
# 1254 ""
case 168 :
# 1254 ""

# 1255 ""
case 70 : 
# 1256 ""
case 48 : 
# 1257 ""
case 49 : 
# 1258 ""
case 126 : 
# 1259 ""
case 127 : 
# 1260 ""
case 128 : 
# 1261 ""
case 129 :
# 1261 ""

# 1262 ""
case 130 : 
# 1263 ""
case 131 : 
# 1264 ""
case 132 : 
# 1265 ""
case 133 : 
# 1266 ""
case 134 : 
# 1267 ""
case 135 : 
# 1268 ""
return (unsigned
# 1268 ""
char )2 ;
} }
}
;

# 1271 ""
extern char uninline ();
extern Pstmt del_list ;
extern Pstmt break_del_list ;
extern Pstmt continue_del_list ;
extern Pname curr_fct ;
extern Pexpr init_list ;
extern Pname make_default_ctor ();
char expand_itor (_au0_cl )Pclass _au0_cl ;
{ 
# 1280 ""
Pexpr _au1_s2 ;
Pstmt _au1_s5 ;
Pstmt _au1_s6 ;
Pstmt _au1_s7 ;
Pname _au1_s8 ;
Pexpr _au1_s9 ;

# 1280 ""
_au1_s2 = curr_expr ;
_au1_s5 = del_list ;
_au1_s6 = break_del_list ;
_au1_s7 = continue_del_list ;
_au1_s8 = curr_fct ;
_au1_s9 = init_list ;
(_classdef_make_itor ( _au0_cl , 1 ) );
curr_expr = _au1_s2 ;
del_list = _au1_s5 ;
break_del_list = _au1_s6 ;
continue_del_list = _au1_s7 ;
curr_fct = _au1_s8 ;
init_list = _au1_s9 ;
}
;

# 1294 ""
Pexpr _fct_expand (_au0_this , _au0_fn , _au0_scope , _au0_ll )
# 472 ""
struct fct *_au0_this ;

# 1294 ""
Pname _au0_fn ;

# 1294 ""
Ptable _au0_scope ;

# 1294 ""
Pexpr _au0_ll ;
{ 
# 1320 ""
Pin _au1_il ;
Pexpr _au1_ic ;
int _au1_ns ;
Pname _au1_an ;

# 1328 ""
Pname _au1_at ;

# 1331 ""
int _au1_i ;
int _au1_not_simple ;
Pname _au1_n ;

# 1335 ""
Pexpr _au2_ee ;

# 1345 ""
int _au2_s ;

# 1346 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 1296 ""
Scope = _au0_scope ;
if (_au0_this -> _fct_f_inline == 77 ){ 
# 1298 ""
Pexpr _au2_s1 ;

# 1298 ""
_au2_s1 = _au0_this -> _fct_last_expanded ;
expand_itor ( _au0_this -> _fct_memof ) ;
_au0_this -> _fct_last_expanded = _au2_s1 ;
_au0_this = (((struct fct *)_au0_fn -> _expr__O4.__C4_tp ));
if ((_au0_this -> _fct_f_inline == 0 )&& _au0_this -> _fct_f_imeasure ){ 
# 1303 ""
uninline ( _au0_fn ) ;
return (struct expr *)0 ;
}
}
if (((((_au0_this -> _fct_body == 0 )&& (_au0_this -> _fct_f_expr == 0 ))|| ((_au0_this -> _type_defined & 02 )== 0 ))|| ((((struct fct *)_au0_fn -> _expr__O4.__C4_tp ))->
# 1307 ""
_fct_body -> _stmt_memtbl == _au0_scope ))|| (_au0_this -> _fct_f_inline > 1 ))
# 1311 ""
{ 
# 1312 ""
if (warning_opt ){ 
# 1490 ""
struct ea _au0__V25 ;

# 1312 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"cannot inline%n in thisE", (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char *)_au0_fn )),
# 1312 ""
((((struct ea *)(& _au0__V25 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if ((_au0_fn -> _name_n_addr_taken ++ )== 0 )_name_dcl_print ( _au0_fn , (unsigned char )0 ) ;
return (struct expr *)0 ;
}
if (_au0_fn -> _name_n_oper == 161 ){ 
# 1317 ""
Pclass _au2_cl ;

# 1317 ""
_au2_cl = (((struct classdef *)_au0_fn -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ));
if (_au2_cl -> _classdef_c_body == 3 )_classdef_print_all_vtbls ( _au2_cl , _au2_cl ) ;
}
_au1_il = (((struct iline *)_new ( (long )(sizeof (struct iline ))) ));

# 1320 ""
_au1_ic = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 1320 ""
((unsigned char )168 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)0 )),
# 1320 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;

# 1320 ""
_au1_ns = 0 ;

# 1323 ""
for(_au1_an = _au0_this -> _fct_f_args ;_au1_an ;_au1_an = _au1_an -> _name_n_list ) _au1_ns ++ ;
_au1_il -> _iline_fct_name = _au0_fn ;
_au1_il -> _iline_i_args = (((struct ia *)_new ( (long )((sizeof (struct ia ))* (_au1_il -> _iline_i_slots = _au1_ns ))) ));
_au1_ic -> _expr__O7.__C7_il = _au1_il ;
_au1_ic -> _expr__O4.__C4_tp = (_au0_this -> _fct_s_returns ? _au0_this -> _fct_s_returns : _au0_this -> _fct_returns );
_au1_at = _au0_this -> _fct_f_args ;
_au0_this -> _fct_f_inline ++ ;
if (_au1_at )_au1_il -> _iline_i_table = _au1_at -> _expr__O7.__C7_n_table ;
_au1_i = 0 ;

# 1331 ""
_au1_not_simple = 0 ;

# 1333 ""
for(_au1_n = _au1_at ;_au1_n ;( (_au1_n = _au1_n -> _name_n_list ), (_au1_i ++ )) ) { 
# 1334 ""
if (_au0_ll == 0 ){ 
# 1490 ""
struct ea _au0__V26 ;
# 1490 ""

# 1334 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"F::expand(%n):AX", (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char *)_au0_fn )),
# 1334 ""
((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} ;
if (_au0_ll -> _node_base == 140 ){ 
# 1337 ""
_au2_ee = _au0_ll -> _expr__O5.__C5_e1 ;
_au0_ll = _au0_ll -> _expr__O6.__C6_e2 ;
}
else { 
# 1341 ""
_au2_ee = _au0_ll ;
_au0_ll = 0 ;
}
(_au1_il -> _iline_i_args [_au1_i ]). _ia_local = 0 ;
;
{ Pname _au2_m ;

# 1346 ""
_au2_m = _au1_at ;

# 1346 ""
for(;_au2_m ;_au2_m = _au2_m -> _name_n_list ) { 
# 1347 ""
Pptr _au3_p ;
if (_au1_n != _au2_m ){ 
# 1349 ""
if (_au3_p = _type_is_ptr_or_ref ( _au2_m -> _expr__O4.__C4_tp ) )
# 1350 ""
if ((_type_check ( (struct type *)_au3_p , _au1_n -> _expr__O4.__C4_tp ,
# 1350 ""
(unsigned char )0 ) == 0 )|| (_type_check ( _au3_p -> _pvtyp_typ , _au1_n -> _expr__O4.__C4_tp , (unsigned char )0 ) ==
# 1350 ""
0 ))goto zxc ;
}
}
if (((_au1_n -> _name_n_assigned_to == 11111 )&& (_au2_ee != zero ))&& (_expr_not_simple ( _au2_ee ) == 0 ))
# 1356 ""
;
else if (_au1_n -> _name_n_addr_taken || _au1_n -> _name_n_assigned_to )
# 1358 ""
goto zxc ;
else if (_au2_s = _expr_not_simple ( _au2_ee ) ){ 
# 1360 ""
if ((1 < _au2_s )|| (1 < _au1_n -> _name_n_used ))
# 1361 ""
{ 
# 1362 ""
zxc :
# 1363 ""
if (_au0_this ->
# 1363 ""
_fct_last_expanded && (_au0_this -> _fct_last_expanded == curr_expr )){ 
# 1364 ""
_au0_this -> _fct_f_inline -- ;
_delete ( (char *)_au1_il -> _iline_i_args ) ;
_delete ( (char *)_au1_il ) ;
if ((_au0_fn -> _name_n_addr_taken ++ )== 0 )_name_dcl_print ( _au0_fn , (unsigned char )0 ) ;
return (struct expr *)0 ;
}
{ Pname _au4_nn ;

# 1370 ""
_au4_nn = dcl_local ( _au0_scope , _au1_n , _au0_fn ) ;
_au4_nn -> _node_base = 85 ;
(_au1_il -> _iline_i_args [_au1_i ]). _ia_local = _au4_nn ;
++ _au1_not_simple ;
}
}
}

# 1376 ""
(_au1_il -> _iline_i_args [_au1_i ]). _ia_arg = _au2_ee ;
(_au1_il -> _iline_i_args [_au1_i ]). _ia_tp = _au1_n -> _expr__O4.__C4_tp ;
}
}

# 1379 ""
{ Ptable _au1_tbl ;

# 1447 ""
Pstmt _au2_ss ;

# 1379 ""
_au1_tbl = _au0_this -> _fct_body -> _stmt_memtbl ;
if (_au0_this -> _fct_f_expr ){ 
# 1381 ""
char _au2_loc_var ;

# 1400 ""
Pexpr _au2_ex ;

# 1381 ""
_au2_loc_var = 0 ;
for(_au1_n = _table_get_mem ( _au1_tbl , _au1_i = 1 ) ;_au1_n ;_au1_n = _table_get_mem ( _au1_tbl , ++ _au1_i ) ) { 
# 1383 ""
if (((_au1_n ->
# 1383 ""
_node_base == 85 )&& ((_au1_n -> _expr__O4.__C4_tp -> _node_base != 108 )&& (_au1_n -> _expr__O4.__C4_tp -> _node_base != 76 )))&& ((_au1_n -> _name_n_used || _au1_n -> _name_n_assigned_to )||
# 1383 ""
_au1_n -> _name_n_addr_taken ))
# 1385 ""
{ 
# 1386 ""
if (_au0_this -> _fct_last_expanded && (_au0_this -> _fct_last_expanded == curr_expr )){ 
# 1387 ""
_au0_this -> _fct_f_inline -- ;
_delete ( (char *)_au1_il -> _iline_i_args ) ;
_delete ( (char *)_au1_il ) ;
if ((_au0_fn -> _name_n_addr_taken ++ )== 0 )_name_dcl_print ( _au0_fn , (unsigned char )0 ) ;
return (struct expr *)0 ;
}
{ Pname _au4_nn ;

# 1393 ""
_au4_nn = dcl_local ( _au0_scope , _au1_n , _au0_fn ) ;
_au4_nn -> _node_base = 85 ;
_au1_n -> _expr__O5.__C5_string = _au4_nn -> _expr__O5.__C5_string ;
_au2_loc_var ++ ;
}
}
}

# 1399 ""
if (_au1_i || _au2_loc_var )_au0_this -> _fct_last_expanded = curr_expr ;
;
if (_au1_not_simple ){ 
# 1402 ""
Pexpr _au3_etail ;

# 1402 ""
_au3_etail = (_au2_ex = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , (struct expr *)0 , (struct expr *)0 ) );
# 1402 ""

# 1403 ""
for(_au1_i = 0 ;_au1_i < _au1_il -> _iline_i_slots ;_au1_i ++ ) { 
# 1404 ""
Pname _au4_n ;

# 1404 ""
_au4_n = (_au1_il -> _iline_i_args [_au1_i ]). _ia_local ;
if (_au4_n == 0 )continue ;
{ Pexpr _au4_e ;

# 1406 ""
_au4_e = (_au1_il -> _iline_i_args [_au1_i ]). _ia_arg ;
if ((_au4_n -> _name_n_used || _au4_n -> _name_n_assigned_to )|| _au4_n -> _name_n_addr_taken )
# 1409 ""
{ 
# 1410 ""
extern Pexpr mptr_assign ();
Pptr _au5_p1 ;
Pptr _au5_p2 ;

# 1411 ""
_au5_p1 = _type_is_ptr ( _au4_n -> _expr__O4.__C4_tp ) ;
_au5_p2 = (_au4_e -> _expr__O4.__C4_tp ? _type_is_ptr ( _au4_e -> _expr__O4.__C4_tp ) : (((struct ptr *)0 )));
if ((_au5_p1 && _au5_p1 -> _ptr_memof )&& (_au5_p1 != _au5_p2 )){ 
# 1414 ""
switch (_au4_e -> _node_base ){ 
# 1415 ""
case 71 : 
# 1416 ""
case 147 : 
# 1417 ""
_au4_e ->
# 1417 ""
_expr__O6.__C6_e2 = mptr_assign ( (struct expr *)_au4_n , _au4_e -> _expr__O6.__C6_e2 ) ;
break ;
default : 
# 1420 ""
_au4_e = mptr_assign ( (struct expr *)_au4_n , _au4_e ) ;
}
_au3_etail -> _expr__O5.__C5_e1 = _au4_e ;
}
else 
# 1425 ""
_au3_etail -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au4_n , _au4_e ) ;
# 1425 ""
}
else 
# 1428 ""
_au3_etail -> _expr__O5.__C5_e1 = _au4_e ;
if (-- _au1_not_simple )
# 1430 ""
_au3_etail = (_au3_etail -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , (struct expr *)0 ,
# 1430 ""
(struct expr *)0 ) );
else 
# 1432 ""
break ;
}
}

# 1434 ""
_au3_etail -> _expr__O6.__C6_e2 = _au0_this -> _fct_f_expr ;
}
else 
# 1437 ""
_au2_ex = _au0_this -> _fct_f_expr ;
_au1_ic -> _expr__O5.__C5_e1 = _au2_ex ;
}
else { 
# 1441 ""
for(_au1_n = _table_get_mem ( _au1_tbl , _au1_i = 1 ) ;_au1_n ;_au1_n = _table_get_mem ( _au1_tbl , ++ _au1_i ) ) {
# 1441 ""

# 1442 ""
if ((_au1_n -> _node_base == 85 )&& ((_au1_n -> _name_n_used || _au1_n -> _name_n_assigned_to )|| _au1_n -> _name_n_addr_taken ))
# 1443 ""
{ 
# 1444 ""
_au1_n -> _expr__O5.__C5_string = temp ( _au1_n ->
# 1444 ""
_expr__O5.__C5_string , _au0_fn ) ;
}
}
;
if (_au1_not_simple ){ 
# 1449 ""
_au0_this -> _fct_last_expanded = curr_expr ;
{ Pstmt _au3_st ;

# 1451 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1450 ""
_au3_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1450 ""
((unsigned char )72 ), curloc , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = ((struct expr *)0 )), ((_au0__Xthis__ctor_estmt )))
# 1450 ""
) ) ;
_au3_st -> _stmt_where . _loc_line = 0 ;
{ Pstmt _au3_stail ;

# 1453 ""
struct block *_au0__Xthis__ctor_block ;

# 1452 ""
_au3_stail = _au3_st ;
for(_au1_i = 0 ;_au1_i < _au1_il -> _iline_i_slots ;_au1_i ++ ) { 
# 1454 ""
Pname _au4_n ;

# 1454 ""
_au4_n = (_au1_il -> _iline_i_args [_au1_i ]). _ia_local ;
if (_au4_n == 0 )continue ;
{ Pexpr _au4_e ;
Pptr _au4_p1 ;
Pptr _au4_p2 ;
extern Pexpr mptr_assign ();

# 1460 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1456 ""
_au4_e = (_au1_il -> _iline_i_args [_au1_i ]). _ia_arg ;
_au4_p1 = _type_is_ptr ( _au4_n -> _expr__O4.__C4_tp ) ;
_au4_p2 = _type_is_ptr ( _au4_e -> _expr__O4.__C4_tp ) ;

# 1460 ""
if ((_au4_p1 && _au4_p1 -> _ptr_memof )&& (_au4_p1 != _au4_p2 )){ 
# 1461 ""
switch (_au4_e -> _node_base ){ 
# 1462 ""
case 71 : 
# 1463 ""
case 147 : 
# 1464 ""
_au4_e ->
# 1464 ""
_expr__O6.__C6_e2 = mptr_assign ( (struct expr *)_au4_n , _au4_e -> _expr__O6.__C6_e2 ) ;
break ;
default : 
# 1467 ""
_au4_e = mptr_assign ( (struct expr *)_au4_n , _au4_e ) ;
}
_au3_stail -> _stmt__O10.__C10_e = _au4_e ;
}
else 
# 1472 ""
_au3_stail -> _stmt__O10.__C10_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au4_n , _au4_e ) ;
# 1472 ""

# 1473 ""
if (-- _au1_not_simple ){ 
# 1474 ""
_au3_stail = (_au3_stail -> _stmt_s_list = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ),
# 1474 ""
(_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), curloc , ((struct stmt *)0 )) )) , (
# 1474 ""
(_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = ((struct expr *)0 )), ((_au0__Xthis__ctor_estmt ))) ) ) );
_au3_stail -> _stmt_where . _loc_line = 0 ;
}
else 
# 1478 ""
break ;
}
}

# 1480 ""
_au3_stail -> _stmt_s_list = (struct stmt *)_au0_this -> _fct_body ;
_au2_ss = (struct stmt *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct block *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_block ),
# 1481 ""
(unsigned char )116 , curloc , _au3_st ) )) , ( (_au0__Xthis__ctor_block -> _stmt__O9.__C9_d = ((struct name *)0 )), ((_au0__Xthis__ctor_block ))) )
# 1481 ""
) ;
_au2_ss -> _stmt_where . _loc_line = 0 ;
}
}
}
else 
# 1485 ""
_au2_ss = (struct stmt *)_au0_this -> _fct_body ;
_au1_ic -> _expr__O6.__C6_e2 = (((struct expr *)_au2_ss ));
}
_au0_this -> _fct_f_inline -- ;
return _au1_ic ;
}
}
;

/* the end */
