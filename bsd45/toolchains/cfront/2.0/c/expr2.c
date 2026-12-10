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
char _name_assign (_au0_this )
# 641 ""
struct name *_au0_this ;

# 832 ""
{ 
# 833 ""
if ((_au0_this -> _name_n_assigned_to ++ )== 0 ){ 
# 834 ""
switch (_au0_this -> _name_n_scope ){ 
# 835 ""
case 108 : 
# 836 ""
if (_au0_this -> _name_n_used &&
# 836 ""
(_au0_this -> _name_n_addr_taken == 0 )){ 
# 837 ""
Ptype _au4_t ;

# 837 ""
_au4_t = _au0_this -> _expr__O4.__C4_tp ;
ll :
# 839 ""
switch (_au4_t -> _node_base ){ 
# 840 ""
case 97 : 
# 841 ""
_au4_t = (((struct basetype *)_au4_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 841 ""
goto ll ;
case 110 : 
# 843 ""
break ;
default : 
# 845 ""
if (curr_loop )
# 846 ""
{ 
# 853 ""
struct ea _au0__V12 ;

# 846 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'w' , & _au0_this -> _name_where , (char *)"%n may have been used before set", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))->
# 846 ""
_ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
# 846 ""
;
} else 
# 848 ""
{ 
# 853 ""
struct ea _au0__V13 ;

# 848 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'w' , & _au0_this -> _name_where , (char *)"%n used before set", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))->
# 848 ""
_ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
# 848 ""
;
} }
}
}
}
}
;

# 854 ""
int ignore_const = 0 ;
static int is_dataMemPtr ();
int _expr_lval (_au0_this , _au0_oper )
# 557 ""
struct expr *_au0_this ;

# 856 ""
TOK _au0_oper ;
{ 
# 858 ""
register Pexpr _au1_ee ;
register Pname _au1_n ;
int _au1_deref ;
char *_au1_es ;

# 858 ""
_au1_ee = _au0_this ;

# 860 ""
_au1_deref = 0 ;

# 862 ""
switch (_au0_oper ){ 
# 863 ""
case 112 : 
# 864 ""
case 145 : _au1_es = "address of";

# 864 ""
break ;
case 111 : _au1_es = "dereference of";

# 865 ""
break ;
case 48 : _au1_es = "increment of";

# 866 ""
goto def ;
case 49 : _au1_es = "decrement of";

# 867 ""
goto def ;
default : _au1_es = "assignment to";
def :
# 870 ""
if ((ignore_const == 0 )&& _type_tconst ( _au0_this -> _expr__O4.__C4_tp ) ){ 
# 871 ""
if (_au0_oper ){ 
# 872 ""
if (_au0_this -> _node_base == 85 ){ 
# 873 ""
if
# 873 ""
(vec_const && ((((struct name *)_au0_this ))-> _name_n_scope == 136 ))break ;
{ 
# 1105 ""
struct ea _au0__V14 ;

# 1105 ""
struct ea _au0__V15 ;

# 874 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s constant%n", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au1_es )), ((((struct ea *)(&
# 874 ""
_au0__V14 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 874 ""
_au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else 
# 877 ""
{ 
# 1105 ""
struct ea _au0__V16 ;

# 877 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s constant", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char *)_au1_es )), ((((struct ea *)(&
# 877 ""
_au0__V16 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
return (int )0 ;
}
}
for(;;) { 
# 883 ""
switch (_au1_ee -> _node_base ){ 
# 884 ""
default : 
# 885 ""
defa :
# 886 ""
if (_au1_deref == 0 ){ 
# 887 ""
if (_au0_oper ){ 
# 1105 ""
struct ea _au0__V17 ;
# 1105 ""
struct ea _au0__V18 ;

# 887 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s%k (not an lvalue)", (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)_au1_es )), ((((struct ea *)(&
# 887 ""
_au0__V17 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_i = ((long )_au1_ee -> _node_base )), ((((struct
# 887 ""
ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} return (int )0 ;
}
return 1 ;
case 86 : 
# 892 ""
case 84 : 
# 893 ""
case 82 : 
# 894 ""
case 83 : 
# 895 ""
if (_au0_oper ){ 
# 1105 ""
struct ea _au0__V19 ;

# 895 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s numeric constant", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)_au1_es )), ((((struct ea *)(&
# 895 ""
_au0__V19 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} return (int )0 ;
case 81 : 
# 898 ""
if (_au0_oper ){ 
# 1105 ""
struct ea _au0__V20 ;

# 898 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%s string constant", (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)_au1_es )),
# 898 ""
((((struct ea *)(& _au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} return 1 ;
case 113 : 
# 901 ""
switch (_au0_oper ){ 
# 902 ""
case 0 : 
# 903 ""
case 112 : 
# 904 ""
case 145 : 
# 905 ""
case 111 : 
# 906 ""
goto defa ;
# 906 ""

# 907 ""
default : 
# 908 ""
if ((_au1_ee -> _expr__O4.__C4_tp -> _node_base == 125 )&& is_dataMemPtr ( _au1_ee ) )
# 910 ""
{ 
# 911 ""
Pexpr _au5_te ;
_au5_te = _au1_ee -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ;
if (_au5_te -> _node_base == 145 )
# 914 ""
_au5_te = _au5_te -> _expr__O6.__C6_e2 ;
if (_au5_te -> _node_base == 85 ){ 
# 916 ""
Ptype _au6_pt ;

# 916 ""
_au6_pt = _au5_te -> _expr__O4.__C4_tp ;
if (_au6_pt -> _node_base == 125 )
# 918 ""
_au6_pt = (((struct ptr *)_au6_pt ))-> _pvtyp_typ ;
if (_type_tconst ( _au6_pt ) )
# 920 ""
{ 
# 1105 ""
struct ea _au0__V21 ;

# 1105 ""
struct ea _au0__V22 ;

# 920 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%sCMP of const%n", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char *)_au1_es )), ((((struct ea *)(&
# 920 ""
_au0__V21 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)_au5_te )), ((((struct ea *)(&
# 920 ""
_au0__V22 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} return (int )0 ;
}
}
goto defa ;
}
case 111 : 
# 927 ""
{ 
# 928 ""
Pexpr _au4_ee1 ;

# 928 ""
_au4_ee1 = _au1_ee -> _expr__O5.__C5_e1 ;
switch (_au4_ee1 -> _node_base ){ 
# 930 ""
case 112 : 
# 931 ""
return 1 ;
case 147 : 
# 933 ""
case 71 : 
# 934 ""
if ((_au4_ee1 -> _expr__O6.__C6_e2 -> _node_base == 145 )|| (_au4_ee1 -> _expr__O6.__C6_e2 -> _node_base == 112 ))
# 936 ""
return 1 ;
# 936 ""

# 937 ""
goto defaa ;
case 68 : 
# 939 ""
if (((_au4_ee1 -> _expr__O5.__C5_e1 -> _node_base == 145 )|| (_au4_ee1 -> _expr__O5.__C5_e1 -> _node_base == 112 ))&& ((_au4_ee1 -> _expr__O6.__C6_e2 -> _node_base ==
# 939 ""
145 )|| (_au4_ee1 -> _expr__O6.__C6_e2 -> _node_base == 112 )))
# 943 ""
return 1 ;
default : 
# 945 ""
defaa :
# 946 ""
_au1_ee = _au4_ee1 ;
_au1_deref = 1 ;
}
break ;
}
case 68 : 
# 952 ""
{ int _au4_x1 ;
int _au4_x2 ;

# 952 ""
_au4_x1 = _expr_lval ( _au1_ee -> _expr__O5.__C5_e1 , (unsigned char )(_au1_deref ? (((unsigned int )0 )): (((unsigned int )_au0_oper )))) ;
# 952 ""

# 953 ""
_au4_x2 = _expr_lval ( _au1_ee -> _expr__O6.__C6_e2 , (unsigned char )(_au1_deref ? (((unsigned int )0 )): (((unsigned int )_au0_oper )))) ;
# 953 ""

# 954 ""
if (_type_check ( _au1_ee -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp , _au1_ee -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp , (unsigned char )0 ) )return (int )0 ;
# 954 ""

# 955 ""
if (_au1_deref )return 1 ;
return (_au4_x1 && _au4_x2 );
}
case 48 : 
# 959 ""
case 49 : 
# 960 ""
if (_au0_this -> _expr__O5.__C5_e1 )goto defa ;
case 70 : 
# 962 ""
case 126 : 
# 963 ""
case 127 : 
# 964 ""
case 128 : 
# 965 ""
case 129 : 
# 966 ""
case 130 : 
# 967 ""
case 131 :
# 967 ""

# 968 ""
case 132 : 
# 969 ""
case 133 : 
# 970 ""
case 134 : 
# 971 ""
case 135 : 
# 972 ""
return 1 ;
case 71 : 
# 974 ""
case 147 : 
# 975 ""
if (_expr_lval ( _au1_ee -> _expr__O6.__C6_e2 , (unsigned char )(_au1_deref ? (((unsigned int )0 )):
# 975 ""
(((unsigned int )_au0_oper )))) == 0 )return _au1_deref ;
return 1 ;
case 173 : 
# 978 ""
_au1_ee = _au1_ee -> _expr__O6.__C6_e2 ;
break ;
case 177 : 
# 981 ""
_au1_ee = _au1_ee -> _expr__O7.__C7_mem ;
break ;
case 45 : 
# 984 ""
switch (_au1_ee -> _expr__O5.__C5_e1 -> _node_base ){ 
# 985 ""
case 85 : 
# 986 ""
switch (_au0_oper ){ 
# 987 ""
case 112 : 
# 988 ""
case 145 :
# 988 ""
( ((((struct name *)_au1_ee -> _expr__O5.__C5_e1 ))-> _name_n_addr_taken ++ )) ;
case 0 : break ;
case 70 : (((struct name *)_au1_ee -> _expr__O5.__C5_e1 ))-> _name_n_used -- ;
default : _name_assign ( ((struct name *)_au1_ee -> _expr__O5.__C5_e1 )) ;
}
break ;
case 45 : 
# 995 ""
{ Pexpr _au4_e ;

# 995 ""
_au4_e = _au1_ee -> _expr__O5.__C5_e1 ;
do _au4_e = _au4_e -> _expr__O5.__C5_e1 ;
while (_au4_e -> _node_base == 45 );

# 997 ""
if (_au4_e -> _node_base == 85 ){ 
# 998 ""
switch (_au0_oper ){ 
# 999 ""
case 112 : 
# 1000 ""
case 145 : ( ((((struct name *)_au4_e ))-> _name_n_addr_taken ++
# 1000 ""
)) ;
case 0 : break ;
case 70 : (((struct name *)_au4_e ))-> _name_n_used -- ;
default : _name_assign ( ((struct name *)_au4_e )) ;
}
}
}
}

# 1007 ""
_au1_n = (((struct name *)_au1_ee -> _expr__O7.__C7_mem ));
while (_au1_n -> _node_base == 177 )_au1_n = (((struct name *)(((struct ref *)_au1_n ))-> _expr__O7.__C7_mem ));
if ((_au1_deref == 0 )&& _type_tconst ( _au1_ee -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ) ){ 
# 1010 ""
switch (_au0_oper ){ 
# 1011 ""
case 0 : 
# 1012 ""
case 112 :
# 1012 ""

# 1013 ""
case 145 : 
# 1014 ""
case 111 : 
# 1015 ""
break ;
default : 
# 1017 ""
{ 
# 1105 ""
struct ea _au0__V23 ;

# 1105 ""
struct ea _au0__V24 ;

# 1105 ""
struct ea _au0__V25 ;

# 1017 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%sM%n of%t", (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au1_es )), ((((struct ea *)(&
# 1017 ""
_au0__V23 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1017 ""
_au0__V24 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char *)_au1_ee -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp )),
# 1017 ""
((((struct ea *)(& _au0__V25 ))))) ) , (struct ea *)ea0 ) ;
} }
return (int )0 ;
}
goto xx ;
case 44 : 
# 1023 ""
_au1_n = (((struct name *)_au1_ee -> _expr__O7.__C7_mem ));
while (_au1_n -> _node_base == 177 )_au1_n = (((struct name *)(((struct ref *)_au1_n ))-> _expr__O7.__C7_mem ));
if ((_au1_deref == 0 )&& _au1_ee -> _expr__O5.__C5_e1 ){ 
# 1026 ""
Ptype _au4_p ;

# 1026 ""
_au4_p = _au1_ee -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
zxc :
# 1028 ""
switch (_au4_p -> _node_base ){ 
# 1029 ""
case 97 : _au4_p = (((struct basetype *)_au4_p ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1029 ""
goto zxc ;
case 125 : 
# 1031 ""
case 110 : break ;
default : { 
# 1105 ""
struct ea _au0__V26 ;

# 1105 ""
struct ea _au0__V27 ;

# 1032 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"expr::lval %t->%n", (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char *)_au4_p )),
# 1032 ""
((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char *)_au1_n )),
# 1032 ""
((((struct ea *)(& _au0__V27 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if (_type_tconst ( (((struct ptr *)_au4_p ))-> _pvtyp_typ ) ){ 
# 1035 ""
switch (_au0_oper ){ 
# 1036 ""
case 0 : 
# 1037 ""
case 112 : 
# 1038 ""
case
# 1038 ""
145 : 
# 1039 ""
case 111 : 
# 1040 ""
break ;
default : 
# 1042 ""
{ 
# 1105 ""
struct ea _au0__V28 ;

# 1105 ""
struct ea _au0__V29 ;

# 1105 ""
struct ea _au0__V30 ;

# 1042 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%sM%n of%t", (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_p = ((char *)_au1_es )), ((((struct ea *)(&
# 1042 ""
_au0__V28 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1042 ""
_au0__V29 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_p = ((char *)(((struct ptr *)_au4_p ))-> _pvtyp_typ )),
# 1042 ""
((((struct ea *)(& _au0__V30 ))))) ) , (struct ea *)ea0 ) ;
} }
return (int )0 ;
}
}
goto xx ;
case 85 : 
# 1049 ""
_au1_n = (((struct name *)_au1_ee ));
xx :
# 1051 ""
if (_au1_deref || (_au0_oper == 0 ))return 1 ;
if ((_au1_n -> _expr__O4.__C4_tp -> _node_base == 114 )&& ((((struct basetype *)_au1_n -> _expr__O4.__C4_tp ))-> _basetype_b_bits == 0 )){ 
# 1053 ""
{ 
# 1105 ""
struct ea _au0__V31 ;

# 1105 ""
struct ea _au0__V32 ;

# 1053 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s 0-length field%n", (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_p = ((char *)_au1_es )), ((((struct ea *)(&
# 1053 ""
_au0__V31 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1053 ""
_au0__V32 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (int )0 ;
} }
switch (_au0_oper ){ 
# 1057 ""
case 112 : 
# 1058 ""
case 145 : 
# 1059 ""
{ Pfct _au5_f ;

# 1059 ""
_au5_f = (((struct fct *)_au1_n -> _expr__O4.__C4_tp ));
if (_au1_n -> _name_n_sto == 27 ){ 
# 1061 ""
if (warning_opt ){ 
# 1105 ""
struct ea _au0__V33 ;

# 1061 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"& register%n", (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_p = ((char *)_au1_n )),
# 1061 ""
((((struct ea *)(& _au0__V33 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_n -> _name_n_sto = 0 ;
_au1_n -> _name_n_stclass = 2 ;
}
if (_au5_f == 0 ){ 
# 1066 ""
{ 
# 1105 ""
struct ea _au0__V34 ;

# 1066 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"& label%n", (struct ea *)( ( (((struct ea *)(& _au0__V34 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1066 ""
_au0__V34 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (int )0 ;
} }
if (_au1_n -> _name_n_stclass == 13 ){ 
# 1070 ""
{ 
# 1105 ""
struct ea _au0__V35 ;

# 1070 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"& enumerator%n", (struct ea *)( ( (((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1070 ""
_au0__V35 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (int )0 ;
} }
if (_au1_n -> _expr__O4.__C4_tp -> _node_base == 114 ){ 
# 1074 ""
{ 
# 1105 ""
struct ea _au0__V36 ;

# 1074 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"& field%n", (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1074 ""
_au0__V36 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (int )0 ;
} }
_au1_n -> _name_n_used -- ;
if (_au1_n -> _name__O8.__C8_n_qualifier )
# 1079 ""
_au1_n = _table_look ( (((struct classdef *)_au1_n -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ))-> _classdef_memtbl , _au1_n -> _expr__O5.__C5_string , (unsigned char
# 1079 ""
)0 ) ;
( (_au1_n -> _name_n_addr_taken ++ )) ;
{ int _au5_statmem ;

# 1082 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1081 ""
_au5_statmem = (((_au1_n -> _name_n_scope == 0 )|| (_au1_n -> _name_n_scope == 25 ))|| (_au1_n -> _name_n_scope == 108 ));
if (_au1_n -> _name_n_evaluated && (_au1_n -> _name_n_scope != 136 )){ 
# 1083 ""
_au1_n -> _name_n_evaluated = 0 ;
_au1_n -> _expr__O6.__C6_n_initializer = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct
# 1084 ""
expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = _au1_n ->
# 1084 ""
_name_n_val ), ((_au0__Xthis__ctor_ival ))) ) ) ;
if (_au5_statmem == 0 )_name_dcl_print ( _au1_n , (unsigned char )0 ) ;
}
else if ((_au5_f -> _node_base == 108 )&& (_au1_n -> _name_n_dcl_printed == 0 ))
# 1088 ""
_name_dcl_print ( _au1_n , (unsigned char )0 ) ;
break ;
}
}

# 1091 ""
case 70 : 
# 1092 ""
_au1_n -> _name_n_used -- ;
_name_assign ( _au1_n ) ;
break ;
default : 
# 1096 ""
if (cc -> _dcl_context_tot && (_au1_n == cc -> _dcl_context_c_this )){ 
# 1097 ""
{ 
# 1105 ""
struct ea _au0__V37 ;

# 1105 ""
struct ea _au0__V38 ;

# 1097 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n%k", (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1097 ""
_au0__V37 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V38 ))-> _ea__O1.__C1_i = ((long )_au0_oper )), ((((struct ea *)(&
# 1097 ""
_au0__V38 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (int )0 ;
} }
_name_assign ( _au1_n ) ;
}
return 1 ;
}
}
}
;

# 1106 ""
int char_to_int (_au0_s )char *_au0_s ;
{ 
# 1108 ""
register int _au1_i ;
register char _au1_c ;

# 1109 ""
register char _au1_d ;

# 1109 ""
register char _au1_e ;

# 1108 ""
_au1_i = 0 ;

# 1110 ""
switch (*_au0_s ){ 
# 1111 ""
default : 
# 1112 ""
errorFI_PC__ ( (int )'i' , (char *)"char constant store corrupted") ;
case '`' : 
# 1114 ""
error ( (char *)"bcd constant") ;
return (int )0 ;
case '\'' : 
# 1117 ""
break ;
}
for(;;) 
# 1120 ""
switch (_au1_c = (*(++ _au0_s ))){ 
# 1121 ""
case '\'' : 
# 1122 ""
return _au1_i ;
case '\\' : 
# 1124 ""
switch (_au1_c = (*(++ _au0_s ))){ 
# 1125 ""
case '0' : case '1' : case '2' : case '3' :
# 1125 ""
case '4' : 
# 1126 ""
case '5' : case '6' : case '7' : 
# 1127 ""
_au1_c -= '0' ;
switch (_au1_d = (*(++ _au0_s ))){ 
# 1129 ""
case '0' : case '1' : case '2' : case '3' : case '4' :
# 1129 ""

# 1130 ""
case '5' : case '6' : case '7' : 
# 1131 ""
_au1_d -= '0' ;
switch (_au1_e = (*(++ _au0_s ))){ 
# 1133 ""
case '0' : case '1' : case '2' : case '3' : case '4' :
# 1133 ""

# 1134 ""
case '5' : case '6' : case '7' : 
# 1135 ""
_au1_c = ((((_au1_c * 64 )+ (_au1_d * 8 ))+ _au1_e )- '0' );
break ;
default : 
# 1138 ""
_au1_c = ((_au1_c * 8 )+ _au1_d );
_au0_s -- ;
}
break ;
default : 
# 1143 ""
_au0_s -- ;
}
break ;
case 'b' : 
# 1147 ""
_au1_c = '\b' ;
break ;
case 'f' : 
# 1150 ""
_au1_c = '\f' ;
break ;
case 'n' : 
# 1153 ""
_au1_c = '\n' ;
break ;
case 'r' : 
# 1156 ""
_au1_c = '\r' ;
break ;
case 't' : 
# 1159 ""
_au1_c = '\t' ;
break ;
case '\\' : 
# 1162 ""
_au1_c = '\\' ;
break ;
case '\'' : 
# 1165 ""
_au1_c = '\'' ;
break ;
}
default : 
# 1169 ""
if (_au1_i )_au1_i <<= BI_IN_BYTE ;
_au1_i += _au1_c ;
}
}
;

# 1173 ""

# 1174 ""

# 1175 ""
extern long str_to_long (_au0_p )register char *_au0_p ;
{ 
# 1177 ""
register int _au1_c ;
register unsigned long _au1_i ;
char *_au1_pp ;

# 1178 ""
_au1_i = 0 ;
_au1_pp = _au0_p ;
if ((_au1_c = (*(_au0_p ++ )))== '0' ){ 
# 1181 ""
switch (_au1_c = (*(_au0_p ++ ))){ 
# 1182 ""
case 0 : 
# 1183 ""
return (long )0 ;
# 1183 ""

# 1184 ""
case 'l' : 
# 1185 ""
case 'L' : 
# 1186 ""
return (long )0 ;
case 'x' : 
# 1188 ""
case 'X' : 
# 1189 ""
while (_au1_c = (*(_au0_p ++ ))){ 
# 1190 ""
switch (_au1_c ){ 
# 1191 ""
case 'l' : 
# 1192 ""
case 'L' :
# 1192 ""

# 1193 ""
case 'U' : 
# 1194 ""
case 'u' : 
# 1195 ""
return (long )_au1_i ;
case 'A' : 
# 1197 ""
case 'B' : 
# 1198 ""
case 'C' : 
# 1199 ""
case 'D' : 
# 1200 ""
case 'E' : 
# 1201 ""
case 'F' : 
# 1202 ""
_au1_i = (((_au1_i *
# 1202 ""
16 )+ _au1_c )- 55);
break ;
case 'a' : 
# 1205 ""
case 'b' : 
# 1206 ""
case 'c' : 
# 1207 ""
case 'd' : 
# 1208 ""
case 'e' : 
# 1209 ""
case 'f' : 
# 1210 ""
_au1_i = (((_au1_i *
# 1210 ""
16 )+ _au1_c )- 87);
break ;
default : 
# 1213 ""
_au1_i = (((_au1_i * 16 )+ _au1_c )- '0' );
}
}
return (long )_au1_i ;
default : 
# 1218 ""
do 
# 1219 ""
switch (_au1_c ){ 
# 1220 ""
case 'l' : 
# 1221 ""
case 'L' : 
# 1222 ""
case 'U' : 
# 1223 ""
case 'u' : 
# 1224 ""
return
# 1224 ""
(long )_au1_i ;
default : 
# 1226 ""
_au1_i = (((_au1_i * 8 )+ _au1_c )- '0' );
}
while (_au1_c = (*(_au0_p ++ )));
return (long )_au1_i ;
}
}
_au1_i = (_au1_c - '0' );
while (_au1_c = (*(_au0_p ++ )))
# 1234 ""
switch (_au1_c ){ 
# 1235 ""
case 'l' : 
# 1236 ""
case 'L' : 
# 1237 ""
case 'U' : 
# 1238 ""
case 'u' : 
# 1239 ""
return
# 1239 ""
(long )_au1_i ;
default : 
# 1241 ""
{ unsigned long _au3_ii ;

# 1241 ""
_au3_ii = _au1_i ;
_au1_i = (((_au1_i * 10 )+ _au1_c )- '0' );
if (_au1_i < _au3_ii )goto bad ;
}
}
return (long )_au1_i ;
bad :
# 1248 ""
{ 
# 1250 ""
struct ea _au0__V39 ;

# 1248 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"integer constant %s larger that the largest long", (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_p = ((char *)_au1_pp )), ((((struct ea *)(&
# 1248 ""
_au0__V39 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (long )_au1_i ;
} }
;

# 1251 ""
bit _type_is_unsigned (_au0_this )
# 289 ""
struct type *_au0_this ;

# 1252 ""
{ 
# 1253 ""
Ptype _au1_t ;

# 1253 ""
_au1_t = _au0_this ;
while (_au1_t -> _node_base == 97 )_au1_t = (((struct basetype *)_au1_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
if (_au1_t -> _node_base == 125 )return (unsigned char )0 ;
return (((struct basetype *)_au1_t ))-> _basetype_b_unsigned ;
}
;

# 1258 ""
char *Neval = 0 ;
bit binary_val ;
unsigned long _expr_ueval (_au0_this , _au0_x1 , _au0_x2 )
# 557 ""
struct expr *_au0_this ;

# 1260 ""
long _au0_x1 ;

# 1260 ""
long _au0_x2 ;
{ 
# 1262 ""
unsigned long _au1_i1 ;
unsigned long _au1_i2 ;

# 1262 ""
_au1_i1 = (((unsigned long )_au0_x1 ));
_au1_i2 = (((unsigned long )_au0_x2 ));
switch (_au0_this -> _node_base ){ 
# 1265 ""
case 107 : return (- _au1_i2 );
case 172 : return _au1_i2 ;
case 46 : return (unsigned long )(! _au1_i2 );
case 47 : return (~ _au1_i2 );
case 113 : return _au1_i1 ;
case 54 : return (_au1_i1 + _au1_i2 );
case 55 : return (_au1_i1 - _au1_i2 );
case 50 : return (_au1_i1 * _au1_i2 );
case 56 : return (_au1_i1 << _au1_i2 );
case 57 : return (_au1_i1 >> _au1_i2 );
case 63 : return (unsigned long )(_au1_i1 != _au1_i2 );
case 62 : return (unsigned long )(_au1_i1 == _au1_i2 );
case 58 : return (unsigned long )(_au1_i1 < _au1_i2 );
case 59 : return (unsigned long )(_au1_i1 <= _au1_i2 );
case 60 : return (unsigned long )(_au1_i1 > _au1_i2 );
case 61 : return (unsigned long )(_au1_i1 >= _au1_i2 );
case 52 : return (_au1_i1 & _au1_i2 );
case 66 : return (unsigned long )(_au1_i1 && _au1_i2 );
case 65 : return (_au1_i1 | _au1_i2 );
case 67 : return (unsigned long )(_au1_i1 || _au1_i2 );
case 64 : return (_au1_i1 ^ _au1_i2 );
case 53 : return ((_au1_i2 == 0 )? (((unsigned long )1 )): (_au1_i1 % _au1_i2 ));
case 68 : return (_expr_eval ( _au0_this -> _expr__O7.__C7_cond ) ? _au1_i1 : _au1_i2 );
case 51 : if (_au1_i2 == 0 ){ 
# 1289 ""
if (Neval == 0 ){ 
# 1290 ""
Neval = "divide by zero";
errorFI_PC__ ( (int )'w' , (char *)"divide by zero") ;
}
return (unsigned long )1 ;
}
return (_au1_i1 / _au1_i2 );
case 71 : 
# 1297 ""
case 147 : 
# 1298 ""
return _au1_i2 ;
}
Neval = "unsigned expression";
return (unsigned long )0 ;
}
;

# 1303 ""
long _expr_eval (_au0_this )
# 557 ""
struct expr *_au0_this ;

# 1304 ""
{ 
# 1305 ""
static long _static_cast_mask [4]= { 0377 , 0177777 , 077777777 , ~ 0 } ;

# 1316 ""
extern int no_sizeof ;

# 1306 ""
if (Neval )return (long )1 ;
switch (_au0_this -> _node_base ){ 
# 1308 ""
case 86 : return (long )0 ;
case 150 : return _au0_this -> _expr__O5.__C5_i1 ;
case 82 : return str_to_long ( (char *)_au0_this -> _expr__O5.__C5_string ) ;
case 84 : return (long )char_to_int ( _au0_this -> _expr__O5.__C5_string ) ;
case 83 : Neval = "float in constant expression";

# 1312 ""
return (long )1 ;
case 81 : Neval = "string in constant expression";

# 1313 ""
return (long )1 ;
case 121 : return (((struct name *)_au0_this ))-> _name_n_val ;
case 30 : 
# 1316 ""
;
if (no_sizeof )Neval = "sizeof";
return (long )_type_tsizeof ( _au0_this -> _expr__O7.__C7_tp2 ) ;
case 85 : 
# 1320 ""
{ Pname _au3_n ;

# 1320 ""
_au3_n = (((struct name *)_au0_this ));
if (_au3_n -> _name_n_evaluated && (_au3_n -> _name_n_scope != 136 ))return _au3_n -> _name_n_val ;
if ((((_au3_n -> _expr__O6.__C6_n_initializer && (_au3_n -> _name_n_scope != 136 ))&& (_au3_n -> _expr__O6.__C6_n_initializer -> _node_base == 150 ))&& (_au3_n -> _expr__O6.__C6_n_initializer -> _expr__O5.__C5_i1 == _au3_n ->
# 1322 ""
_name_n_val ))&& _type_tconst ( _au3_n -> _expr__O4.__C4_tp ) )
# 1326 ""
return _au3_n -> _name_n_val ;
if (binary_val && (strcmp ( (char *)_au0_this -> _expr__O5.__C5_string , (char *)"_result") == 0 ))return (long )8888 ;
Neval = "cannot evaluate constant";
return (long )1 ;
}
case 168 : 
# 1332 ""
if (_au0_this -> _expr__O5.__C5_e1 ){ 
# 1333 ""
_au0_this -> _expr__O7.__C7_il -> _iline_i_next = curr_icall ;
curr_icall = _au0_this -> _expr__O7.__C7_il ;
{ long _au3_i ;

# 1335 ""
_au3_i = _expr_eval ( _au0_this -> _expr__O5.__C5_e1 ) ;
curr_icall = _au0_this -> _expr__O7.__C7_il -> _iline_i_next ;
return _au3_i ;
}
}

# 1339 ""
Neval = "void inlineF";
return (long )1 ;
case 169 : 
# 1342 ""
{ Pname _au3_n ;
int _au3_argno ;
Pin _au3_il ;

# 1342 ""
_au3_n = (((struct name *)_au0_this ));
_au3_argno = (((int )_au3_n -> _name_n_val ));

# 1345 ""
for(_au3_il = curr_icall ;_au3_il ;_au3_il = _au3_il -> _iline_i_next ) 
# 1346 ""
if (_au3_il -> _iline_i_table == _au3_n -> _expr__O7.__C7_n_table )goto aok ;
goto bok ;
aok :
# 1349 ""
if ((_au3_il -> _iline_i_args [_au3_argno ]). _ia_local ){ 
# 1350 ""
bok :
# 1351 ""
Neval = "inlineF call too complicated for constant expression";
return (long )1 ;
}
{ Pexpr _au3_aa ;

# 1354 ""
_au3_aa = (_au3_il -> _iline_i_args [_au3_argno ]). _ia_arg ;
return _expr_eval ( _au3_aa ) ;
}
}

# 1357 ""
case 113 : 
# 1358 ""
{ if (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 83 ){ 
# 1359 ""
char *_au4_p ;

# 1359 ""
_au4_p = _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_string ;
while ((*_au4_p )!= '.' )_au4_p ++ ;
if (_au4_p == _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_string )(*(_au4_p ++ ))= '0' ;
(*_au4_p )= 0 ;
_au0_this -> _expr__O5.__C5_e1 -> _node_base = 82 ;
}
{ long _au3_i ;
Ptype _au3_tt ;

# 1365 ""
_au3_i = _expr_eval ( _au0_this -> _expr__O5.__C5_e1 ) ;
_au3_tt = _au0_this -> _expr__O7.__C7_tp2 ;
strip :
# 1368 ""
switch (_au3_tt -> _node_base ){ 
# 1369 ""
default : 
# 1370 ""
Neval = "cast to non-integral type in constant expression";
break ;
case 97 : 
# 1373 ""
_au3_tt = (((struct basetype *)_au3_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto strip ;
case 121 : 
# 1376 ""
case 22 : 
# 1377 ""
case 21 : 
# 1378 ""
case 5 : 
# 1379 ""
case 29 : 
# 1380 ""
{ 
# 1381 ""
if (BI_IN_BYTE != 8 )errorFI_PC__ (
# 1381 ""
(int )'i' , (char *)"expr::eval() assumes 8 bit bytes, please re-write it") ;
if (4 < SZ_LONG )errorFI_PC__ ( (int )'i' , (char *)"expr::eval() assumes sizeof(long)<=4, please re-write it") ;
_au3_i &= (_static_cast_mask [_type_tsizeof ( _au0_this -> _expr__O7.__C7_tp2 ) - 1 ]);
}
}
return _au3_i ;
}
}

# 1388 ""
case 107 : 
# 1389 ""
case 172 : 
# 1390 ""
case 46 : 
# 1391 ""
case 47 : 
# 1392 ""
case 54 : 
# 1393 ""
case 55 : 
# 1394 ""
case 50 :
# 1394 ""

# 1395 ""
case 56 : 
# 1396 ""
case 57 : 
# 1397 ""
case 63 : 
# 1398 ""
case 58 : 
# 1399 ""
case 59 : 
# 1400 ""
case 60 : 
# 1401 ""
case 61 :
# 1401 ""

# 1402 ""
case 52 : 
# 1403 ""
case 65 : 
# 1404 ""
case 64 : 
# 1405 ""
case 51 : 
# 1406 ""
case 53 : 
# 1407 ""
case 68 : 
# 1408 ""
case 62 :
# 1408 ""

# 1409 ""
case 66 : 
# 1410 ""
break ;
case 67 : 
# 1412 ""
if (binary_val ){ 
# 1413 ""
long _au3_i1 ;

# 1413 ""
_au3_i1 = (_au0_this -> _expr__O5.__C5_e1 ? _expr_eval ( _au0_this -> _expr__O5.__C5_e1 ) : (((long )0 )));
if (((Neval == 0 )&& _au3_i1 )&& (_type_is_unsigned ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ) == 0 ))return _au3_i1 ;
}
break ;
case 71 : 
# 1418 ""
case 147 : 
# 1419 ""
break ;
case 145 : 
# 1421 ""
case 112 : 
# 1422 ""
if (binary_val ){ 
# 1423 ""
switch (_au0_this -> _expr__O6.__C6_e2 -> _node_base ){ 
# 1424 ""
case 85 : 
# 1425 ""
case 45 :
# 1425 ""

# 1426 ""
case 44 : return (long )9999 ;
}
}
default : 
# 1430 ""
Neval = "bad operator in constant expression";
return (long )1 ;
}
{ long _au1_i1 ;
long _au1_i2 ;

# 1433 ""
_au1_i1 = (_au0_this -> _expr__O5.__C5_e1 ? _expr_eval ( _au0_this -> _expr__O5.__C5_e1 ) : (((long )0 )));
_au1_i2 = (_au0_this -> _expr__O6.__C6_e2 ? _expr_eval ( _au0_this -> _expr__O6.__C6_e2 ) : (((long )0 )));
if ((binary_val && (_au1_i1 == 9999 ))&& (_au1_i2 == 9999 )){ 
# 1436 ""
Neval = "";
return (long )1 ;
}
if ((Neval == 0 )&& ((_au0_this -> _expr__O5.__C5_e1 && _type_is_unsigned ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ) )|| (_au0_this -> _expr__O6.__C6_e2 && _type_is_unsigned ( _au0_this ->
# 1439 ""
_expr__O6.__C6_e2 -> _expr__O4.__C4_tp ) )))
# 1441 ""
return (((long )_expr_ueval ( _au0_this , _au1_i1 , _au1_i2 ) ));
switch (_au0_this -> _node_base ){ 
# 1443 ""
case 107 : return (- _au1_i2 );
case 172 : return _au1_i2 ;
case 46 : return (long )(! _au1_i2 );
case 47 : return (~ _au1_i2 );
case 113 : return _au1_i1 ;
case 54 : return (_au1_i1 + _au1_i2 );
case 55 : return (_au1_i1 - _au1_i2 );
case 50 : return (_au1_i1 * _au1_i2 );
case 56 : return (_au1_i1 << _au1_i2 );
case 57 : return (_au1_i1 >> _au1_i2 );
case 63 : return (long )(_au1_i1 != _au1_i2 );
case 62 : return (long )(_au1_i1 == _au1_i2 );
case 58 : return (long )(_au1_i1 < _au1_i2 );
case 59 : return (long )(_au1_i1 <= _au1_i2 );
case 60 : return (long )(_au1_i1 > _au1_i2 );
case 61 : return (long )(_au1_i1 >= _au1_i2 );
case 52 : return (_au1_i1 & _au1_i2 );
case 66 : return (long )(_au1_i1 && _au1_i2 );
case 65 : return (_au1_i1 | _au1_i2 );
case 67 : return (long )(_au1_i1 || _au1_i2 );
case 64 : return (_au1_i1 ^ _au1_i2 );
case 53 : return ((_au1_i2 == 0 )? (((long )1 )): (_au1_i1 % _au1_i2 ));
case 68 : return (_expr_eval ( _au0_this -> _expr__O7.__C7_cond ) ? _au1_i1 : _au1_i2 );
case 51 : if (_au1_i2 == 0 ){ 
# 1467 ""
if (Neval == 0 ){ 
# 1468 ""
Neval = "divide by zero";
errorFI_PC__ ( (int )'w' , (char *)"divide by zero") ;
}
return (long )1 ;
}
return (_au1_i1 / _au1_i2 );
case 71 : 
# 1475 ""
case 147 : 
# 1476 ""
return _au1_i2 ;
}
}
}
;

# 1479 ""
extern TOK ppbase ;
bit _classdef_baseofFPCname___ (_au0_this , _au0_f )
# 378 ""
struct classdef *_au0_this ;

# 1480 ""
Pname _au0_f ;
{ 
# 1482 ""
Ptable _au1_ctbl ;
Pname _au1_b ;

# 1485 ""
Pclass _au1_cl ;

# 1489 ""
Pclass _au1_bcl ;

# 1482 ""
_au1_ctbl = _au0_f -> _expr__O7.__C7_n_table ;
_au1_b = _au1_ctbl -> _table_t_name ;
if (_au1_b == 0 )return (unsigned char )0 ;
_au1_cl = (((struct classdef *)_au1_b -> _expr__O4.__C4_tp ));
if (_au1_cl == 0 )return (unsigned char )0 ;
if (_au1_cl == _au0_this )return (unsigned char )1 ;
ppbase = 25 ;
_au1_bcl = _classdef_is_base ( _au0_this , _au1_cl -> _classdef_string ) ;
return (unsigned char )(_au1_bcl && (ppbase == 25 ));
}
;

# 1492 ""
bit _classdef_baseofFPCclassdef___ (_au0_this , _au0_cl )
# 378 ""
struct classdef *_au0_this ;

# 1492 ""
Pclass _au0_cl ;
{ 
# 1497 ""
Pclass _au1_bcl ;

# 1494 ""
if (_au0_cl == 0 )return (unsigned char )0 ;
if (_au0_cl == _au0_this )return (unsigned char )1 ;
ppbase = 25 ;
_au1_bcl = _classdef_is_base ( _au0_this , _au0_cl -> _classdef_string ) ;
return (unsigned char )(_au1_bcl && (ppbase == 25 ));
}
;

# 1500 ""
static int mem_match (_au0_f1 , _au0_f2 )Pfct _au0_f1 ;

# 1500 ""
Pfct _au0_f2 ;
{ 
# 1502 ""
if ((_au0_f1 == 0 )|| (_au0_f2 == 0 ))return (int )0 ;
if ((_au0_f1 -> _fct_memof && _au0_f2 -> _fct_f_this )&& (_au0_f2 -> _fct_memof != _au0_f1 -> _fct_memof ))return (int )0 ;
if (_au0_f2 -> _fct_f_this )return (int )0 ;
if (_type_check ( (struct type *)_au0_f1 , (struct type *)_au0_f2 , (unsigned char )70 ) )return (int )0 ;
return 1 ;
}
;

# 1508 ""
int Pchecked = 0 ;
Pexpr ptof (_au0_ef , _au0_e , _au0_tbl )Pfct _au0_ef ;

# 1509 ""
Pexpr _au0_e ;

# 1509 ""
Ptable _au0_tbl ;
{ 
# 1511 ""
Pfct _au1_f ;
Pname _au1_n ;

# 1512 ""
_au1_n = 0 ;
eee :
# 1514 ""
switch (_au0_e -> _node_base ){ 
# 1515 ""
case 68 : 
# 1516 ""
_au0_e -> _expr__O5.__C5_e1 = ptof ( _au0_ef , _au0_e -> _expr__O5.__C5_e1 , _au0_tbl ) ;
_au0_e -> _expr__O6.__C6_e2 = ptof ( _au0_ef , _au0_e -> _expr__O6.__C6_e2 , _au0_tbl ) ;
return _au0_e ;
case 71 : 
# 1520 ""
case 147 : 
# 1521 ""
_au0_e -> _expr__O6.__C6_e2 = ptof ( _au0_ef , _au0_e -> _expr__O6.__C6_e2 , _au0_tbl ) ;
return _au0_e ;
case 85 : 
# 1524 ""
_au1_f = (((struct fct *)_au0_e -> _expr__O4.__C4_tp ));
switch (_au1_f -> _node_base ){ 
# 1526 ""
case 76 : 
# 1527 ""
_au0_e = (struct expr *)_gen_find ( ((struct gen *)_au1_f ), _au0_ef , (unsigned char )0 )
# 1527 ""
;
if (_au0_e == 0 ){ 
# 1581 ""
struct ea _au0__V40 ;

# 1528 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannot deduceT for &overloaded%n", (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_p = ((char *)_au0_e )), ((((struct ea *)(&
# 1528 ""
_au0__V40 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} case 108 : 
# 1530 ""
Pchecked = mem_match ( _au0_ef , ((struct fct *)_au0_e -> _expr__O4.__C4_tp )) ;
_au0_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )145 , (struct expr *)0 , _au0_e ) ;
return _expr_typ ( _au0_e , _au0_tbl ) ;
}
goto ad ;
case 86 : 
# 1536 ""
if (_au0_ef -> _fct_memof ){ 
# 1537 ""
_au0_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , zero ,
# 1537 ""
zero ) ;
_au0_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )124 , _au0_e , zero ) ;
_au0_e -> _expr__O4.__C4_tp = (struct type *)zero_type ;
return _au0_e ;
}
break ;
case 177 : 
# 1544 ""
errorFI_PC__ ( (int )'s' , (char *)"P toM of not firstB") ;
do _au0_e = _au0_e -> _expr__O7.__C7_mem ;
while (_au0_e -> _node_base == 177 );

# 1546 ""
goto eee ;
case 45 : 
# 1548 ""
case 44 : 
# 1549 ""
_au1_f = (((struct fct *)_au0_e -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ));
switch (_au1_f -> _node_base ){ 
# 1551 ""
case 76 : 
# 1552 ""
_au0_e = (struct expr *)_gen_find ( ((struct gen *)_au1_f ), _au0_ef , (unsigned char )0 )
# 1552 ""
;
if (_au1_n == 0 ){ 
# 1581 ""
struct ea _au0__V41 ;

# 1553 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannot deduceT for &overloaded%n", (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_p = ((char *)_au0_e -> _expr__O7.__C7_mem )), ((((struct
# 1553 ""
ea *)(& _au0__V41 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} case 108 : 
# 1555 ""
Pchecked = mem_match ( _au0_ef , ((struct fct *)_au0_e -> _expr__O4.__C4_tp )) ;
_au0_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )145 , (struct expr *)0 , _au0_e ) ;
return _expr_typ ( _au0_e , _au0_tbl ) ;
}
goto ad ;
case 112 : 
# 1561 ""
case 145 : 
# 1562 ""
_au1_f = (((struct fct *)_au0_e -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ));
ad :
# 1564 ""
if (_au1_f -> _node_base == 76 ){ 
# 1565 ""
_au1_n = _gen_find ( ((struct gen *)_au1_f ), _au0_ef , (unsigned char )0 ) ;
if (_au1_n == 0 ){ 
# 1581 ""
struct ea _au0__V42 ;

# 1566 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cannot deduceT for &overloaded %s()", (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_p = ((char *)(((struct gen *)_au1_f ))-> _gen_fct_list ->
# 1566 ""
_name_list_f -> _expr__O5.__C5_string )), ((((struct ea *)(& _au0__V42 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
# 1566 ""
} 
# 1567 ""
Pchecked = mem_match ( _au0_ef , ((struct fct *)_au1_n -> _expr__O4.__C4_tp )) ;
_au0_e -> _expr__O6.__C6_e2 = (struct expr *)_au1_n ;
_au0_e -> _expr__O4.__C4_tp = _au1_n -> _expr__O4.__C4_tp ;
}
if (_au1_n )_expr_lval ( (struct expr *)_au1_n , (unsigned char )112 ) ;
break ;
case 113 : 
# 1574 ""
{ 
# 1575 ""
Pexpr _au3_te ;

# 1575 ""
_au3_te = _au0_e -> _expr__O5.__C5_e1 ;
if (_au0_e -> _expr__O5.__C5_e1 -> _node_base == 145 )_au3_te = _au0_e -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 ;
(ptof ( _au0_ef , _au3_te , _au0_tbl ) );
}
}
return _au0_e ;
}
;

# 1582 ""
extern Pexpr ptr_init (_au0_p , _au0_init , _au0_tbl )Pptr _au0_p ;

# 1582 ""
Pexpr _au0_init ;

# 1582 ""
Ptable _au0_tbl ;
{ 
# 1585 ""
Ptype _au1_it ;

# 1584 ""
Pchecked = 0 ;
_au1_it = _au0_init -> _expr__O4.__C4_tp ;
itl :
# 1587 ""
switch (_au1_it -> _node_base ){ 
# 1588 ""
case 97 : 
# 1589 ""
_au1_it = (((struct basetype *)_au1_it ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 1589 ""
goto itl ;
case 138 : 
# 1591 ""
break ;
case 121 : 
# 1593 ""
case 21 : 
# 1594 ""
case 5 : 
# 1595 ""
case 29 : 
# 1596 ""
{ Neval = 0 ;
{ long _au3_i ;

# 1597 ""
_au3_i = _expr_eval ( _au0_init ) ;
if (Neval )
# 1599 ""
{ 
# 1719 ""
struct ea _au0__V43 ;

# 1599 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badPIr: %s", (struct ea *)( ( (((struct ea *)(& _au0__V43 ))-> _ea__O1.__C1_p = ((char *)Neval )), ((((struct ea *)(&
# 1599 ""
_au0__V43 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else 
# 1601 ""
if (_au3_i )
# 1602 ""
{ 
# 1719 ""
struct ea _au0__V44 ;

# 1602 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badPIr value %d", (struct ea *)( ( (((struct ea *)(& _au0__V44 ))-> _ea__O1.__C1_i = _au3_i ), ((((struct ea *)(& _au0__V44 )))))
# 1602 ""
) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else { 
# 1604 ""
if (_au0_init && (_au0_init -> _node_permanent == 0 ))_expr_del ( _au0_init ) ;
_au0_init = zero ;
}
break ;
}
}

# 1609 ""
case 22 : 
# 1610 ""
if (((_au0_init -> _node_base == 82 )&& ((_au0_init -> _expr__O5.__C5_string [0 ])== '0' ))&& (((_au0_init -> _expr__O5.__C5_string [1 ])== 'L' )|| ((_au0_init -> _expr__O5.__C5_string [1 ])==
# 1610 ""
'l' )))
# 1612 ""
{ 
# 1613 ""
if (_au0_init && (_au0_init -> _node_permanent == 0 ))_expr_del ( _au0_init ) ;
_au0_init = zero ;
}
break ;
}
{ Pclass _au1_c1 ;

# 1618 ""
_au1_c1 = _au0_p -> _ptr_memof ;
if (_au1_c1 ){ 
# 1620 ""
if (_au0_init == zero )
# 1621 ""
;
else { 
# 1623 ""
Pclass _au3_c2 ;
switch (_au1_it -> _node_base ){ 
# 1625 ""
case 108 : 
# 1626 ""
_au3_c2 = (((struct fct *)_au1_it ))-> _fct_memof ;
break ;
case 76 : 
# 1629 ""
_au3_c2 = (((struct fct *)(((struct gen *)_au1_it ))-> _gen_fct_list -> _name_list_f -> _expr__O4.__C4_tp ))-> _fct_memof ;
break ;
case 125 : 
# 1632 ""
case 158 : 
# 1633 ""
_au3_c2 = (((struct ptr *)_au1_it ))-> _ptr_memof ;
break ;
default : 
# 1636 ""
_au3_c2 = 0 ;
}
if (_au3_c2 == 0 ){ }
else 
# 1640 ""
if (_au1_c1 != _au3_c2 ){ 
# 1641 ""
Nptr = 0 ;
Noffset = 0 ;
_clist_clear ( vcllist ) ;
vcllist = 0 ;
{ int _au4_u1 ;

# 1645 ""
_au4_u1 = is_unique_base ( _au1_c1 , _au3_c2 -> _classdef_string , (int )0 , (int )0 ) ;
if (_au4_u1 && (Nptr || Noffset )){ 
# 1647 ""
int _au5_bad ;

# 1648 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1647 ""
_au5_bad = 0 ;
if ((_au4_u1 == 1 )&& (! Nptr )){ 
# 1649 ""
if (_au0_init -> _node_base == 124 ){ 
# 1650 ""
switch (_au0_init -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _node_base ){
# 1650 ""

# 1651 ""
case 150 : 
# 1652 ""
_au0_init -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _expr__O5.__C5_i1 += Noffset ;
break ;
case 86 : 
# 1655 ""
_au0_init -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival =
# 1655 ""
(struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , (
# 1655 ""
(_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long )Noffset )), ((_au0__Xthis__ctor_ival ))) ) ) ;
break ;
default : 
# 1658 ""
_au5_bad = 1 ;
}
switch (_au0_init -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 -> _node_base ){ 
# 1661 ""
case 150 : 
# 1662 ""
if (0 < _au0_init -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 -> _expr__O5.__C5_i1 ){ 
# 1663 ""
extern
# 1663 ""
Ptype Pfct_type ;
}
else 
# 1666 ""
break ;
default : 
# 1668 ""
_au5_bad = 1 ;
}
}
else 
# 1672 ""
_au5_bad = 1 ;
}
else 
# 1675 ""
_au5_bad = 1 ;
if (_au5_bad ){ 
# 1719 ""
struct ea _au0__V45 ;

# 1719 ""
struct ea _au0__V46 ;

# 1676 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"%t assigned to %t (too complicated)", (struct ea *)( ( (((struct ea *)(& _au0__V45 ))-> _ea__O1.__C1_p = ((char *)_au0_init ->
# 1676 ""
_expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V45 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V46 ))-> _ea__O1.__C1_p = ((char
# 1676 ""
*)_au0_p )), ((((struct ea *)(& _au0__V46 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
Nptr = 0 ;
Noffset = 0 ;
_clist_clear ( vcllist ) ;
vcllist = 0 ;
{ int _au4_u2 ;

# 1682 ""
_au4_u2 = is_unique_base ( _au3_c2 , _au1_c1 -> _classdef_string , (int )0 , (int )0 ) ;
if (_au4_u2 && (Nptr || Noffset )){ 
# 1684 ""
{ 
# 1719 ""
struct ea _au0__V47 ;

# 1719 ""
struct ea _au0__V48 ;

# 1684 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"%t assigned to %t", (struct ea *)( ( (((struct ea *)(& _au0__V47 ))-> _ea__O1.__C1_p = ((char *)_au0_init ->
# 1684 ""
_expr__O4.__C4_tp )), ((((struct ea *)(& _au0__V47 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V48 ))-> _ea__O1.__C1_p = ((char
# 1684 ""
*)_au0_p )), ((((struct ea *)(& _au0__V48 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
}
}
}

# 1689 ""
{ Ptype _au1_pit ;

# 1689 ""
_au1_pit = _au0_p -> _pvtyp_typ ;
lll :
# 1691 ""
switch (_au1_pit -> _node_base ){ 
# 1692 ""
case 97 : 
# 1693 ""
_au1_pit = (((struct basetype *)_au1_pit ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto lll ;
case 108 : 
# 1696 ""
return ptof ( ((struct fct *)_au1_pit ), _au0_init , _au0_tbl ) ;
case 119 : 
# 1698 ""
{ Pptr _au3_r ;
if (_au3_r = _type_is_ptr_or_ref ( _au1_it ) ){ 
# 1700 ""
Pchecked = 1 ;
{ TOK _au4_b ;
TOK _au4_bb ;

# 1701 ""
_au4_b = _au0_p -> _node_base ;
_au4_bb = _au3_r -> _node_base ;
if (_au4_b == 158 )_au0_p -> _node_base = 125 ;
if (_au4_bb == 158 )_au3_r -> _node_base = 125 ;
if (_type_check ( (struct type *)_au0_p , (struct type *)_au3_r , (unsigned char )70 ) )
# 1706 ""
{ 
# 1719 ""
struct ea _au0__V49 ;

# 1719 ""
struct ea _au0__V50 ;

# 1706 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"no standard conversion of %t to %t", (struct ea *)( ( (((struct ea *)(& _au0__V49 ))-> _ea__O1.__C1_p = ((char *)_au0_init -> _expr__O4.__C4_tp )), ((((struct
# 1706 ""
ea *)(& _au0__V49 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V50 ))-> _ea__O1.__C1_p = ((char *)_au0_p )), ((((struct
# 1706 ""
ea *)(& _au0__V50 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_p -> _node_base = _au4_b ;
_au3_r -> _node_base = _au4_bb ;
{ Pexpr _au4_cp ;

# 1710 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1709 ""
_au4_cp = cast_cptr ( ((struct classdef *)(((struct basetype *)_au1_pit ))-> _basetype_b_name -> _expr__O4.__C4_tp ), _au0_init , _au0_tbl , (int )0 ) ;
if (_au4_cp != _au0_init ){ 
# 1711 ""
_au0_p -> _node_permanent = 1 ;
return (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 1712 ""
(unsigned char )113 , _au4_cp , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = ((struct
# 1712 ""
type *)_au0_p ))), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
}
}
}
}

# 1716 ""
default : 
# 1717 ""
return _au0_init ;
}
}
}
}
;

# 1720 ""
static Pname Lcoerce ;

# 1720 ""
static Pname Rcoerce ;
extern int suppress_error ;
int try_to_demote (_au0_oper , _au0_t1 , _au0_t2 )TOK _au0_oper ;

# 1722 ""
Ptype _au0_t1 ;

# 1722 ""
Ptype _au0_t2 ;
{ 
# 1724 ""
Pname _au1_n1 ;
Pclass _au1_c1 ;
Pname _au1_n2 ;
Pclass _au1_c2 ;
Ptype _au1_lt ;
Ptype _au1_rt ;

# 1724 ""
_au1_n1 = (_au0_t1 ? _type_is_cl_obj ( _au0_t1 ) : (((struct name *)0 )));
_au1_c1 = (_au1_n1 ? (((struct classdef *)_au1_n1 -> _expr__O4.__C4_tp )): (((struct classdef *)0 )));
_au1_n2 = (_au0_t2 ? _type_is_cl_obj ( _au0_t2 ) : (((struct name *)0 )));
_au1_c2 = (_au1_n2 ? (((struct classdef *)_au1_n2 -> _expr__O4.__C4_tp )): (((struct classdef *)0 )));
_au1_lt = _au0_t1 ;
_au1_rt = _au0_t2 ;
Lcoerce = (Rcoerce = 0 );
if (_au1_c1 )
# 1732 ""
switch (_au0_oper ){ 
# 1733 ""
case 70 : 
# 1734 ""
case 126 : 
# 1735 ""
case 127 : 
# 1736 ""
case 128 : 
# 1737 ""
case 129 : 
# 1738 ""
case
# 1738 ""
130 : 
# 1739 ""
case 131 : 
# 1740 ""
case 132 : 
# 1741 ""
case 133 : 
# 1742 ""
case 134 : 
# 1743 ""
case 135 : 
# 1744 ""
if (_table_look ( _au1_c1 ->
# 1744 ""
_classdef_memtbl , "__as", (unsigned char )0 ) )return (int )0 ;
}
else 
# 1747 ""
switch (_au0_oper ){ 
# 1748 ""
case 112 : 
# 1749 ""
case 48 : 
# 1750 ""
case 49 : 
# 1751 ""
return (int )0 ;
}
if (_au1_c1 ){ 
# 1754 ""
{ Pname _au2_on1 ;

# 1754 ""
_au2_on1 = _au1_c1 -> _classdef_conv ;

# 1754 ""
for(;_au2_on1 ;_au2_on1 = _au2_on1 -> _name_n_list ) { 
# 1755 ""
Pfct _au3_f ;

# 1757 ""
Pname _au3_cn ;

# 1755 ""
_au3_f = (((struct fct *)_au2_on1 -> _expr__O4.__C4_tp ));
_au1_lt = _au3_f -> _fct_returns ;
_au3_cn = _type_is_cl_obj ( _au1_lt ) ;
if (_au3_cn && ((Lcoerce == 0 )|| _type_check ( Lcoerce -> _expr__O4.__C4_tp , (struct type *)_au3_f , (unsigned char )0 ) )){ 
# 1759 ""
Pclass _au4_cl ;
# 1759 ""

# 1760 ""
Pname _au4_n ;

# 1762 ""
Pfct _au4_nf ;

# 1759 ""
_au4_cl = (((struct classdef *)_au3_cn -> _expr__O4.__C4_tp ));
_au4_n = _classdef_has_oper ( _au4_cl , _au0_oper ) ;
if (_au4_n == 0 )continue ;
_au4_nf = (((struct fct *)_au4_n -> _expr__O4.__C4_tp ));
if (_au4_nf -> _node_base == 108 ){ 
# 1764 ""
if ((_au4_nf -> _fct_nargs == 1 )&& ((_type_check ( _au4_nf -> _fct_argtype -> _expr__O4.__C4_tp , _au0_t2 , (unsigned
# 1764 ""
char )136 ) == 0 )|| (can_coerce ( _au4_nf -> _fct_argtype -> _expr__O4.__C4_tp , _au0_t2 ) == 1 )))
# 1767 ""
{ 
# 1768 ""
if (Lcoerce )return 2 ;
# 1768 ""

# 1769 ""
Lcoerce = _au2_on1 ;
}
}
else { 
# 1773 ""
{ Plist _au5_gl ;

# 1773 ""
_au5_gl = (((struct gen *)_au4_nf ))-> _gen_fct_list ;

# 1773 ""
for(;_au5_gl ;_au5_gl = _au5_gl -> _name_list_l ) { 
# 1774 ""
Pfct _au6_nf ;

# 1774 ""
_au6_nf = (((struct fct *)_au5_gl -> _name_list_f -> _expr__O4.__C4_tp ));
if ((_au6_nf -> _fct_nargs == 1 )&& ((_type_check ( _au6_nf -> _fct_argtype -> _expr__O4.__C4_tp , _au0_t2 , (unsigned char )136 ) == 0 )||
# 1775 ""
(can_coerce ( _au6_nf -> _fct_argtype -> _expr__O4.__C4_tp , _au0_t2 ) == 1 )))
# 1778 ""
{ 
# 1779 ""
if (Lcoerce )return 2 ;
Lcoerce = _au2_on1 ;
}
}
}
}

# 1784 ""
continue ;
}
if (_au1_c2 ){ 
# 1787 ""
{ Pname _au4_on2 ;

# 1787 ""
_au4_on2 = _au1_c2 -> _classdef_conv ;

# 1787 ""
for(;_au4_on2 ;_au4_on2 = _au4_on2 -> _name_n_list ) { 
# 1788 ""
Pfct _au5_f ;

# 1792 ""
int _au5_r1 ;
int _au5_r2 ;

# 1788 ""
_au5_f = (((struct fct *)_au4_on2 -> _expr__O4.__C4_tp ));
_au1_rt = _au5_f -> _fct_returns ;
if (_type_is_cl_obj ( _au1_rt ) )continue ;
suppress_error = 1 ;
_au5_r1 = _type_kind ( _au1_lt , _au0_oper , (unsigned char )0 ) ;

# 1792 ""
_au5_r2 = _type_kind ( _au1_rt , _au0_oper , (unsigned char )0 ) ;

# 1794 ""
if (np_promote ( _au0_oper , (unsigned char )_au5_r1 , (unsigned char )_au5_r2 , _au1_lt , _au1_rt , (unsigned char )1 )
# 1794 ""
!= (struct type *)any_type ){ 
# 1795 ""
if (Lcoerce ){ 
# 1796 ""
suppress_error = 0 ;
return 2 ;
}
Lcoerce = _au2_on1 ;
Rcoerce = _au4_on2 ;
}

# 1801 ""
;
suppress_error = 0 ;
}
}
}
else 
# 1805 ""
if (_au1_rt ){ 
# 1806 ""
suppress_error = 1 ;
{ int _au4_r1 ;
int _au4_r2 ;

# 1807 ""
_au4_r1 = _type_kind ( _au1_lt , _au0_oper , (unsigned char )0 ) ;
_au4_r2 = _type_kind ( _au1_rt , _au0_oper , (unsigned char )0 ) ;
if (np_promote ( _au0_oper , (unsigned char )_au4_r1 , (unsigned char )_au4_r2 , _au1_lt , _au1_rt , (unsigned char )1 )
# 1809 ""
!= (struct type *)any_type ){ 
# 1810 ""
if (Lcoerce ){ 
# 1811 ""
suppress_error = 0 ;
return 2 ;
}
Lcoerce = _au2_on1 ;
}

# 1815 ""
;
suppress_error = 0 ;
}
}
else 
# 1818 ""
{ 
# 1819 ""
if (Lcoerce )return 2 ;
Lcoerce = _au2_on1 ;
}
}
}
}
else 
# 1824 ""
if (_au1_c2 ){ 
# 1825 ""
{ Pname _au2_on ;

# 1825 ""
_au2_on = _au1_c2 -> _classdef_conv ;

# 1825 ""
for(;_au2_on ;_au2_on = _au2_on -> _name_n_list ) { 
# 1826 ""
Pfct _au3_f ;

# 1828 ""
Pname _au3_cn ;

# 1850 ""
int _au3_r1 ;
int _au3_r2 ;

# 1826 ""
_au3_f = (((struct fct *)_au2_on -> _expr__O4.__C4_tp ));
_au1_rt = _au3_f -> _fct_returns ;
_au3_cn = _type_is_cl_obj ( _au1_rt ) ;
if (_au3_cn && ((Rcoerce == 0 )|| _type_check ( Rcoerce -> _expr__O4.__C4_tp , (struct type *)_au3_f , (unsigned char )0 ) )){ 
# 1830 ""
Pclass _au4_cl ;
# 1830 ""

# 1831 ""
Pname _au4_n ;

# 1833 ""
Pfct _au4_nf ;

# 1830 ""
_au4_cl = (((struct classdef *)_au3_cn -> _expr__O4.__C4_tp ));
_au4_n = _classdef_has_oper ( _au4_cl , _au0_oper ) ;
if (_au4_n == 0 )continue ;
_au4_nf = (((struct fct *)_au4_n -> _expr__O4.__C4_tp ));
if (_au4_nf -> _node_base == 108 ){ 
# 1835 ""
if (_au4_nf -> _fct_nargs == 0 ){ 
# 1836 ""
if (Lcoerce || Rcoerce )return 2 ;
Rcoerce = _au2_on ;
}
}
else { 
# 1841 ""
{ Plist _au5_gl ;

# 1841 ""
_au5_gl = (((struct gen *)_au4_nf ))-> _gen_fct_list ;

# 1841 ""
for(;_au5_gl ;_au5_gl = _au5_gl -> _name_list_l ) 
# 1842 ""
if ((((struct fct *)_au5_gl -> _name_list_f -> _expr__O4.__C4_tp ))-> _fct_nargs == 0 ){ 
# 1843 ""
if (Lcoerce || Rcoerce )return 2 ;
# 1843 ""

# 1844 ""
Rcoerce = _au2_on ;
}
}
}

# 1847 ""
continue ;
}
suppress_error = 1 ;
_au3_r1 = _type_kind ( _au1_lt , _au0_oper , (unsigned char )0 ) ;

# 1850 ""
_au3_r2 = _type_kind ( _au1_rt , _au0_oper , (unsigned char )0 ) ;

# 1852 ""
if (np_promote ( _au0_oper , (unsigned char )_au3_r1 , (unsigned char )_au3_r2 , _au1_lt , _au1_rt , (unsigned char )1 )
# 1852 ""
!= (struct type *)any_type ){ 
# 1853 ""
if (Lcoerce || Rcoerce ){ 
# 1854 ""
suppress_error = 0 ;
return 2 ;
}
Rcoerce = _au2_on ;
}
suppress_error = 0 ;
}
}
}

# 1862 ""
return (Lcoerce || Rcoerce );
}
;

# 1864 ""
Pexpr _expr_try_to_overload (_au0_this , _au0_tbl )
# 557 ""
struct expr *_au0_this ;

# 1864 ""
Ptable _au0_tbl ;
{ 
# 1866 ""
Pname _au1_n1 ;
Ptype _au1_t1 ;

# 1874 ""
TOK _au1_bb ;

# 1882 ""
Pname _au1_n2 ;
Ptype _au1_t2 ;

# 1892 ""
Pexpr _au1_oe2 ;
Pexpr _au1_ee2 ;
Pexpr _au1_ee1 ;
char *_au1_obb ;
Pname _au1_gname ;
int _au1_go ;

# 1866 ""
_au1_n1 = 0 ;
_au1_t1 = 0 ;
if (_au0_this -> _expr__O5.__C5_e1 ){ 
# 1869 ""
_au1_t1 = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
{ Ptype _au2_tpx ;

# 1870 ""
_au2_tpx = _au1_t1 ;
while (_au2_tpx -> _node_base == 97 )_au2_tpx = (((struct basetype *)_au2_tpx ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
_au1_n1 = _type_is_cl_obj ( _au2_tpx ) ;
}
}

# 1874 ""
_au1_bb = _au0_this -> _node_base ;
switch (_au1_bb ){ 
# 1876 ""
case 111 : 
# 1877 ""
if (_au0_this -> _expr__O6.__C6_e2 == 0 )_au1_bb = 50 ;
case 109 : 
# 1879 ""
case 146 : 
# 1880 ""
if (_au1_n1 == 0 )return (struct expr *)0 ;
}
_au1_n2 = 0 ;

# 1882 ""
_au1_t2 = 0 ;

# 1884 ""
if (_au0_this -> _expr__O6.__C6_e2 && (_au0_this -> _expr__O6.__C6_e2 -> _node_base != 140 )){ 
# 1885 ""
_au1_t2 = _au0_this -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp ;
{ Ptype _au2_tpx ;

# 1886 ""
_au2_tpx = _au1_t2 ;
while (_au2_tpx -> _node_base == 97 )_au2_tpx = (((struct basetype *)_au2_tpx ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
_au1_n2 = _type_is_cl_obj ( _au2_tpx ) ;
}
}

# 1890 ""
if ((_au1_n1 == 0 )&& (_au1_n2 == 0 ))return (struct expr *)0 ;
if (_au1_n1 && (_au1_n1 -> _expr__O4.__C4_tp == 0 ))return (struct expr *)0 ;
_au1_oe2 = _au0_this -> _expr__O6.__C6_e2 ;

# 1892 ""
_au1_ee2 = ((_au0_this -> _expr__O6.__C6_e2 && (_au0_this -> _expr__O6.__C6_e2 -> _node_base != 140 ))? (_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned
# 1892 ""
char )140 , _au0_this -> _expr__O6.__C6_e2 , (struct expr *)0 ) ): (((struct expr *)0 )));

# 1892 ""
_au1_ee1 = (_au0_this -> _expr__O5.__C5_e1 ? _expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_this -> _expr__O5.__C5_e1 , _au0_this -> _expr__O6.__C6_e2 ) :
# 1892 ""
_au1_ee2 );

# 1892 ""
_au1_obb = oper_name ( _au1_bb ) ;

# 1892 ""
_au1_gname = _table_look ( gtbl , _au1_obb , (unsigned char )0 ) ;

# 1892 ""
_au1_go = (_au1_gname ? over_call ( _au1_gname , _au1_ee1 ) : 0);

# 1898 ""
if (_au1_go )_au1_gname = Nover ;
if (_au1_n1 ){ 
# 1900 ""
if (_au1_bb == 70 ){ 
# 1901 ""
Pclass _au3_c1 ;

# 1901 ""
_au3_c1 = (((struct classdef *)_au1_n1 -> _expr__O4.__C4_tp ));
if (_table_look ( _au3_c1 -> _classdef_memtbl , _au1_obb , (unsigned char )0 ) == 0 ){ 
# 1903 ""
Pclass _au4_bcl ;

# 1903 ""
_au4_bcl = (_au3_c1 -> _classdef_baselist ? _au3_c1 -> _classdef_baselist -> _basecl_bclass : (((struct classdef *)0 )));
if ((_au1_n2 == 0 )|| (((((struct classdef *)_au1_n2 -> _expr__O4.__C4_tp ))!= _au3_c1 )&& (_classdef_has_base ( ((struct classdef *)_au1_n2 -> _expr__O4.__C4_tp ), _au3_c1 ) == 0 )))
# 1906 ""
{
# 1906 ""

# 1907 ""
if (2 < _au1_go )goto glob ;
return (struct expr *)0 ;
}
if ((_au4_bcl && (_au3_c1 -> _classdef_obj_size != _au4_bcl -> _classdef_obj_size ))&& _table_look ( _au4_bcl -> _classdef_memtbl , _au1_obb , (unsigned char )0 ) )
# 1912 ""
{
# 1912 ""

# 1913 ""
goto mkas ;
}
if (_au3_c1 -> _classdef_c_xref & 13){ 
# 1916 ""
mkas :
# 1917 ""
if (2 < _au1_go )goto glob ;
return (make_assignment ( _au1_n1 ) ? _expr_try_to_overload ( _au0_this , _au0_tbl ) : (((struct expr *)0 )));
}
return (struct expr *)0 ;
}
}
{ Pexpr _au2_mn ;
Pname _au2_mname ;

# 1923 ""
_au2_mn = _classdef_find_name ( ((struct classdef *)_au1_n1 -> _expr__O4.__C4_tp ), _au1_obb , (struct classdef *)0 ) ;
_au2_mname = (((struct name *)_au2_mn ));
if (_au2_mname == 0 )goto glob ;
zaq :
# 1927 ""
switch (_au2_mname -> _node_base ){ 
# 1928 ""
case 44 : 
# 1929 ""
case 177 : 
# 1930 ""
_au2_mname = (((struct name *)(((struct expr *)_au2_mname ))-> _expr__O7.__C7_mem ));
goto zaq ;
}
{ int _au2_mo ;

# 1933 ""
_au2_mo = over_call ( _au2_mname , _au0_this -> _expr__O6.__C6_e2 ) ;
if ((_au2_mo == 0 )|| (_au2_mo < _au1_go ))
# 1935 ""
goto glob ;
else if (_au2_mo && (_au2_mo == _au1_go )){ 
# 1937 ""
if (_au1_gname -> _expr__O4.__C4_tp -> _node_base == 76 ){ 
# 1938 ""
{ Plist _au4_l ;

# 1938 ""
_au4_l = (((struct gen *)_au1_gname -> _expr__O4.__C4_tp ))-> _gen_fct_list ;

# 1938 ""
for(;_au4_l ;_au4_l = _au4_l -> _name_list_l ) { 
# 1939 ""
Pname _au5_n ;
int _au5_x ;

# 1939 ""
_au5_n = _au4_l -> _name_list_f ;
_au5_x = over_call ( _au5_n , _au1_ee1 ) ;
if (_au5_x == _au1_go ){ 
# 1942 ""
_au1_gname = _au5_n ;
break ;
}
}
}
}

# 1947 ""
{ Pname _au3_aa ;
Pptr _au3_p ;
Ptype _au3_gt1 ;

# 1947 ""
_au3_aa = (((struct fct *)_au1_gname -> _expr__O4.__C4_tp ))-> _fct_argtype ;

# 1949 ""
_au3_gt1 = _au3_aa -> _expr__O4.__C4_tp ;
if (_au3_p = _type_is_ref ( _au3_gt1 ) )_au3_gt1 = _au3_p -> _pvtyp_typ ;
{ Ptype _au3_gt2 ;

# 1951 ""
_au3_gt2 = _au3_aa -> _name_n_list -> _expr__O4.__C4_tp ;
if (_au2_mname -> _expr__O4.__C4_tp -> _node_base == 76 ){ 
# 1953 ""
{ Plist _au4_l ;

# 1953 ""
_au4_l = (((struct gen *)_au2_mname -> _expr__O4.__C4_tp ))-> _gen_fct_list ;

# 1953 ""
for(;_au4_l ;_au4_l = _au4_l -> _name_list_l ) { 
# 1954 ""
Pname _au5_n ;
int _au5_x ;

# 1954 ""
_au5_n = _au4_l -> _name_list_f ;
_au5_x = over_call ( _au5_n , _au0_this -> _expr__O6.__C6_e2 ) ;
if (_au5_x == _au2_mo ){ 
# 1957 ""
_au2_mname = _au5_n ;
break ;
}
}
}
}

# 1962 ""
{ Ptype _au3_mt1 ;

# 1962 ""
_au3_mt1 = (((struct fct *)_au2_mname -> _expr__O4.__C4_tp ))-> _fct_f_this -> _expr__O4.__C4_tp ;
_au3_mt1 = (((struct ptr *)_au3_mt1 ))-> _pvtyp_typ ;
{ Ptype _au3_mt2 ;
Pname _au3_mm ;
Pname _au3_a1 ;

# 1964 ""
_au3_mt2 = (((struct fct *)_au2_mname -> _expr__O4.__C4_tp ))-> _fct_argtype -> _expr__O4.__C4_tp ;
_au3_mm = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au3_a1 = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au3_a1 -> _expr__O4.__C4_tp = _au3_mt1 ;
{ Pname _au3_a2 ;

# 1968 ""
_au3_a2 = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au3_a2 -> _expr__O4.__C4_tp = _au3_mt2 ;
_au3_a1 -> _name_n_list = _au3_a2 ;
_au3_mm -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)void_type , _au3_a1 , (unsigned char )2 ) ;
{ Pname _au3_gg ;
Pname _au3_a3 ;

# 1972 ""
_au3_gg = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au3_a3 = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au3_a3 -> _expr__O4.__C4_tp = _au3_gt1 ;
{ Pname _au3_a4 ;

# 1979 ""
extern Pname dominate ();

# 1975 ""
_au3_a4 = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;
_au3_a4 -> _expr__O4.__C4_tp = _au3_gt2 ;
_au3_a3 -> _name_n_list = _au3_a4 ;
_au3_gg -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)void_type , _au3_a3 , (unsigned char )1 ) ;
;
_au3_aa = dominate ( _au3_gg , _au3_mm , _au1_ee1 , (int )0 , 1 ) ;
_name__dtor ( _au3_a1 , 1) ;
_name__dtor ( _au3_a2 , 1) ;
_name__dtor ( _au3_a3 , 1) ;
_name__dtor ( _au3_a4 , 1) ;
_delete ( (char *)_au3_gg -> _expr__O4.__C4_tp ) ;
_delete ( (char *)_au3_mm -> _expr__O4.__C4_tp ) ;
if (_au3_aa == 0 ){ 
# 1988 ""
_name__dtor ( _au3_gg , 1) ;
_name__dtor ( _au3_mm , 1) ;
{ 
# 2125 ""
struct ea _au0__V51 ;

# 2125 ""
struct ea _au0__V52 ;

# 2125 ""
struct ea _au0__V53 ;

# 1990 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous operandTs%n and%t for%k", (struct ea *)( ( (((struct ea *)(& _au0__V51 ))-> _ea__O1.__C1_p = ((char *)_au1_n1 )), ((((struct ea *)(&
# 1990 ""
_au0__V51 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V52 ))-> _ea__O1.__C1_p = ((char *)_au1_t2 )), ((((struct ea *)(&
# 1990 ""
_au0__V52 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V53 ))-> _ea__O1.__C1_i = ((long )_au1_bb )), ((((struct ea *)(&
# 1990 ""
_au0__V53 ))))) ) , (struct ea *)ea0 ) ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
} }
else if (_au3_aa == _au3_gg ){ 
# 1995 ""
_name__dtor ( _au3_gg , 1) ;
_name__dtor ( _au3_mm , 1) ;
goto glob ;
}
_name__dtor ( _au3_gg , 1) ;
_name__dtor ( _au3_mm , 1) ;
}
}
}
}
}
}
}
}
else 
# 2002 ""
if (_au2_mo < 2 ){ 
# 2003 ""
if (try_to_demote ( _au1_bb , _au1_t1 , _au1_t2 ) )
# 2004 ""
{ 
# 2125 ""
struct ea _au0__V54 ;

# 2004 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous use of overloaded%k", (struct ea *)( ( (((struct ea *)(& _au0__V54 ))-> _ea__O1.__C1_i = ((long )_au1_bb )), ((((struct ea *)(&
# 2004 ""
_au0__V54 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au0_this -> _node_base = 146 ;
{ Pname _au2_xx ;

# 2008 ""
struct ref *_au0__Xthis__ctor_ref ;

# 2007 ""
_au2_xx = (struct name *)_name__ctor ( (struct name *)0 , _au2_mname -> _expr__O5.__C5_string ) ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct
# 2008 ""
expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct
# 2008 ""
expr *)_au2_xx )), ((_au0__Xthis__ctor_ref ))) ) ) ;
if (_au1_ee1 )_expr__dtor ( _au1_ee1 , 1) ;
return _expr_typ ( _au0_this , _au0_tbl ) ;
}
}
}
}

# 2012 ""
if (_au1_n2 && (_au0_this -> _expr__O5.__C5_e1 == 0 )){ 
# 2013 ""
Pexpr _au2_mn ;
Pname _au2_mname ;

# 2013 ""
_au2_mn = _classdef_find_name ( ((struct classdef *)_au1_n2 -> _expr__O4.__C4_tp ), _au1_obb , (struct classdef *)0 ) ;
_au2_mname = (((struct name *)_au2_mn ));
if (_au2_mname == 0 )goto glob ;
zaqq :
# 2017 ""
switch (_au2_mname -> _node_base ){ 
# 2018 ""
case 44 : 
# 2019 ""
case 177 : 
# 2020 ""
_au2_mname = (((struct name *)(((struct expr *)_au2_mname ))-> _expr__O7.__C7_mem ));
goto zaqq ;
}
switch (_au2_mname -> _name_n_scope ){ 
# 2024 ""
default : goto glob ;
case 0 : 
# 2026 ""
case 25 : break ;
}
{ int _au2_mo ;

# 2028 ""
_au2_mo = over_call ( _au2_mname , (struct expr *)0 ) ;
if ((_au2_mo == 0 )|| (_au2_mo < _au1_go ))
# 2030 ""
goto glob ;
else if (_au2_mo == _au1_go ){ 
# 2032 ""
{ 
# 2125 ""
struct ea _au0__V55 ;

# 2125 ""
struct ea _au0__V56 ;

# 2032 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous operandT%n for%k", (struct ea *)( ( (((struct ea *)(& _au0__V55 ))-> _ea__O1.__C1_p = ((char *)_au1_n2 )), ((((struct ea *)(&
# 2032 ""
_au0__V55 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V56 ))-> _ea__O1.__C1_i = ((long )_au1_bb )), ((((struct ea *)(&
# 2032 ""
_au0__V56 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
_au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
} }
else if (_au2_mo < 2 ){ 
# 2037 ""
if (try_to_demote ( _au1_bb , _au1_t1 , _au1_t2 ) )
# 2038 ""
{ 
# 2125 ""
struct ea _au0__V57 ;

# 2038 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous use of overloaded%k", (struct ea *)( ( (((struct ea *)(& _au0__V57 ))-> _ea__O1.__C1_i = ((long )_au1_bb )), ((((struct ea *)(&
# 2038 ""
_au0__V57 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_au0_this -> _node_base = 146 ;
{ Pname _au2_xx ;

# 2042 ""
struct ref *_au0__Xthis__ctor_ref ;

# 2041 ""
_au2_xx = (struct name *)_name__ctor ( (struct name *)0 , Nover -> _expr__O5.__C5_string ) ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct
# 2042 ""
expr *)_au0__Xthis__ctor_ref ), ((unsigned char )45 ), _au1_oe2 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au2_xx )),
# 2042 ""
((_au0__Xthis__ctor_ref ))) ) ) ;
_au0_this -> _expr__O6.__C6_e2 = 0 ;
if (_au1_ee2 )_expr__dtor ( _au1_ee2 , 1) ;
if (_au1_ee1 && (_au1_ee1 != _au1_ee2 ))_expr__dtor ( _au1_ee1 , 1) ;
return _expr_typ ( _au0_this , _au0_tbl ) ;
}
}
}

# 2048 ""
glob :
# 2049 ""
if (_au1_go ){ 
# 2050 ""
if (_au1_go < 2 ){ 
# 2051 ""
if (try_to_demote ( _au1_bb , _au1_t1 , _au1_t2 ) )
# 2052 ""
{ 
# 2125 ""
struct ea _au0__V58 ;

# 2125 ""
struct ea _au0__V59 ;

# 2125 ""
struct ea _au0__V60 ;

# 2052 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous use of overloaded%k: %t and %t", (struct ea *)( ( (((struct ea *)(& _au0__V58 ))-> _ea__O1.__C1_i = ((long )_au1_bb )), ((((struct ea *)(&
# 2052 ""
_au0__V58 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V59 ))-> _ea__O1.__C1_p = ((char *)_au1_t1 )), ((((struct ea *)(&
# 2052 ""
_au0__V59 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V60 ))-> _ea__O1.__C1_p = ((char *)_au1_t2 )), ((((struct ea *)(&
# 2052 ""
_au0__V60 ))))) ) , (struct ea *)ea0 ) ;
} }
_au0_this -> _node_base = 146 ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_name__ctor ( (struct name *)0 , _au1_gname -> _expr__O5.__C5_string ) ;
(((struct name *)_au0_this -> _expr__O5.__C5_e1 ))-> _name__O8.__C8_n_qualifier = sta_name ;
_au0_this -> _expr__O6.__C6_e2 = _au1_ee1 ;
return _expr_typ ( _au0_this , _au0_tbl ) ;
}
if (_au1_ee2 )_expr__dtor ( _au1_ee2 , 1) ;
if (_au1_ee1 && (_au1_ee1 != _au1_ee2 ))_expr__dtor ( _au1_ee1 , 1) ;
_au0_this -> _expr__O6.__C6_e2 = _au1_oe2 ;
switch (_au1_bb ){ 
# 2064 ""
case 71 : 
# 2065 ""
case 147 : 
# 2066 ""
case 145 : 
# 2067 ""
return (struct expr *)0 ;
case 70 : 
# 2069 ""
if ((_au1_n1 && _au1_n2 )&& ((_au1_n1 -> _expr__O4.__C4_tp == _au1_n2 -> _expr__O4.__C4_tp )|| _classdef_has_base ( ((struct classdef *)_au1_n2 -> _expr__O4.__C4_tp ), ((struct
# 2069 ""
classdef *)_au1_n1 -> _expr__O4.__C4_tp )) ))
# 2071 ""
{ 
# 2072 ""
if (make_assignment ( _au1_n1 ) )
# 2073 ""
return _expr_try_to_overload ( _au0_this , _au0_tbl ) ;
else 
# 2075 ""
return (struct expr *)0 ;
}
case 111 : 
# 2078 ""
case 109 : 
# 2079 ""
if (_au1_n1 == 0 )break ;
default : 
# 2081 ""
if ((_au1_n1 && (((struct classdef *)_au1_n1 -> _expr__O4.__C4_tp ))-> _classdef_conv )&& ((_au1_bb == 66 )|| (_au1_bb == 67 )))
# 2083 ""
{ 
# 2084 ""
_au0_this -> _expr__O5.__C5_e1 =
# 2084 ""
check_cond ( _au0_this -> _expr__O5.__C5_e1 , _au1_bb , _au0_tbl ) ;
return (struct expr *)0 ;
}
if ((_au1_n2 && (((struct classdef *)_au1_n2 -> _expr__O4.__C4_tp ))-> _classdef_conv )&& (((_au1_bb == 66 )|| (_au1_bb == 67 ))|| (_au1_bb == 46 )))
# 2089 ""
{ 
# 2090 ""
_au0_this -> _expr__O6.__C6_e2 =
# 2090 ""
check_cond ( _au0_this -> _expr__O6.__C6_e2 , _au1_bb , _au0_tbl ) ;
return (struct expr *)0 ;
}
switch (try_to_demote ( _au1_bb , _au1_t1 , _au1_t2 ) ){ 
# 2094 ""
default : 
# 2095 ""
if (Lcoerce ){ 
# 2125 ""
struct ea _au0__V61 ;

# 2095 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous conversion of%n", (struct ea *)( ( (((struct ea *)(& _au0__V61 ))-> _ea__O1.__C1_p = ((char *)_au1_n1 )), ((((struct ea *)(&
# 2095 ""
_au0__V61 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (Rcoerce ){ 
# 2125 ""
struct ea _au0__V62 ;

# 2096 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous conversion of%n", (struct ea *)( ( (((struct ea *)(& _au0__V62 ))-> _ea__O1.__C1_p = ((char *)_au1_n2 )), ((((struct ea *)(&
# 2096 ""
_au0__V62 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} case 0 : 
# 2098 ""
break ;
case 1 : 
# 2100 ""
if (Lcoerce ){ 
# 2101 ""
Pname _au4_xx ;
Pref _au4_r ;

# 2103 ""
struct ref *_au0__Xthis__ctor_ref ;

# 2101 ""
_au4_xx = (struct name *)_name__ctor ( (struct name *)0 , Lcoerce -> _expr__O5.__C5_string ) ;
_au4_r = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 2102 ""
((unsigned char )45 ), _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au4_xx )),
# 2102 ""
((_au0__Xthis__ctor_ref ))) ) ) ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , (struct expr *)_au4_r , (struct expr *)0 ) ;
# 2103 ""
}

# 2105 ""
if (Rcoerce ){ 
# 2106 ""
Pname _au4_xx ;
Pref _au4_r ;

# 2108 ""
struct ref *_au0__Xthis__ctor_ref ;

# 2106 ""
_au4_xx = (struct name *)_name__ctor ( (struct name *)0 , Rcoerce -> _expr__O5.__C5_string ) ;
_au4_r = (struct ref *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 2107 ""
((unsigned char )45 ), _au0_this -> _expr__O6.__C6_e2 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au4_xx )),
# 2107 ""
((_au0__Xthis__ctor_ref ))) ) ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , (struct expr *)_au4_r , (struct expr *)0 ) ;
# 2108 ""
}

# 2110 ""
return _expr_typ ( _au0_this , _au0_tbl ) ;
}
switch (_au1_bb ){ 
# 2113 ""
case 71 : 
# 2114 ""
case 112 : 
# 2115 ""
return (struct expr *)0 ;
}
if (_au1_t1 && _au1_t2 )
# 2118 ""
{ 
# 2125 ""
struct ea _au0__V63 ;

# 2125 ""
struct ea _au0__V64 ;

# 2125 ""
struct ea _au0__V65 ;

# 2118 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad operandTs%t%t for%k", (struct ea *)( ( (((struct ea *)(& _au0__V63 ))-> _ea__O1.__C1_p = ((char *)_au1_t1 )), ((((struct ea *)(&
# 2118 ""
_au0__V63 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V64 ))-> _ea__O1.__C1_p = ((char *)_au1_t2 )), ((((struct ea *)(&
# 2118 ""
_au0__V64 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V65 ))-> _ea__O1.__C1_i = ((long )_au1_bb )), ((((struct ea *)(&
# 2118 ""
_au0__V65 ))))) ) , (struct ea *)ea0 ) ;
} else 
# 2120 ""
{ 
# 2125 ""
struct ea _au0__V66 ;

# 2125 ""
struct ea _au0__V67 ;

# 2120 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"bad operandT%t for%k", (struct ea *)( ( (((struct ea *)(& _au0__V66 ))-> _ea__O1.__C1_p = ((char *)(_au1_t1 ? _au1_t1 : _au1_t2 ))),
# 2120 ""
((((struct ea *)(& _au0__V66 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V67 ))-> _ea__O1.__C1_i = ((long )_au1_bb )),
# 2120 ""
((((struct ea *)(& _au0__V67 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_this -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_this ;
}
return (struct expr *)0 ;
}
;

# 2126 ""
extern Pexpr cast_cptr (_au0_ccl , _au0_ee , _au0_tbl , _au0_real_cast )Pclass _au0_ccl ;

# 2126 ""
Pexpr _au0_ee ;

# 2126 ""
Ptable _au0_tbl ;

# 2126 ""
int _au0_real_cast ;
{ 
# 2128 ""
Ptype _au1_etp ;

# 2130 ""
Pname _au1_on ;

# 2132 ""
Pclass _au1_ocl ;

# 2134 ""
int _au1_oo ;
Pexpr _au1_r ;

# 2128 ""
_au1_etp = (struct type *)_type_is_ptr_or_ref ( _au0_ee -> _expr__O4.__C4_tp ) ;
if (_au1_etp == 0 )return _au0_ee ;
_au1_on = _type_is_cl_obj ( (((struct ptr *)_au1_etp ))-> _pvtyp_typ ) ;
if (_au1_on == 0 )return _au0_ee ;
_au1_ocl = (((struct classdef *)_au1_on -> _expr__O4.__C4_tp ));
if (((_au1_ocl == _au0_ccl )|| (_au0_ccl == 0 ))|| (_au1_ocl == 0 ))return _au0_ee ;
_au1_oo = 0 ;

# 2134 ""
_au1_r = 0 ;

# 2136 ""
if (_au1_ocl -> _classdef_baselist && ((_au1_ocl -> _classdef_baselist -> _basecl_bclass != _au0_ccl )|| (_au1_ocl -> _classdef_baselist -> _node_base != 85 )))
# 2137 ""
{ 
# 2138 ""
Nptr = 0 ;
_clist_clear ( vcllist ) ;
vcllist = 0 ;
{ int _au2_x ;

# 2141 ""
_au2_x = is_unique_base ( _au1_ocl , _au0_ccl -> _classdef_string , (int )0 , (int )0 ) ;
if (Nvis ){ 
# 2143 ""
if (_au0_real_cast == 0 )
# 2144 ""
{ 
# 2235 ""
struct ea _au0__V68 ;

# 2235 ""
struct ea _au0__V69 ;

# 2144 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cast:%n* ->B%t*; privateBC", (struct ea *)( ( (((struct ea *)(& _au0__V68 ))-> _ea__O1.__C1_p = ((char *)_au1_on )), ((((struct ea *)(&
# 2144 ""
_au0__V68 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V69 ))-> _ea__O1.__C1_p = ((char *)_au0_ccl )), ((((struct ea *)(&
# 2144 ""
_au0__V69 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (warning_opt )
# 2146 ""
{ 
# 2235 ""
struct ea _au0__V70 ;

# 2235 ""
struct ea _au0__V71 ;

# 2146 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"cast:%n* ->B%t*; privateBC", (struct ea *)( ( (((struct ea *)(& _au0__V70 ))-> _ea__O1.__C1_p = ((char *)_au1_on )),
# 2146 ""
((((struct ea *)(& _au0__V70 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V71 ))-> _ea__O1.__C1_p = ((char *)_au0_ccl )),
# 2146 ""
((((struct ea *)(& _au0__V71 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_real_cast = 1 ;
Nvis = 0 ;
}
switch (_au2_x ){ 
# 2151 ""
default : 
# 2152 ""
{ 
# 2235 ""
struct ea _au0__V72 ;

# 2235 ""
struct ea _au0__V73 ;

# 2235 ""
struct ea _au0__V74 ;

# 2152 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cast:%n* ->B%t*;%t isB more than once", (struct ea *)( ( (((struct ea *)(& _au0__V72 ))-> _ea__O1.__C1_p = ((char *)_au1_on )), ((((struct ea *)(&
# 2152 ""
_au0__V72 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V73 ))-> _ea__O1.__C1_p = ((char *)_au0_ccl )), ((((struct ea *)(&
# 2152 ""
_au0__V73 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V74 ))-> _ea__O1.__C1_p = ((char *)_au0_ccl )), ((((struct ea *)(&
# 2152 ""
_au0__V74 ))))) ) , (struct ea *)ea0 ) ;
case 0 : 
# 2154 ""
break ;
case 1 : 
# 2156 ""
_au1_oo = Noffset ;
break ;
} }
if (Nptr ){ 
# 2160 ""
if (_au1_ocl -> _classdef_c_body == 1 )_classdef_dcl_print ( _au1_ocl , (struct name *)0 ) ;
Nptr -> _expr__O7.__C7_mem = _au0_ee ;
Nptr -> _expr__O5.__C5_i1 = 3 ;
if ((_au0_ee -> _node_base == 112 )|| (_au0_ee -> _node_base == 145 ))
# 2164 ""
_au0_ee = Nptr ;
else { 
# 2166 ""
Pexpr _au4_p ;
extern int nin ;

# 2166 ""
_au4_p = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )68 , Nptr , zero ) ;

# 2168 ""
nin = 1 ;
if (_expr_not_simple ( _au0_ee ) ){ 
# 2170 ""
Ptype _au5_t ;
Pname _au5_pp ;

# 2170 ""
_au5_t = _au0_ee -> _expr__O4.__C4_tp ;
_au5_pp = make_tmp ( 'N' , _au5_t , _au0_tbl ) ;
(((struct name *)_au5_pp ))-> _name_n_assigned_to = 1 ;
_au0_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au5_pp , _au0_ee ) ;
_au0_ee -> _expr__O4.__C4_tp = _au5_t ;
Nptr -> _expr__O7.__C7_mem = (struct expr *)_au5_pp ;
}
nin = 0 ;
_au4_p -> _expr__O7.__C7_cond = _au0_ee ;
_au4_p -> _expr__O4.__C4_tp = _au0_ee -> _expr__O4.__C4_tp ;
_au0_ee = _au4_p ;
}
}
}
}

# 2184 ""
if (_au0_ccl -> _classdef_baselist && ((_au0_ccl -> _classdef_baselist -> _basecl_bclass != _au1_ocl )|| (_au0_ccl -> _classdef_baselist -> _node_base != 85 )))
# 2185 ""
{ 
# 2186 ""
Nptr = 0 ;
_clist_clear ( vcllist ) ;
vcllist = 0 ;
{ int _au2_x ;

# 2189 ""
_au2_x = is_unique_base ( _au0_ccl , _au1_ocl -> _classdef_string , (int )0 , (int )0 ) ;
switch (_au2_x ){ 
# 2191 ""
default : 
# 2192 ""
{ 
# 2235 ""
struct ea _au0__V75 ;

# 2235 ""
struct ea _au0__V76 ;

# 2235 ""
struct ea _au0__V77 ;

# 2192 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cast:%n* ->derived%t*;%n isB more than once", (struct ea *)( ( (((struct ea *)(& _au0__V75 ))-> _ea__O1.__C1_p = ((char *)_au1_on )), ((((struct ea *)(&
# 2192 ""
_au0__V75 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V76 ))-> _ea__O1.__C1_p = ((char *)_au0_ccl )), ((((struct ea *)(&
# 2192 ""
_au0__V76 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V77 ))-> _ea__O1.__C1_p = ((char *)_au1_on )), ((((struct ea *)(&
# 2192 ""
_au0__V77 ))))) ) , (struct ea *)ea0 ) ;
case 0 : 
# 2194 ""
break ;
case 1 : 
# 2196 ""
_au1_oo = (- Noffset );
if (Nptr )
# 2198 ""
{ 
# 2235 ""
struct ea _au0__V78 ;

# 2235 ""
struct ea _au0__V79 ;

# 2235 ""
struct ea _au0__V80 ;

# 2198 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cast:%n* ->derived%t*;%n is virtualB", (struct ea *)( ( (((struct ea *)(& _au0__V78 ))-> _ea__O1.__C1_p = ((char *)_au1_on )), ((((struct ea *)(&
# 2198 ""
_au0__V78 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V79 ))-> _ea__O1.__C1_p = ((char *)_au0_ccl )), ((((struct ea *)(&
# 2198 ""
_au0__V79 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V80 ))-> _ea__O1.__C1_p = ((char *)_au1_on )), ((((struct ea *)(&
# 2198 ""
_au0__V80 ))))) ) , (struct ea *)ea0 ) ;
} break ;
} }
Nvis = 0 ;
}
}

# 2203 ""
if (_au1_oo ){ 
# 2204 ""
if ((_au0_ee -> _node_base == 112 )|| (_au0_ee -> _node_base == 145 ))
# 2205 ""
_au0_ee = rptr ( _au0_ee -> _expr__O4.__C4_tp , _au0_ee , _au1_oo )
# 2205 ""
;
else { 
# 2207 ""
Pexpr _au3_p ;
extern int nin ;

# 2221 ""
Pexpr _au3_pp ;

# 2209 ""
nin = 1 ;
if (_expr_not_simple ( _au0_ee ) ){ 
# 2211 ""
Ptype _au4_t ;
Pname _au4_pp ;

# 2211 ""
_au4_t = _au0_ee -> _expr__O4.__C4_tp ;
_au4_pp = make_tmp ( 'M' , _au4_t , _au0_tbl ) ;
(((struct name *)_au4_pp ))-> _name_n_assigned_to = 1 ;
_au0_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au4_pp , _au0_ee ) ;
_au0_ee -> _expr__O4.__C4_tp = _au4_t ;
_au3_p = rptr ( _au4_t , (struct expr *)_au4_pp , _au1_oo ) ;
}
else 
# 2219 ""
_au3_p = rptr ( _au0_ee -> _expr__O4.__C4_tp , _au0_ee , _au1_oo ) ;
nin = 0 ;
_au3_pp = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )68 , _au3_p , zero ) ;
_au3_pp -> _expr__O4.__C4_tp = _au0_ee -> _expr__O4.__C4_tp ;
_au3_pp -> _expr__O7.__C7_cond = _au0_ee ;
_au0_ee = _au3_pp ;
}
}
if (_classdef_has_base ( _au1_ocl , _au0_ccl ) && Nvis ){ 
# 2228 ""
if (_au0_real_cast == 0 )
# 2229 ""
{ 
# 2235 ""
struct ea _au0__V81 ;

# 2235 ""
struct ea _au0__V82 ;

# 2229 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"cast:%n* ->B%t*; privateBC", (struct ea *)( ( (((struct ea *)(& _au0__V81 ))-> _ea__O1.__C1_p = ((char *)_au1_on )), ((((struct ea *)(&
# 2229 ""
_au0__V81 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V82 ))-> _ea__O1.__C1_p = ((char *)_au0_ccl )), ((((struct ea *)(&
# 2229 ""
_au0__V82 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} else if (warning_opt )
# 2231 ""
{ 
# 2235 ""
struct ea _au0__V83 ;

# 2235 ""
struct ea _au0__V84 ;

# 2231 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"cast:%n* ->B%t*; privateBC", (struct ea *)( ( (((struct ea *)(& _au0__V83 ))-> _ea__O1.__C1_p = ((char *)_au1_on )),
# 2231 ""
((((struct ea *)(& _au0__V83 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V84 ))-> _ea__O1.__C1_p = ((char *)_au0_ccl )),
# 2231 ""
((((struct ea *)(& _au0__V84 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} Nvis = 0 ;
}
return _au0_ee ;
}
;

# 2236 ""
Pexpr _expr_donew (_au0_this , _au0_tbl )
# 557 ""
struct expr *_au0_this ;

# 2236 ""
Ptable _au0_tbl ;
{ 
# 2238 ""
Ptype _au1_tt ;
Ptype _au1_tpx ;
bit _au1_v ;
bit _au1_old ;
int _au1_init ;

# 2243 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 2238 ""
_au1_tt = _au0_this -> _expr__O7.__C7_tp2 ;
_au1_tpx = _au1_tt ;
_au1_v = 0 ;
_au1_old = new_type ;
_au1_init = 0 ;
new_type = 1 ;
_type_dcl ( _au1_tt , _au0_tbl ) ;
new_type = _au1_old ;
if (_au0_this -> _expr__O5.__C5_e1 )_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
if (_au0_this -> _expr__O6.__C6_e2 )_au0_this -> _expr__O6.__C6_e2 = _expr_typ ( _au0_this -> _expr__O6.__C6_e2 , _au0_tbl ) ;
ll :
# 2249 ""
switch (_au1_tt -> _node_base ){ 
# 2250 ""
default : 
# 2251 ""
if (_au0_this -> _expr__O5.__C5_e1 ){ 
# 2252 ""
if (_au1_v ){ 
# 2253 ""
error ( (char *)"Ir for array created using \"new\"") ;
# 2253 ""

# 2254 ""
break ;
}
_au1_init = 1 ;
}
break ;
case 110 : 
# 2260 ""
if (_au1_v && (((struct vec *)_au1_tt ))-> _vec_dim )error ( (char *)"only 1st array dimension can be non-constant") ;
if (((((struct vec *)_au1_tt ))-> _vec_size == 0 )&& ((((struct vec *)_au1_tt ))-> _vec_dim == 0 ))error ( (char *)"array dimension missingin `new'") ;
_au1_v ++ ;
_au1_tt = (((struct vec *)_au1_tt ))-> _pvtyp_typ ;
goto ll ;
case 97 : 
# 2266 ""
_au1_tt = (((struct basetype *)_au1_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto ll ;
case 38 : 
# 2269 ""
error ( (char *)"badT for `new': void") ;
break ;
case 119 : 
# 2272 ""
{ Pname _au3_cn ;
Pclass _au3_cl ;
Pname _au3_icn ;
Pclass _au3_icl ;

# 2272 ""
_au3_cn = (((struct basetype *)_au1_tt ))-> _basetype_b_name ;
_au3_cl = (((struct classdef *)_au3_cn -> _expr__O4.__C4_tp ));
_au3_icn = ((_au0_this -> _expr__O5.__C5_e1 && (_au0_this -> _expr__O5.__C5_e1 -> _node_base != 140 ))? _type_is_cl_obj ( _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ) : (((struct name *)0 )));
# 2274 ""

# 2275 ""
_au3_icl = (_au3_icn ? (((struct classdef *)_au3_icn -> _expr__O4.__C4_tp )): (((struct classdef *)0 )));
if (_au3_cl -> _classdef_c_abstract ){ 
# 2277 ""
{ 
# 2336 ""
struct ea _au0__V85 ;

# 2277 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"`new' of abstractC%t", (struct ea *)( ( (((struct ea *)(& _au0__V85 ))-> _ea__O1.__C1_p = ((char *)_au3_cl )), ((((struct ea *)(&
# 2277 ""
_au0__V85 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
if (_au1_v && _au0_this -> _expr__O5.__C5_e1 ){ 
# 2281 ""
error ( (char *)"Ir for array ofCO created using \"new\"") ;
break ;
}
if ((_au3_cl -> _type_defined & 3)== 0 ){ 
# 2285 ""
{ 
# 2336 ""
struct ea _au0__V86 ;

# 2336 ""
struct ea _au0__V87 ;

# 2285 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"new%n;%n isU", (struct ea *)( ( (((struct ea *)(& _au0__V86 ))-> _ea__O1.__C1_p = ((char *)_au3_cn )), ((((struct ea *)(&
# 2285 ""
_au0__V86 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V87 ))-> _ea__O1.__C1_p = ((char *)_au3_cn )), ((((struct ea *)(&
# 2285 ""
_au0__V87 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
{ Pname _au3_ctor ;

# 2288 ""
_au3_ctor = ( _au3_cl -> _classdef_c_ctor ) ;
if (_au3_ctor ){ 
# 2290 ""
if (_au1_v ){ 
# 2291 ""
Pname _au5_ic ;
if ((_au5_ic = _classdef_has_ictor ( _au3_cl ) )== 0 ){ 
# 2293 ""
{ 
# 2336 ""
struct ea _au0__V88 ;

# 2293 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"array ofC%n that does not have aK taking noAs", (struct ea *)( ( (((struct ea *)(& _au0__V88 ))-> _ea__O1.__C1_p = ((char *)_au3_cn )), ((((struct ea *)(&
# 2293 ""
_au0__V88 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
if ((((struct fct *)_au5_ic -> _expr__O4.__C4_tp ))-> _fct_nargs ){ 
# 2297 ""
{ 
# 2336 ""
struct ea _au0__V89 ;

# 2297 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"defaultAs forK for array ofC%n", (struct ea *)( ( (((struct ea *)(& _au0__V89 ))-> _ea__O1.__C1_p = ((char *)_au3_cn )), ((((struct ea *)(&
# 2297 ""
_au0__V89 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
}
if ((_au3_icl && (( _au3_cl -> _classdef_c_itor ) == 0 ))&& ((_au3_icl == _au3_cl )|| _classdef_has_base ( _au3_icl , _au3_cl ) ))
# 2303 ""
{
# 2303 ""

# 2304 ""
_au1_init = 1 ;
break ;
}
_au0_this -> _expr__O5.__C5_e1 = call_ctor ( _au0_tbl , (struct expr *)0 , (struct expr *)_au3_ctor , _au0_this -> _expr__O5.__C5_e1 , 44 , (struct expr *)0 ) ;
# 2307 ""
}
else 
# 2309 ""
if (_au0_this -> _expr__O5.__C5_e1 ){ 
# 2310 ""
if ((_au3_icl == _au3_cl )|| _classdef_has_base ( _au3_icl , _au3_cl ) )
# 2311 ""
_au1_init = 1 ;
else 
# 2313 ""
{ 
# 2336 ""
struct ea _au0__V90 ;

# 2336 ""
struct ea _au0__V91 ;

# 2313 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"new%n(As ); %n does not have aK", (struct ea *)( ( (((struct ea *)(& _au0__V90 ))-> _ea__O1.__C1_p = ((char *)_au3_cn )), ((((struct ea *)(&
# 2313 ""
_au0__V90 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V91 ))-> _ea__O1.__C1_p = ((char *)_au3_cn )), ((((struct ea *)(&
# 2313 ""
_au0__V91 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}
}

# 2317 ""
if (_au1_init ){ 
# 2318 ""
Pname _au2_tmp ;

# 2319 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 2318 ""
_au2_tmp = make_tmp ( 'N' , (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long
# 2318 ""
)(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au1_tt ), ((_au0__Xthis__ctor_ptr )))
# 2318 ""
) ) ) ))) , _au0_tbl ) ;
_au0_this -> _expr__O5.__C5_e1 = _expr_typ ( _au0_this -> _expr__O5.__C5_e1 , _au0_tbl ) ;
if (_type_check ( _au1_tt , _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp , (unsigned char )70 ) )
# 2321 ""
{ 
# 2336 ""
struct ea _au0__V92 ;

# 2336 ""
struct ea _au0__V93 ;

# 2321 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"badIrT %t for new operator (%t X)", (struct ea *)( ( (((struct ea *)(& _au0__V92 ))-> _ea__O1.__C1_p = ((char *)_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp )),
# 2321 ""
((((struct ea *)(& _au0__V92 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V93 ))-> _ea__O1.__C1_p = ((char *)_au1_tt )),
# 2321 ""
((((struct ea *)(& _au0__V93 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )0 , (struct expr *)_au2_tmp , _au0_this -> _expr__O5.__C5_e1 )
# 2322 ""
;
_name_assign ( _au2_tmp ) ;
}
switch (_au1_v ){ 
# 2326 ""
case 0 : 
# 2327 ""
_au0_this -> _expr__O4.__C4_tp = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr =
# 2327 ""
(struct ptr *)_new ( (long )(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr ->
# 2327 ""
_pvtyp_typ = _au1_tpx ), ((_au0__Xthis__ctor_ptr ))) ) ) ) ))) ;
break ;
case 1 : 
# 2330 ""
_au0_this -> _expr__O4.__C4_tp = _au1_tpx ;
break ;
default : 
# 2333 ""
_au0_this -> _expr__O4.__C4_tp = _au1_tpx ;
}
return _au0_this ;
}
;

# 2337 ""
static int is_dataMemPtr (_au0_ee )Pexpr _au0_ee ;
{ 
# 2339 ""
Pexpr _au1_te ;

# 2339 ""
_au1_te = _au0_ee -> _expr__O5.__C5_e1 ;
if (_au1_te == 0 )return (int )0 ;
if (_au1_te -> _node_base != 54 )return (int )0 ;
if ((_au1_te = _au1_te -> _expr__O6.__C6_e2 )== 0 )return (int )0 ;
if (_au1_te -> _node_base != 55 )return (int )0 ;
if ((_au1_te = _au1_te -> _expr__O5.__C5_e1 )== 0 )return (int )0 ;
if (_au1_te -> _node_base != 113 )return (int )0 ;
if ((_au1_te = _au1_te -> _expr__O5.__C5_e1 )== 0 )return (int )0 ;
if (_au1_te -> _expr__O4.__C4_tp -> _node_base != 125 )return (int )0 ;
if ((((struct ptr *)_au1_te ))-> _ptr_memof == 0 )return (int )0 ;
return 1 ;
}
;

/* the end */
