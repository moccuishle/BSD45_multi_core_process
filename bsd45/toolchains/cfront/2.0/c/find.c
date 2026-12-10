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
Pname undef (_au0_n , _au0_tbl , _au0_f )Pname _au0_n ;

# 803 ""
Ptable _au0_tbl ;

# 803 ""
TOK _au0_f ;
{ 
# 805 ""
switch (_au0_f ){ 
# 806 ""
case 0 : { 
# 825 ""
struct ea _au0__V12 ;

# 806 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%nU", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 806 ""
_au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 806 ""
break ;
case 109 : { 
# 825 ""
struct ea _au0__V13 ;

# 807 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"UF%n called", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 807 ""
_au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 807 ""
break ;
case 44 : 
# 809 ""
case 45 : { 
# 825 ""
struct ea _au0__V14 ;

# 809 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"M%nU", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 809 ""
_au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 809 ""
break ;
case 112 : { 
# 825 ""
struct ea _au0__V15 ;

# 810 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"address ofU%n", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 810 ""
_au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;

# 810 ""
break ;
} } } } }
if (_au0_tbl == gtbl ){ 
# 813 ""
Pname _au2_nn ;

# 813 ""
_au2_nn = _table_insert ( _au0_tbl , _au0_n , (unsigned char )0 ) ;
if (_au0_f == 109 ){ 
# 815 ""
_au2_nn -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , (struct type *)defa_type , (struct name *)0 , (unsigned
# 815 ""
char )0 ) ;
_au2_nn -> _name_n_sto = (_au2_nn -> _name_n_scope = 14 );
}
else 
# 819 ""
_au2_nn -> _expr__O4.__C4_tp = (struct type *)any_type ;
_name__dtor ( _au0_n , 1) ;
return _au2_nn ;
}
_au0_n -> _expr__O4.__C4_tp = (struct type *)any_type ;
return _au0_n ;
}
;

# 826 ""
static int mptr ;
Pname me ;
Pfct mef ;
Pclass tcl ;
int mex = 0 ;
Pclass mec ;
Ptable lcl_tbl = 0 ;
extern Pexpr find_name (_au0_n , _au0_cl , _au0_tbl , _au0_f , _au0_m )Pname _au0_n ;

# 833 ""
Pclass _au0_cl ;

# 833 ""
Ptable _au0_tbl ;

# 833 ""
int _au0_f ;

# 833 ""
Pname _au0_m ;
{ 
# 835 ""
Pname _au1_q ;
char *_au1_s ;
Pexpr _au1_ee ;

# 835 ""
_au1_q = _au0_n -> _name__O8.__C8_n_qualifier ;
_au1_s = _au0_n -> _expr__O5.__C5_string ;

# 838 ""
tcl = _au0_cl ;
if (_au0_n ){ 
# 840 ""
mex = 1 ;
if (me = _au0_m ){ 
# 842 ""
mef = (((struct fct *)me -> _expr__O4.__C4_tp ));
if (mef -> _node_base != 108 )
# 844 ""
{ 
# 1000 ""
struct ea _au0__V16 ;

# 1000 ""
struct ea _au0__V17 ;

# 844 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"mef %d %k", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char *)mef )),
# 844 ""
((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_i = ((long )mef ->
# 844 ""
_node_base )), ((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} mec = mef -> _fct_memof ;
}
else { 
# 848 ""
mef = 0 ;
mec = _au0_cl ;
}
}
else 
# 853 ""
mex = 0 ;
if (_au0_n -> _node_base == 177 ){ 
# 1000 ""
struct ea _au0__V18 ;

# 854 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"find (mdot %n)", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_p = ((char *)_au0_n )),
# 854 ""
((((struct ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} if (_au0_n -> _expr__O7.__C7_n_table )return (struct expr *)_au0_n ;
if (_au1_q ){ 
# 857 ""
if (_au1_q == sta_name ){ 
# 858 ""
Pname _au3_nn ;

# 858 ""
_au3_nn = _table_look ( gtbl , _au1_s , (unsigned char )0 ) ;
if (_au3_nn == 0 )return (struct expr *)undef ( _au0_n , gtbl , (unsigned char )_au0_f ) ;
( (_au3_nn -> _name_n_used ++ )) ;
_name__dtor ( _au0_n , 1) ;
return (struct expr *)_au3_nn ;
}
if (_au1_q -> _expr__O4.__C4_tp -> _node_base != 119 ){ 
# 865 ""
return (struct expr *)undef ( _au0_n , gtbl , (unsigned char )_au0_f ) ;
# 865 ""
}

# 867 ""
{ Pclass _au2_qcl ;
Pclass _au2_bcl ;

# 867 ""
_au2_qcl = (((struct classdef *)(((struct basetype *)_au1_q -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
_au2_bcl = _au0_cl ;
if ((_au0_cl == 0 )|| (_au0_f == 112 ))
# 870 ""
_au2_bcl = (_au0_cl = _au2_qcl );
else { 
# 872 ""
if (strcmp ( (char *)_au2_qcl -> _classdef_string , (char *)_au0_cl -> _classdef_string ) ){ 
# 873 ""
_au2_bcl = _classdef_is_base ( _au0_cl ,
# 873 ""
_au2_qcl -> _classdef_string ) ;
if (_au2_bcl == 0 ){ 
# 875 ""
if ((_au0_f == 44 )|| (_au0_f == 45 )){ 
# 876 ""
{ 
# 1000 ""
struct ea _au0__V19 ;

# 1000 ""
struct ea _au0__V20 ;

# 876 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%s is not aBC of %t", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)_au1_q -> _expr__O5.__C5_string )), ((((struct
# 876 ""
ea *)(& _au0__V19 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)_au0_cl )), ((((struct
# 876 ""
ea *)(& _au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
return (struct expr *)undef ( _au0_n , _au0_cl -> _classdef_memtbl , (unsigned char )7 ) ;
} }
goto sss ;
}
}
}
if (_au0_f == 112 )mptr = 1 ;
_au1_ee = _classdef_find_name ( _au0_cl , _au1_s , (_au2_bcl == _au0_cl )? (((struct classdef *)0 )): _au2_bcl ) ;
mptr = 0 ;
if (_au1_ee == 0 ){ 
# 887 ""
sss :
# 888 ""
if ((_au0_f != 44 )&& (_au0_f != 45 )){ 
# 889 ""
Pclass _au4_qcl ;

# 889 ""
_au4_qcl = (((struct classdef *)(((struct basetype *)_au1_q -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
mptr = 1 ;
_au1_ee = _classdef_find_name ( _au4_qcl , _au1_s , _au4_qcl ) ;
mptr = 0 ;
if (_au1_ee && (_au1_ee -> _node_base == 85 )){ 
# 894 ""
_name__dtor ( _au0_n , 1) ;
return _au1_ee ;
}
}
{ 
# 1000 ""
struct ea _au0__V21 ;

# 1000 ""
struct ea _au0__V22 ;

# 1000 ""
struct ea _au0__V23 ;

# 898 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"QdN%n::%n not found in %t", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char *)_au1_q )), ((((struct ea *)(&
# 898 ""
_au0__V21 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 898 ""
_au0__V22 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V23 ))-> _ea__O1.__C1_p = ((char *)_au0_cl )), ((((struct ea *)(&
# 898 ""
_au0__V23 ))))) ) , (struct ea *)ea0 ) ;
return (struct expr *)undef ( _au0_n , _au2_bcl ? _au2_bcl -> _classdef_memtbl : _au0_cl -> _classdef_memtbl , (unsigned char )7 ) ;
} }
if ((_au1_ee -> _node_base == 44 )&& (_au1_ee -> _expr__O5.__C5_e1 == 0 )){ 
# 902 ""
switch (_au0_f ){ 
# 903 ""
case 0 : 
# 904 ""
case 109 :
# 904 ""

# 905 ""
{ Pexpr _au5_mm ;

# 905 ""
_au5_mm = _au1_ee -> _expr__O7.__C7_mem ;
while ((_au5_mm -> _node_base == 44 )|| (_au5_mm -> _node_base == 177 ))_au5_mm = _au5_mm -> _expr__O7.__C7_mem ;
if (_au5_mm -> _node_base == 85 )
# 908 ""
switch (_au5_mm -> _expr__O4.__C4_tp -> _node_base ){ 
# 909 ""
case 108 : 
# 910 ""
case 76 : 
# 911 ""
goto addrof ;
default : 
# 913 ""
if ((((struct name *)_au5_mm ))-> _name_n_stclass == 31 )goto addrof ;
}
}
{ 
# 1000 ""
struct ea _au0__V24 ;

# 916 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"O orOP missing forM%n", (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 916 ""
_au0__V24 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 112 : 
# 918 ""
addrof :
# 919 ""
{ Pexpr _au4_x ;

# 919 ""
_au4_x = _au1_ee ;
_au1_ee = _au1_ee -> _expr__O7.__C7_mem ;
_expr__dtor ( _au4_x , 1) ;
case 44 : 
# 923 ""
case 45 : 
# 924 ""
break ;
default : 
# 926 ""
{ 
# 1000 ""
struct ea _au0__V25 ;

# 1000 ""
struct ea _au0__V26 ;

# 926 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"QdN%n::%n used in nonC context", (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char *)_au1_q )), ((((struct ea *)(&
# 926 ""
_au0__V25 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p = ((char *)_au0_n )), ((((struct ea *)(&
# 926 ""
_au0__V26 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
} }
}

# 929 ""
_name__dtor ( _au0_n , 1) ;
return _au1_ee ;
}
}

# 932 ""
if ((_au0_f != 45 )&& (_au0_f != 44 )){ 
# 933 ""
Pname _au2_nn ;

# 933 ""
_au2_nn = _table_look ( _au0_tbl , _au1_s , (unsigned char )0 ) ;
if (_au2_nn ){ 
# 935 ""
if (_au2_nn -> _expr__O7.__C7_n_table -> _table_t_name ){ 
# 936 ""
if (_au0_cl ){ 
# 937 ""
if (_au1_ee = _classdef_find_name ( _au0_cl , _au1_s , (struct
# 937 ""
classdef *)0 ) ){ 
# 938 ""
if ((_au1_ee -> _node_base == 44 )&& (_au1_ee -> _expr__O5.__C5_e1 == 0 )){ 
# 939 ""
Pexpr _au7_mm ;

# 939 ""
_au7_mm = _au1_ee -> _expr__O7.__C7_mem ;
while ((_au7_mm -> _node_base == 44 )|| (_au7_mm -> _node_base == 177 ))_au7_mm = _au7_mm -> _expr__O7.__C7_mem ;
if (_au7_mm -> _node_base == 85 )
# 942 ""
switch (_au7_mm -> _expr__O4.__C4_tp -> _node_base ){ 
# 943 ""
default : 
# 944 ""
if ((((struct name *)_au7_mm ))-> _name_n_stclass != 31 )
# 945 ""
break
# 945 ""
;
case 108 : 
# 947 ""
case 76 : 
# 948 ""
_name__dtor ( _au0_n , 1) ;
return _au7_mm ;
}
{ 
# 1000 ""
struct ea _au0__V27 ;

# 951 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"O orOP missing for%n", (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char *)(((struct ref *)_au1_ee ))-> _expr__O7.__C7_mem )),
# 951 ""
((((struct ea *)(& _au0__V27 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_name__dtor ( _au0_n , 1) ;
return _au1_ee ;
}
}
}
( (_au2_nn -> _name_n_used ++ )) ;
_name__dtor ( _au0_n , 1) ;
return (struct expr *)_au2_nn ;
}
if (_au0_cl ){ 
# 963 ""
if (_au1_ee = _classdef_find_name ( _au0_cl , _au1_s , (struct classdef *)0 ) ){ 
# 964 ""
if ((_au1_ee -> _node_base == 44 )&&
# 964 ""
(_au1_ee -> _expr__O5.__C5_e1 == 0 )){ 
# 965 ""
Pexpr _au5_mm ;

# 965 ""
_au5_mm = _au1_ee -> _expr__O7.__C7_mem ;
while ((_au5_mm -> _node_base == 44 )|| (_au5_mm -> _node_base == 177 ))_au5_mm = _au5_mm -> _expr__O7.__C7_mem ;
if (_au5_mm -> _node_base == 85 )
# 968 ""
switch (_au5_mm -> _expr__O4.__C4_tp -> _node_base ){ 
# 969 ""
default : 
# 970 ""
if ((((struct name *)_au5_mm ))-> _name_n_stclass != 31 )
# 971 ""
break
# 971 ""
;
case 108 : 
# 973 ""
case 76 : 
# 974 ""
_name__dtor ( _au0_n , 1) ;
return _au5_mm ;
}
{ 
# 1000 ""
struct ea _au0__V28 ;

# 977 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"O orOP missing for%n", (struct ea *)( ( (((struct ea *)(& _au0__V28 ))-> _ea__O1.__C1_p = ((char *)(((struct ref *)_au1_ee ))-> _expr__O7.__C7_mem )),
# 977 ""
((((struct ea *)(& _au0__V28 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
_name__dtor ( _au0_n , 1) ;
return _au1_ee ;
}
}
if (lcl_tbl && (_au2_nn = _table_look ( lcl_tbl , _au1_s , (unsigned char )0 ) )){ 
# 984 ""
( (_au2_nn -> _name_n_used ++ ))
# 984 ""
;
_name__dtor ( _au0_n , 1) ;
return (struct expr *)_au2_nn ;
}
if (_au2_nn = _table_look ( gtbl , _au1_s , (unsigned char )0 ) ){ 
# 989 ""
( (_au2_nn -> _name_n_used ++ )) ;
# 989 ""

# 990 ""
_name__dtor ( _au0_n , 1) ;
return (struct expr *)_au2_nn ;
}
return (struct expr *)undef ( _au0_n , gtbl , (unsigned char )_au0_f ) ;
}
if (_au1_ee = _classdef_find_name ( _au0_cl , _au1_s , _au0_cl ) ){ 
# 996 ""
_name__dtor ( _au0_n , 1) ;
return _au1_ee ;
}
return (struct expr *)undef ( _au0_n , gtbl , (unsigned char )_au0_f ) ;
}
;

# 1001 ""
int _classdef_check_dup (_au0_this , _au0_cl , _au0_bb )
# 378 ""
struct classdef *_au0_this ;

# 1001 ""
Pclass _au0_cl ;

# 1001 ""
TOK _au0_bb ;
{ 
# 1003 ""
Pbcl _au1_b ;

# 1003 ""
for(_au1_b = _au0_this -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1004 ""
if (_au0_cl == _au1_b -> _basecl_bclass ){ 
# 1005 ""
if (_au0_bb != 77 ){ 
# 1006 ""
if
# 1006 ""
(_au1_b -> _node_base == 77 )
# 1007 ""
{ 
# 1020 ""
struct ea _au0__V29 ;

# 1020 ""
struct ea _au0__V30 ;

# 1020 ""
struct ea _au0__V31 ;

# 1007 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%t inaccessible because of virtual %t in %t", (struct ea *)( ( (((struct ea *)(& _au0__V29 ))-> _ea__O1.__C1_p = ((char *)_au0_cl )), ((((struct ea *)(&
# 1007 ""
_au0__V29 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_p = ((char *)_au0_cl )), ((((struct ea *)(&
# 1007 ""
_au0__V30 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1007 ""
_au0__V31 ))))) ) , (struct ea *)ea0 ) ;
} else 
# 1009 ""
{ 
# 1020 ""
struct ea _au0__V32 ;

# 1020 ""
struct ea _au0__V33 ;

# 1020 ""
struct ea _au0__V34 ;

# 1009 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%t inaccessible because of %t in %t", (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)_au0_cl )), ((((struct ea *)(&
# 1009 ""
_au0__V32 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V33 ))-> _ea__O1.__C1_p = ((char *)_au0_cl )), ((((struct ea *)(&
# 1009 ""
_au0__V33 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V34 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1009 ""
_au0__V34 ))))) ) , (struct ea *)ea0 ) ;
} return 1 ;
}
else if (_au1_b -> _node_base != 77 ){ 
# 1013 ""
{ 
# 1020 ""
struct ea _au0__V35 ;

# 1020 ""
struct ea _au0__V36 ;

# 1020 ""
struct ea _au0__V37 ;

# 1013 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"virtual %t inaccessible because of %t in %t", (struct ea *)( ( (((struct ea *)(& _au0__V35 ))-> _ea__O1.__C1_p = ((char *)_au0_cl )), ((((struct ea *)(&
# 1013 ""
_au0__V35 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V36 ))-> _ea__O1.__C1_p = ((char *)_au0_cl )), ((((struct ea *)(&
# 1013 ""
_au0__V36 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V37 ))-> _ea__O1.__C1_p = ((char *)_au0_this )), ((((struct ea *)(&
# 1013 ""
_au0__V37 ))))) ) , (struct ea *)ea0 ) ;
return 1 ;
} }
}
if (_classdef_check_dup ( _au1_b -> _basecl_bclass , _au0_cl , _au0_bb ) )return 1 ;
}
return (int )0 ;
}
;

# 1021 ""
int Nvis = 0 ;
TOK Nvirt ;
TOK ppbase ;
Pclass _classdef_is_base (_au0_this , _au0_s )
# 378 ""
struct classdef *_au0_this ;

# 1024 ""
char *_au0_s ;
{ 
# 1026 ""
TOK _au1_pp ;
Pbcl _au1_b ;

# 1026 ""
_au1_pp = ppbase ;
for(_au1_b = _au0_this -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1028 ""
if (strcmp ( (char *)_au0_s , (char *)_au1_b -> _basecl_bclass -> _classdef_string )
# 1028 ""
== 0 ){ 
# 1029 ""
if (((_au1_b -> _basecl_ppp != 25 )&& (cc -> _dcl_context_cot != _au0_this ))&& ((cc -> _dcl_context_nof == 0 )|| (_classdef_has_friendFPCfct___ ( _au0_this ,
# 1029 ""
((struct fct *)cc -> _dcl_context_nof -> _expr__O4.__C4_tp )) == 0 )))
# 1032 ""
ppbase = ((_au1_b -> _basecl_ppp < _au1_pp )? _au1_pp : _au1_b -> _basecl_ppp );
Nvirt = _au1_b -> _node_base ;
return _au1_b -> _basecl_bclass ;
}
else { 
# 1037 ""
Pclass _au3_bc ;

# 1037 ""
_au3_bc = _classdef_is_base ( _au1_b -> _basecl_bclass , _au0_s ) ;
if (_au3_bc ){ 
# 1039 ""
if (((_au1_b -> _basecl_ppp != 25 )&& (cc -> _dcl_context_cot != _au0_this ))&& ((cc -> _dcl_context_nof == 0 )|| (_classdef_has_friendFPCfct___ ( _au0_this ,
# 1039 ""
((struct fct *)cc -> _dcl_context_nof -> _expr__O4.__C4_tp )) == 0 )))
# 1042 ""
ppbase = ((_au1_b -> _basecl_ppp < _au1_pp )? _au1_pp : _au1_b -> _basecl_ppp );
return _au3_bc ;
}
}
}
ppbase = _au1_pp ;
return (struct classdef *)0 ;
}
;

# 1050 ""
bit _classdef_has_base (_au0_this , _au0_cl )
# 378 ""
struct classdef *_au0_this ;

# 1050 ""
Pclass _au0_cl ;
{ 
# 1053 ""
Pbcl _au1_b ;

# 1052 ""
if (_au0_this == 0 )return (unsigned char )0 ;
for(_au1_b = _au0_this -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1054 ""
if (_au1_b -> _basecl_bclass == _au0_cl ){ 
# 1055 ""
if (((_au1_b -> _basecl_ppp != 25 )&&
# 1055 ""
(cc -> _dcl_context_cot != _au0_this ))&& ((cc -> _dcl_context_nof == 0 )|| (_classdef_has_friendFPCfct___ ( _au0_this , ((struct fct *)cc -> _dcl_context_nof -> _expr__O4.__C4_tp )) == 0 )))
# 1058 ""
Nvis =
# 1058 ""
1 ;
Nvirt = _au1_b -> _node_base ;
return (unsigned char )1 ;
}
if (_classdef_has_base ( _au1_b -> _basecl_bclass , _au0_cl ) )return (unsigned char )1 ;
}
return (unsigned char )0 ;
}
;

# 1066 ""
int Noffset = 0 ;
Pexpr Nptr ;
struct clist *vcllist = 0 ;
int _clist_onlist (_au0_this , _au0_c )
# 386 ""
struct clist *_au0_this ;

# 1069 ""
Pclass _au0_c ;
{ 
# 1071 ""
struct clist *_au1_p ;

# 1071 ""
for(_au1_p = _au0_this ;_au1_p ;_au1_p = _au1_p -> _clist_next ) 
# 1072 ""
if (_au1_p -> _clist_cl == _au0_c )return 1 ;
return (int )0 ;
}
;

# 1075 ""
char _clist_clear (_au0_this )
# 386 ""
struct clist *_au0_this ;

# 1076 ""
{ 
# 1078 ""
struct clist *_au1_p ;

# 1077 ""
if (_au0_this == 0 )return ;
_au1_p = _au0_this -> _clist_next ;
while (_au1_p ){ 
# 1080 ""
struct clist *_au2_q ;

# 1080 ""
_au2_q = _au1_p -> _clist_next ;
_delete ( (char *)_au1_p ) ;
_au1_p = _au2_q ;
}

# 1083 ""
;
_delete ( (char *)_au0_this ) ;
}
;

# 1086 ""
extern int is_unique_base (_au0_cl , _au0_s , _au0_offset , _au0_in_base )Pclass _au0_cl ;

# 1086 ""
char *_au0_s ;

# 1086 ""
int _au0_offset ;

# 1086 ""
int _au0_in_base ;
{ 
# 1088 ""
int _au1_i ;
Pbcl _au1_b ;

# 1088 ""
_au1_i = 0 ;
for(_au1_b = _au0_cl -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1090 ""
int _au2_no ;

# 1091 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1091 ""
struct clist *_au0__Xthis__ctor_clist ;

# 1090 ""
_au2_no = 0 ;
if (_au1_b -> _node_base != 77 )
# 1092 ""
_au2_no = (_au0_offset + _au1_b -> _basecl_obj_offset );
else if (_au0_in_base )
# 1094 ""
continue ;
if (strcmp ( (char *)_au0_s , (char *)_au1_b -> _basecl_bclass -> _classdef_string ) == 0 ){ 
# 1096 ""
Noffset = _au2_no ;
_au1_i ++ ;
if (((_au1_b -> _basecl_ppp != 25 )&& (cc -> _dcl_context_cot != _au0_cl ))&& ((cc -> _dcl_context_nof == 0 )|| (_classdef_has_friendFPCfct___ ( _au0_cl , ((struct fct *)cc ->
# 1098 ""
_dcl_context_nof -> _expr__O4.__C4_tp )) == 0 )))
# 1101 ""
Nvis = 1 ;
if (_au1_b -> _node_base == 77 )
# 1103 ""
Nptr = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct
# 1103 ""
mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot ->
# 1103 ""
_expr__O6.__C6_string2 = _au0_s ), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = ((struct expr *)0 )), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
}
else { 
# 1106 ""
if (_au1_b -> _node_base == 77 ){ 
# 1107 ""
if (_clist_onlist ( vcllist , _au1_b -> _basecl_bclass ) )continue ;
vcllist = (struct clist *)( (_au0__Xthis__ctor_clist = 0 ), ( (_au0__Xthis__ctor_clist = (struct clist *)_new ( (long )(sizeof (struct clist))) ), (
# 1108 ""
(_au0__Xthis__ctor_clist -> _clist_cl = _au1_b -> _basecl_bclass ), ( (_au0__Xthis__ctor_clist -> _clist_next = vcllist ), ((_au0__Xthis__ctor_clist ))) ) ) ) ;
}
{ int _au3_ii ;

# 1111 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1110 ""
_au3_ii = is_unique_base ( _au1_b -> _basecl_bclass , _au0_s , _au2_no , 1 ) ;
_au1_i += _au3_ii ;
if ((_au3_ii == 1 )&& (_au1_b -> _node_base == 77 ))
# 1113 ""
Nptr = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ),
# 1113 ""
(_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) ,
# 1113 ""
( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = _au1_b -> _basecl_bclass -> _classdef_string ), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = ((struct expr *)0 )), ((_au0__Xthis__ctor_mdot ))) ) )
# 1113 ""
) ;
}
}
}

# 1116 ""
return _au1_i ;
}
;

# 1118 ""
int _classdef_has_allocated_base (_au0_this , _au0_bcl )
# 378 ""
struct classdef *_au0_this ;

# 1118 ""
Pclass _au0_bcl ;
{ 
# 1120 ""
Pbcl _au1_l ;

# 1120 ""
for(_au1_l = _au0_this -> _classdef_baselist ;_au1_l ;_au1_l = _au1_l -> _basecl_next ) { 
# 1121 ""
if (((_au1_l -> _node_base == 77 )&& (_au1_l -> _basecl_bclass == _au0_bcl ))&& _au1_l ->
# 1121 ""
_basecl_obj_offset )
# 1124 ""
return _au1_l -> _basecl_obj_offset ;
if ((_au1_l -> _node_base == 77 )|| (_au1_l != _au0_this -> _classdef_baselist )){ 
# 1126 ""
int _au3_i ;

# 1126 ""
_au3_i = _classdef_has_allocated_base ( _au1_l -> _basecl_bclass , _au0_bcl ) ;
if (_au3_i )return (_au1_l -> _basecl_obj_offset + _au3_i );
}
}
return (int )0 ;
}
;

# 1132 ""
Pname vfct (_au0_cl , _au0_s )Pclass _au0_cl ;

# 1132 ""
char *_au0_s ;
{ 
# 1134 ""
Pname _au1_n ;

# 1136 ""
Pbcl _au1_b ;

# 1134 ""
_au1_n = _table_look ( _au0_cl -> _classdef_memtbl , _au0_s , (unsigned char )0 ) ;
if (_au1_n )return _au1_n ;
for(_au1_b = _au0_cl -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1137 ""
Pname _au2_nn ;

# 1137 ""
_au2_nn = vfct ( _au1_b -> _basecl_bclass , _au0_s ) ;
if (_au2_nn ){ 
# 1139 ""
if (_au1_n && (_au1_n != _au2_nn )){ 
# 1140 ""
Pclass _au4_ncl ;
Pclass _au4_nncl ;

# 1140 ""
_au4_ncl = (((struct classdef *)_au1_n -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ));
_au4_nncl = (((struct classdef *)_au2_nn -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ));
if (_classdef_is_base ( _au4_nncl , _au4_ncl -> _classdef_string ) )
# 1143 ""
_au1_n = _au2_nn ;
}
else 
# 1146 ""
_au1_n = _au2_nn ;
}
}
return _au1_n ;
}
;

# 1151 ""
extern Pexpr rptr (_au0_t , _au0_p , _au0_offset )Ptype _au0_t ;

# 1151 ""
Pexpr _au0_p ;

# 1151 ""
int _au0_offset ;
{ 
# 1153 ""
Pexpr _au1_pp ;

# 1154 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1153 ""
_au1_pp = _au0_p ;
if (_au0_offset ){ 
# 1155 ""
Pexpr _au2_i ;

# 1156 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1156 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1155 ""
_au2_i = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ),
# 1155 ""
(unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long )_au0_offset )),
# 1155 ""
((_au0__Xthis__ctor_ival ))) ) ) ;
_au1_pp = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 1156 ""
(unsigned char )113 , _au1_pp , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = Pchar_type )),
# 1156 ""
((_au0__Xthis__ctor_cast ))) ) ) ;
_au1_pp = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )54 , _au1_pp , _au2_i ) ;
}
_au1_pp = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 1159 ""
(unsigned char )113 , _au1_pp , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au0_t )),
# 1159 ""
((_au0__Xthis__ctor_cast ))) ) ) ;
return _au1_pp ;
}
;

# 1162 ""
int friend_check (_au0_start , _au0_stop , _au0_f )Pclass _au0_start ;

# 1162 ""
Pclass _au0_stop ;

# 1162 ""
Pfct _au0_f ;
{ 
# 1166 ""
Pbcl _au1_b ;

# 1164 ""
if (_classdef_has_friendFPCfct___ ( _au0_start , _au0_f ) )return 1 ;
if (_au0_stop == _au0_start )return (int )0 ;
for(_au1_b = _au0_start -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1167 ""
if (_classdef_has_friendFPCfct___ ( _au1_b -> _basecl_bclass , _au0_f ) )return 1 ;
if (friend_check ( _au1_b -> _basecl_bclass , _au0_stop , _au0_f ) )return 1 ;
}
return (int )0 ;
}
;

# 1172 ""
bit _classdef_has_friendFPCfct___ (_au0_this , _au0_f )
# 378 ""
struct classdef *_au0_this ;

# 1172 ""
Pfct _au0_f ;
{ 
# 1174 ""
Plist _au1_l ;

# 1174 ""
for(_au1_l = _au0_this -> _classdef_friend_list ;_au1_l ;_au1_l = _au1_l -> _name_list_l ) { 
# 1175 ""
Pname _au2_fr ;
Ptype _au2_frt ;

# 1175 ""
_au2_fr = _au1_l -> _name_list_f ;
_au2_frt = _au2_fr -> _expr__O4.__C4_tp ;
switch (_au2_frt -> _node_base ){ 
# 1178 ""
case 108 : 
# 1179 ""
if (_au0_f == (struct fct *)_au2_frt )return (unsigned char )1 ;
break ;
case 76 : 
# 1182 ""
_au1_l -> _name_list_f = (_au2_fr = (((struct gen *)_au2_frt ))-> _gen_fct_list -> _name_list_f );
if (_au2_fr -> _expr__O4.__C4_tp == (struct type *)_au0_f )return (unsigned char )1 ;
case 6 : 
# 1185 ""
break ;
default : 
# 1187 ""
{ 
# 1191 ""
struct ea _au0__V38 ;

# 1187 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"bad friend %k", (struct ea *)( ( (((struct ea *)(& _au0__V38 ))-> _ea__O1.__C1_i = ((long )_au2_fr ->
# 1187 ""
_expr__O4.__C4_tp -> _node_base )), ((((struct ea *)(& _au0__V38 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
# 1187 ""
} }
}

# 1190 ""
return (unsigned char )0 ;
}
;

# 1192 ""
bit _classdef_has_friendFPCclassdef___ (_au0_this , _au0_cl )
# 378 ""
struct classdef *_au0_this ;

# 1192 ""
Pclass _au0_cl ;
{ 
# 1194 ""
Plist _au1_l ;

# 1194 ""
for(_au1_l = _au0_this -> _classdef_friend_list ;_au1_l ;_au1_l = _au1_l -> _name_list_l ) { 
# 1195 ""
Pname _au2_fr ;
Ptype _au2_frt ;

# 1195 ""
_au2_fr = _au1_l -> _name_list_f ;
_au2_frt = _au2_fr -> _expr__O4.__C4_tp ;
switch (_au2_frt -> _node_base ){ 
# 1198 ""
case 6 : 
# 1199 ""
if (_au2_frt == (struct type *)_au0_cl )return (unsigned char )1 ;
case 108 : 
# 1201 ""
case 76 : 
# 1202 ""
break ;
default : 
# 1204 ""
{ { 
# 1208 ""
struct ea _au0__V39 ;

# 1204 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"bad friend %k", (struct ea *)( ( (((struct ea *)(& _au0__V39 ))-> _ea__O1.__C1_i = ((long )_au2_frt ->
# 1204 ""
_node_base )), ((((struct ea *)(& _au0__V39 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
}

# 1207 ""
return (unsigned char )0 ;
}
;

# 1209 ""
Pname find_virtual (_au0_cl , _au0_s )Pclass _au0_cl ;

# 1209 ""
Pname _au0_s ;
{ 
# 1211 ""
Pbcl _au1_b ;

# 1211 ""
for(_au1_b = _au0_cl -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1212 ""
Pclass _au2_bcl ;
Pname _au2_n ;

# 1212 ""
_au2_bcl = _au1_b -> _basecl_bclass ;

# 1214 ""
if (_au2_n = _table_look ( _au2_bcl -> _classdef_memtbl , _au0_s -> _expr__O5.__C5_string , (unsigned char )0 ) ){ 
# 1215 ""
Pfct _au3_f ;

# 1215 ""
_au3_f = (((struct fct *)_au2_n -> _expr__O4.__C4_tp ));
if (_au3_f -> _node_base == 76 ){ 
# 1217 ""
{ Plist _au4_gl ;

# 1217 ""
_au4_gl = (((struct gen *)_au3_f ))-> _gen_fct_list ;

# 1217 ""
for(;_au4_gl ;_au4_gl = _au4_gl -> _name_list_l ) { 
# 1218 ""
_au2_n = _au4_gl -> _name_list_f ;
if (_type_check ( _au2_n -> _expr__O4.__C4_tp , _au0_s -> _expr__O4.__C4_tp , (unsigned char )77 ) )continue ;
if ((((struct fct *)_au2_n -> _expr__O4.__C4_tp ))-> _fct_f_virtual )return _au2_n ;
}
}
}
else 
# 1223 ""
if (_au3_f -> _fct_f_virtual && (_type_check ( _au2_n -> _expr__O4.__C4_tp , _au0_s -> _expr__O4.__C4_tp , (unsigned char )77 ) == 0 ))
# 1224 ""
return
# 1224 ""
_au2_n ;
}
else if (_au2_n = find_virtual ( _au2_bcl , _au0_s ) )
# 1227 ""
return _au2_n ;
}
return (struct name *)0 ;
}
;

# 1231 ""
Pexpr _classdef_find_name (_au0_this , _au0_s , _au0_cl )
# 378 ""
struct classdef *_au0_this ;

# 1231 ""
char *_au0_s ;

# 1231 ""
Pclass _au0_cl ;
{ 
# 1233 ""
Pname _au1_n ;

# 1233 ""
_au1_n = _table_look ( _au0_this -> _classdef_memtbl , _au0_s , (unsigned char )0 ) ;
if (_au1_n ){ 
# 1235 ""
if (_au1_n -> _expr__O4.__C4_tp ){ 
# 1236 ""
switch (_au1_n -> _expr__O4.__C4_tp -> _node_base ){ 
# 1237 ""
case 76 : 
# 1238 ""
break ;
case 108 : 
# 1240 ""
if ((((struct fct *)_au1_n -> _expr__O4.__C4_tp ))-> _fct_f_virtual == 0 ){ 
# 1241 ""
if (_au1_n -> _name_n_dcl_printed == 0 )_name_dcl_print ( _au1_n , (unsigned
# 1241 ""
char )0 ) ;
break ;
}
default : 
# 1245 ""
if (_au0_this -> _classdef_c_body == 1 )_classdef_dcl_print ( _au0_this , (struct name *)0 ) ;
}
}
if (_au1_n -> _node_base == 25 ){ 
# 1249 ""
if (mex && (_au1_n -> _name_n_scope == 0 )){ 
# 1250 ""
if (((((((_au0_this == mec )|| (mec && _classdef_has_friendFPCclassdef___ (
# 1250 ""
_au0_this , mec ) ))|| (mef && _classdef_has_friendFPCfct___ ( _au0_this , mef ) ))|| ((((_au1_n -> _name_n_protect && mec )&& _classdef_has_base ( mec , _au0_this )
# 1250 ""
)&& tcl )&& ((tcl == mec )|| _classdef_has_base ( tcl , mec ) )))|| (((_au1_n -> _name_n_protect && mec )&& tcl )&& _classdef_has_friendFPCclassdef___ ( tcl ,
# 1250 ""
mec ) ))|| ((((_au1_n -> _name_n_protect && mef )&& tcl )&& _classdef_has_base ( tcl , _au0_this ) )&& friend_check ( tcl , _au0_this , mef )
# 1250 ""
))|| (((((Cdcl && (Cdcl -> _node_base == 85 ))&& (Cdcl -> _name_n_stclass == 31 ))&& Cdcl -> _expr__O6.__C6_n_initializer )&& Cdcl -> _name__O8.__C8_n_qualifier )&& ((((((struct classdef *)(((struct
# 1250 ""
basetype *)Cdcl -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ))== _au0_this )|| (_au1_n -> _name_n_protect && _classdef_has_base ( ((struct classdef *)(((struct basetype *)Cdcl -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))->
# 1250 ""
_basetype_b_name -> _expr__O4.__C4_tp ), _au0_this ) ))|| _classdef_has_friendFPCclassdef___ ( ((struct classdef *)(((struct basetype *)Cdcl -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ), _au0_this ) )))
# 1276 ""
;
# 1276 ""
else 
# 1277 ""
{ 
# 1278 ""
{ 
# 1403 ""
struct ea _au0__V40 ;

# 1403 ""
struct ea _au0__V41 ;

# 1403 ""
struct ea _au0__V42 ;

# 1278 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n cannot access%n: %sM", (struct ea *)( ( (((struct ea *)(& _au0__V40 ))-> _ea__O1.__C1_p = ((char *)me )), ((((struct ea *)(&
# 1278 ""
_au0__V40 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V41 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1278 ""
_au0__V41 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V42 ))-> _ea__O1.__C1_p = ((char *)(_au1_n -> _name_n_protect ? "protected":
# 1278 ""
"private"))), ((((struct ea *)(& _au0__V42 ))))) ) , (struct ea *)ea0 ) ;
mex = 0 ;
} }
}
_au1_n = _au1_n -> _name__O8.__C8_n_qualifier ;
mex = 0 ;
}
if ((_au0_cl == 0 )|| (_au0_cl == _au0_this )){ 
# 1286 ""
if (((mptr == 0 )&& (_au1_n -> _name_n_stclass != 31 ))&& (_au1_n -> _name_n_stclass != 13 ))
# 1288 ""
{
# 1288 ""

# 1289 ""
Ptype _au4_t ;

# 1324 ""
Pname _au4_th ;
Pexpr _au4_r ;

# 1326 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1289 ""
_au4_t = _au1_n -> _expr__O4.__C4_tp ;
if ((mex && (_au1_n -> _name_n_scope == 0 ))&& (_au1_n -> _expr__O4.__C4_tp -> _node_base != 76 )){ 
# 1291 ""
if (((((((_au0_this == mec )|| (mec && _classdef_has_friendFPCclassdef___ (
# 1291 ""
_au0_this , mec ) ))|| (mef && _classdef_has_friendFPCfct___ ( _au0_this , mef ) ))|| ((((_au1_n -> _name_n_protect && mec )&& _classdef_has_base ( mec , _au0_this )
# 1291 ""
)&& tcl )&& ((tcl == mec )|| _classdef_has_base ( tcl , mec ) )))|| (((_au1_n -> _name_n_protect && mec )&& tcl )&& _classdef_has_friendFPCclassdef___ ( tcl ,
# 1291 ""
mec ) ))|| ((((_au1_n -> _name_n_protect && mef )&& tcl )&& _classdef_has_base ( tcl , _au0_this ) )&& friend_check ( tcl , _au0_this , mef )
# 1291 ""
))|| (((((Cdcl && (Cdcl -> _node_base == 85 ))&& (Cdcl -> _name_n_stclass == 31 ))&& Cdcl -> _expr__O6.__C6_n_initializer )&& Cdcl -> _name__O8.__C8_n_qualifier )&& ((((((struct classdef *)(((struct
# 1291 ""
basetype *)Cdcl -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ))== _au0_this )|| (_au1_n -> _name_n_protect && _classdef_has_base ( ((struct classdef *)(((struct basetype *)Cdcl -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))->
# 1291 ""
_basetype_b_name -> _expr__O4.__C4_tp ), _au0_this ) ))|| _classdef_has_friendFPCclassdef___ ( ((struct classdef *)(((struct basetype *)Cdcl -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ), _au0_this ) )))
# 1318 ""
;
# 1318 ""
else 
# 1319 ""
{ 
# 1320 ""
{ 
# 1403 ""
struct ea _au0__V43 ;

# 1403 ""
struct ea _au0__V44 ;

# 1403 ""
struct ea _au0__V45 ;

# 1320 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n cannot access%n: %sM", (struct ea *)( ( (((struct ea *)(& _au0__V43 ))-> _ea__O1.__C1_p = ((char *)me )), ((((struct ea *)(&
# 1320 ""
_au0__V43 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V44 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1320 ""
_au0__V44 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V45 ))-> _ea__O1.__C1_p = ((char *)(_au1_n -> _name_n_protect ? "protected":
# 1320 ""
"private"))), ((((struct ea *)(& _au0__V45 ))))) ) , (struct ea *)ea0 ) ;
mex = 0 ;
} }
}
_au4_th = cc -> _dcl_context_c_this ;

# 1324 ""
_au4_r = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1324 ""
((unsigned char )44 ), ((struct expr *)_au4_th ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au1_n )),
# 1324 ""
((_au0__Xthis__ctor_ref ))) ) ) ;

# 1326 ""
if (_au4_th )( (_au4_th -> _name_n_used ++ )) ;
( (_au1_n -> _name_n_used ++ )) ;
_au4_r -> _expr__O4.__C4_tp = _au4_t ;
return _au4_r ;
}
if ((mex && (_au1_n -> _name_n_scope == 0 ))&& (_au1_n -> _expr__O4.__C4_tp -> _node_base != 76 )){ 
# 1332 ""
if (((((((_au0_this == mec )|| (mec && _classdef_has_friendFPCclassdef___ (
# 1332 ""
_au0_this , mec ) ))|| (mef && _classdef_has_friendFPCfct___ ( _au0_this , mef ) ))|| ((((_au1_n -> _name_n_protect && mec )&& _classdef_has_base ( mec , _au0_this )
# 1332 ""
)&& tcl )&& ((tcl == mec )|| _classdef_has_base ( tcl , mec ) )))|| (((_au1_n -> _name_n_protect && mec )&& tcl )&& _classdef_has_friendFPCclassdef___ ( tcl ,
# 1332 ""
mec ) ))|| ((((_au1_n -> _name_n_protect && mef )&& tcl )&& _classdef_has_base ( tcl , _au0_this ) )&& friend_check ( tcl , _au0_this , mef )
# 1332 ""
))|| (((((Cdcl && (Cdcl -> _node_base == 85 ))&& (Cdcl -> _name_n_stclass == 31 ))&& Cdcl -> _expr__O6.__C6_n_initializer )&& Cdcl -> _name__O8.__C8_n_qualifier )&& ((((((struct classdef *)(((struct
# 1332 ""
basetype *)Cdcl -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ))== _au0_this )|| (_au1_n -> _name_n_protect && _classdef_has_base ( ((struct classdef *)(((struct basetype *)Cdcl -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))->
# 1332 ""
_basetype_b_name -> _expr__O4.__C4_tp ), _au0_this ) ))|| _classdef_has_friendFPCclassdef___ ( ((struct classdef *)(((struct basetype *)Cdcl -> _name__O8.__C8_n_qualifier -> _expr__O4.__C4_tp ))-> _basetype_b_name -> _expr__O4.__C4_tp ), _au0_this ) )))
# 1362 ""
;
# 1362 ""
else 
# 1363 ""
{ 
# 1364 ""
{ 
# 1403 ""
struct ea _au0__V46 ;

# 1403 ""
struct ea _au0__V47 ;

# 1403 ""
struct ea _au0__V48 ;

# 1364 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n cannot access%n: %sM", (struct ea *)( ( (((struct ea *)(& _au0__V46 ))-> _ea__O1.__C1_p = ((char *)me )), ((((struct ea *)(&
# 1364 ""
_au0__V46 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V47 ))-> _ea__O1.__C1_p = ((char *)_au1_n )), ((((struct ea *)(&
# 1364 ""
_au0__V47 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V48 ))-> _ea__O1.__C1_p = ((char *)(_au1_n -> _name_n_protect ? "protected":
# 1364 ""
"private"))), ((((struct ea *)(& _au0__V48 ))))) ) , (struct ea *)ea0 ) ;
mex = 0 ;
} }
}
( (_au1_n -> _name_n_used ++ )) ;
return (struct expr *)_au1_n ;
}
}
if (((((_au0_cl == 0 )|| (_au0_cl == _au0_this ))&& (_au0_this -> _classdef_csu != 36 ))&& (_au0_this -> _classdef_csu != 167 ))&& (strcmp ( (char *)_au0_s ,
# 1372 ""
(char *)"__as") == 0 ))
# 1375 ""
{ 
# 1376 ""
if ((_au0_this -> _classdef_baselist == 0 )|| (_au0_this -> _classdef_baselist && (_au0_this -> _classdef_baselist -> _basecl_bclass -> _classdef_obj_size !=
# 1376 ""
_au0_this -> _classdef_obj_size )))
# 1377 ""
{ 
# 1378 ""
Pname _au3_cn ;

# 1380 ""
Pname _au3_x ;

# 1378 ""
_au3_cn = _table_look ( ktbl , _au0_this -> _classdef_string , (unsigned char )0 ) ;
if (_au3_cn -> _expr__O4.__C4_tp -> _node_base == 119 )_au3_cn = (((struct basetype *)_au3_cn -> _expr__O4.__C4_tp ))-> _basetype_b_name ;
_au3_x = _table_look ( gtbl , "__as", (unsigned char )0 ) ;
if (_au3_x ){ 
# 1382 ""
Pfct _au4_f ;

# 1382 ""
_au4_f = (((struct fct *)_au3_x -> _expr__O4.__C4_tp ));
if (_au4_f -> _node_base == 108 ){ 
# 1384 ""
Pptr _au5_r ;

# 1384 ""
_au5_r = _type_is_ref ( _au4_f -> _fct_argtype -> _expr__O4.__C4_tp ) ;
if (_au5_r ){ 
# 1386 ""
Pname _au6_cnn ;

# 1386 ""
_au6_cnn = _type_is_cl_obj ( _au5_r -> _pvtyp_typ ) ;
if (_au6_cnn && (_au3_cn == _au6_cnn ))return (struct expr *)0 ;
}
}
else 
# 1389 ""
{ 
# 1390 ""
{ Plist _au5_gl ;

# 1390 ""
_au5_gl = (((struct gen *)_au4_f ))-> _gen_fct_list ;

# 1390 ""
for(;_au5_gl ;_au5_gl = _au5_gl -> _name_list_l ) { 
# 1391 ""
Pptr _au6_r ;

# 1391 ""
_au6_r = _type_is_ref ( (((struct fct *)_au5_gl -> _name_list_f ))-> _fct_argtype -> _expr__O4.__C4_tp ) ;
if (_au6_r ){ 
# 1393 ""
Pname _au7_cnn ;

# 1393 ""
_au7_cnn = _type_is_cl_obj ( _au6_r -> _pvtyp_typ ) ;
if (_au7_cnn && (_au3_cn == _au7_cnn ))return (struct expr *)0 ;
}
}
}
}
}

# 1399 ""
return (make_assignment ( _au3_cn ) ? _classdef_find_name ( _au0_this , _au0_s , _au0_cl ) : (((struct expr *)0 )));
}
}
return _classdef_find_in_base ( _au0_this , _au0_s , _au0_cl ) ;
}
;

# 1404 ""
Pexpr _classdef_find_in_base (_au0_this , _au0_s , _au0_cl )
# 378 ""
struct classdef *_au0_this ;

# 1404 ""
char *_au0_s ;

# 1404 ""
Pclass _au0_cl ;
{ 
# 1406 ""
Pbcl _au1_bc ;
Pexpr _au1_e ;
Pbcl _au1_b ;

# 1409 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1406 ""
_au1_bc = 0 ;
_au1_e = 0 ;
for(_au1_b = _au0_this -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) { 
# 1409 ""
Pclass _au2_ccl ;
Pexpr _au2_ee ;

# 1409 ""
_au2_ccl = ((_au0_cl == _au0_this )? (((struct classdef *)0 )): _au0_cl );
_au2_ee = _classdef_find_name ( _au1_b -> _basecl_bclass , _au0_s , _au2_ccl ) ;
if (_au2_ee ){ 
# 1412 ""
if (_au0_this -> _classdef_c_body == 1 ){ 
# 1413 ""
if ((_au1_b != _au0_this -> _classdef_baselist )|| (_au1_b -> _node_base == 77 ))
# 1414 ""
_classdef_dcl_print ( _au0_this ,
# 1414 ""
(struct name *)0 ) ;
else { 
# 1416 ""
Pexpr _au5_ex ;

# 1416 ""
_au5_ex = _au2_ee ;
while (((_au5_ex -> _node_base == 177 )&& (_au5_ex -> _expr__O5.__C5_i1 == 1 ))|| ((_au5_ex -> _node_base == 44 )&& (_au5_ex -> _expr__O5.__C5_e1 == (struct expr *)cc ->
# 1417 ""
_dcl_context_c_this )))
# 1418 ""
_au5_ex = _au5_ex -> _expr__O7.__C7_mem ;
switch (_au5_ex -> _expr__O4.__C4_tp -> _node_base ){ 
# 1420 ""
case 76 : 
# 1421 ""
break ;
case 108 : 
# 1423 ""
if ((((struct fct *)_au5_ex -> _expr__O4.__C4_tp ))-> _fct_f_virtual == 0 )break ;
default : 
# 1425 ""
_classdef_dcl_print ( _au0_this , (struct name *)0 ) ;
}
}
}
if (_au1_e ){ 
# 1430 ""
Pexpr _au4_ex ;
int _au4_evb ;
int _au4_eb ;

# 1438 ""
Pexpr _au4_eex ;
int _au4_eevb ;
int _au4_eeb ;

# 1430 ""
_au4_ex = _au1_e ;
_au4_evb = 0 ;
_au4_eb = 0 ;
while ((_au4_ex -> _node_base == 177 )|| ((_au4_ex -> _node_base == 44 )&& (_au4_ex -> _expr__O5.__C5_e1 == (struct expr *)cc -> _dcl_context_c_this )))
# 1434 ""
{ 
# 1435 ""
if (_au4_ex ->
# 1435 ""
_node_base == 177 )_au4_evb += (((int )_au4_ex -> _expr__O5.__C5_i1 ));
_au4_ex = _au4_ex -> _expr__O7.__C7_mem ;
}
_au4_eex = _au2_ee ;

# 1438 ""
_au4_eevb = (_au1_b -> _node_base == 77 );

# 1438 ""
_au4_eeb = (_au1_b -> _node_base != 77 );

# 1441 ""
while ((_au4_eex -> _node_base == 177 )|| ((_au4_eex -> _node_base == 44 )&& (_au4_eex -> _expr__O5.__C5_e1 == (struct expr *)cc -> _dcl_context_c_this )))
# 1442 ""
{ 
# 1443 ""
if (_au4_eex ->
# 1443 ""
_node_base == 177 )_au4_eevb += (((int )_au4_eex -> _expr__O5.__C5_i1 ));
_au4_eex = _au4_eex -> _expr__O7.__C7_mem ;
}
if (_au4_ex != _au4_eex ){ 
# 1447 ""
Pclass _au5_ocl ;
Pclass _au5_ncl ;
int _au5_eb ;
int _au5_eeb ;

# 1447 ""
_au5_ocl = (((struct fct *)_au4_ex -> _expr__O4.__C4_tp ))-> _fct_memof ;
_au5_ncl = (((struct fct *)_au4_eex -> _expr__O4.__C4_tp ))-> _fct_memof ;
_au5_eb = _classdef_has_base ( _au5_ocl , _au5_ncl ) ;
_au5_eeb = _classdef_has_base ( _au5_ncl , _au5_ocl ) ;
if ((_au5_eb == 0 )&& (_au5_eeb == 0 )){ 
# 1452 ""
{ 
# 1520 ""
struct ea _au0__V49 ;

# 1520 ""
struct ea _au0__V50 ;

# 1452 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous%n and%n", (struct ea *)( ( (((struct ea *)(& _au0__V49 ))-> _ea__O1.__C1_p = ((char *)_au4_ex )), ((((struct ea *)(&
# 1452 ""
_au0__V49 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V50 ))-> _ea__O1.__C1_p = ((char *)_au4_eex )), ((((struct ea *)(&
# 1452 ""
_au0__V50 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
else if (_au5_eb ){ 
# 1456 ""
if (_au4_eevb < _au4_evb ){ 
# 1520 ""
struct ea _au0__V51 ;

# 1520 ""
struct ea _au0__V52 ;

# 1456 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous%n and%n (different sub-objects)", (struct ea *)( ( (((struct ea *)(& _au0__V51 ))-> _ea__O1.__C1_p = ((char *)_au4_ex )), ((((struct ea *)(&
# 1456 ""
_au0__V51 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V52 ))-> _ea__O1.__C1_p = ((char *)_au4_eex )), ((((struct ea *)(&
# 1456 ""
_au0__V52 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else { 
# 1459 ""
_au1_e = _au2_ee ;
_au1_bc = _au1_b ;
if (_au4_evb < _au4_eevb ){ 
# 1520 ""
struct ea _au0__V53 ;

# 1520 ""
struct ea _au0__V54 ;

# 1461 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous%n and%n (different sub-objects)", (struct ea *)( ( (((struct ea *)(& _au0__V53 ))-> _ea__O1.__C1_p = ((char *)_au4_ex )), ((((struct ea *)(&
# 1461 ""
_au0__V53 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V54 ))-> _ea__O1.__C1_p = ((char *)_au4_eex )), ((((struct ea *)(&
# 1461 ""
_au0__V54 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
if ((_au4_evb == 0 )&& (_au4_eevb == 0 )){ 
# 1464 ""
{ 
# 1520 ""
struct ea _au0__V55 ;

# 1520 ""
struct ea _au0__V56 ;

# 1464 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous%n and%n (different sub-objects)", (struct ea *)( ( (((struct ea *)(& _au0__V55 ))-> _ea__O1.__C1_p = ((char *)_au4_ex )), ((((struct ea *)(&
# 1464 ""
_au0__V55 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V56 ))-> _ea__O1.__C1_p = ((char *)_au4_eex )), ((((struct ea *)(&
# 1464 ""
_au0__V56 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}
else if ((_au4_ex -> _node_base == 85 )&& ((((struct name *)_au4_ex ))-> _name_n_evaluated || ((((struct name *)_au4_ex ))-> _name_n_sto == 14 )))
# 1468 ""
{ }
else
# 1469 ""

# 1470 ""
if ((_au4_evb == 0 )&& (_au4_eevb == 0 )){ 
# 1471 ""
{ 
# 1520 ""
struct ea _au0__V57 ;

# 1520 ""
struct ea _au0__V58 ;

# 1471 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous%n and%n (no virtualB)", (struct ea *)( ( (((struct ea *)(& _au0__V57 ))-> _ea__O1.__C1_p = ((char *)_au4_ex )), ((((struct ea *)(&
# 1471 ""
_au0__V57 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V58 ))-> _ea__O1.__C1_p = ((char *)_au4_eex )), ((((struct ea *)(&
# 1471 ""
_au0__V58 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
else if ((_au4_evb && (_au4_eevb == 0 ))|| (_au4_eevb && (_au4_evb == 0 ))){ 
# 1475 ""
{ 
# 1520 ""
struct ea _au0__V59 ;

# 1520 ""
struct ea _au0__V60 ;

# 1475 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"ambiguous%n and%n (one not in virtualB)", (struct ea *)( ( (((struct ea *)(& _au0__V59 ))-> _ea__O1.__C1_p = ((char *)_au4_ex )), ((((struct ea *)(&
# 1475 ""
_au0__V59 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V60 ))-> _ea__O1.__C1_p = ((char *)_au4_eex )), ((((struct ea *)(&
# 1475 ""
_au0__V60 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
break ;
} }
}
else { 
# 1480 ""
_au1_e = _au2_ee ;
_au1_bc = _au1_b ;
}
}
}
if (_au1_e == 0 )return (struct expr *)0 ;
if (mex && (_au1_bc -> _basecl_ppp == 174 )){ 
# 1487 ""
if (((_au0_this == mec )|| (mec && _classdef_has_friendFPCclassdef___ ( _au0_this , mec ) ))|| (mef &&
# 1487 ""
_classdef_has_friendFPCfct___ ( _au0_this , mef ) ))
# 1490 ""
;
else { 
# 1492 ""
{ 
# 1520 ""
struct ea _au0__V61 ;

# 1520 ""
struct ea _au0__V62 ;

# 1520 ""
struct ea _au0__V63 ;

# 1492 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n cannot access %s: %s is a privateBC", (struct ea *)( ( (((struct ea *)(& _au0__V61 ))-> _ea__O1.__C1_p = ((char *)me )), ((((struct ea *)(&
# 1492 ""
_au0__V61 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V62 ))-> _ea__O1.__C1_p = ((char *)_au0_s )), ((((struct ea *)(&
# 1492 ""
_au0__V62 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V63 ))-> _ea__O1.__C1_p = ((char *)_au1_bc -> _basecl_bclass -> _classdef_string )),
# 1492 ""
((((struct ea *)(& _au0__V63 ))))) ) , (struct ea *)ea0 ) ;
mex = 0 ;
} }
}
if ((_au1_e -> _node_base == 85 )&& ((((struct name *)_au1_e ))-> _name_n_stclass == 31 ))
# 1497 ""
{ 
# 1498 ""
( ((((struct name *)_au1_e ))-> _name_n_used ++ ))
# 1498 ""
;
return _au1_e ;
}
if (_au1_e -> _node_base != 85 )
# 1502 ""
if (_au1_bc -> _node_base == 77 ){ 
# 1503 ""
_au1_e -> _expr__O7.__C7_mem = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), (
# 1503 ""
( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct
# 1503 ""
expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = _au1_bc -> _basecl_bclass -> _classdef_string ), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au1_e -> _expr__O7.__C7_mem ),
# 1503 ""
((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au1_e -> _expr__O7.__C7_mem -> _expr__O5.__C5_i1 = 1 ;
_au1_e -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp = _au1_e -> _expr__O7.__C7_mem -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ;
}
else if (_au1_bc != _au0_this -> _classdef_baselist ){ 
# 1508 ""
if (_au1_e -> _expr__O5.__C5_e1 == (struct expr *)cc -> _dcl_context_c_this ){ 
# 1509 ""
_au1_e -> _expr__O7.__C7_mem = (struct
# 1509 ""
expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ), (unsigned char
# 1509 ""
)177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = _au1_bc -> _basecl_bclass -> _classdef_string ), (
# 1509 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au1_e -> _expr__O7.__C7_mem ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au1_e -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp = _au1_e -> _expr__O7.__C7_mem -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ;
}
else { 
# 1513 ""
Pexpr _au3_ee ;

# 1514 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1513 ""
_au3_ee = _au1_e ;
while (_au3_ee -> _expr__O5.__C5_e1 -> _node_base == 44 )_au3_ee = _au3_ee -> _expr__O5.__C5_e1 ;
_au3_ee -> _expr__O7.__C7_mem = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct
# 1515 ""
expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = _au1_bc ->
# 1515 ""
_basecl_bclass -> _classdef_string ), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au3_ee -> _expr__O7.__C7_mem ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au3_ee -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp = _au3_ee -> _expr__O7.__C7_mem -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ;
}
}
return _au1_e ;
}
;

# 1521 ""
int has_virt (_au0_cl )Pclass _au0_cl ;
{ 
# 1524 ""
Pbcl _au1_b ;

# 1523 ""
if (_au0_cl -> _classdef_virt_count )return 1 ;
for(_au1_b = _au0_cl -> _classdef_baselist ;_au1_b ;_au1_b = _au1_b -> _basecl_next ) 
# 1525 ""
if (_au1_b -> _basecl_bclass -> _classdef_virt_count || has_virt ( _au1_b -> _basecl_bclass ) )return 1 ;
# 1525 ""

# 1526 ""
return (int )0 ;
}
;

# 1528 ""
Pname find_vptr (_au0_cl )Pclass _au0_cl ;
{ 
# 1530 ""
while (_au0_cl ){ 
# 1531 ""
Pname _au2_vp ;

# 1533 ""
Pbcl _au2_b ;

# 1531 ""
_au2_vp = _table_look ( _au0_cl -> _classdef_memtbl , "__vptr", (unsigned char )0 ) ;
if (_au2_vp )return _au2_vp ;
_au2_b = _au0_cl -> _classdef_baselist ;
_au0_cl = 0 ;
for(;_au2_b ;_au2_b = _au2_b -> _basecl_next ) 
# 1536 ""
if (_au2_b -> _node_base == 85 ){ 
# 1537 ""
_au0_cl = _au2_b -> _basecl_bclass ;
break ;
}
}
return (struct name *)0 ;
}
;

# 1543 ""
Pname dummy_fct ;
char make_dummy ()
# 1545 ""
{ 
# 1546 ""
Pname _au1_x ;

# 1546 ""
_au1_x = (struct name *)_name__ctor ( (struct name *)0 , "..") ;
_au1_x -> _expr__O4.__C4_tp = (struct type *)_fct__ctor ( (struct fct *)0 , Pvoid_type , (struct name *)0 , (unsigned char )1 ) ;
dummy_fct = _name_dcl ( _au1_x , gtbl , (unsigned char )14 ) ;
_name__dtor ( _au1_x , 1) ;
}
;

# 1551 ""
extern char check_visibility (_au0_n , _au0_q , _au0_cl , _au0_tbl , _au0_fn )Pname _au0_n ;

# 1551 ""
Pname _au0_q ;

# 1551 ""
Pclass _au0_cl ;

# 1551 ""
Ptable _au0_tbl ;

# 1551 ""
Pname _au0_fn ;
{ 
# 1557 ""
Pname _au1_nn ;
char *_au1_s ;

# 1561 ""
Pname _au1_nx ;

# 1563 ""
Plist _au1_gl ;

# 1553 ""
if (_au0_fn == 0 ){ 
# 1554 ""
if (dummy_fct == 0 )make_dummy ( ) ;
_au0_fn = dummy_fct ;
}
_au1_nn = (struct name *)_name__ctor ( (struct name *)0 , (char *)0 ) ;

# 1557 ""
_au1_s = (((char *)_au0_n -> _name_n_tbl_list ));

# 1559 ""
_au1_nn -> _expr__O5.__C5_string = (_au1_s ? _au1_s : _au0_n -> _expr__O5.__C5_string );
_au1_nn -> _name__O8.__C8_n_qualifier = _au0_q ;
_au1_nx = (((struct name *)find_name ( _au1_nn , _au0_cl , _au0_tbl , 44 , _au0_fn ) ));
if (_au1_nx -> _expr__O4.__C4_tp -> _node_base != 76 )return ;
for(_au1_gl = (((struct gen *)_au1_nx -> _expr__O4.__C4_tp ))-> _gen_fct_list ;_au1_gl ;_au1_gl = _au1_gl -> _name_list_l ) { 
# 1564 ""
Pname _au2_nn ;

# 1564 ""
_au2_nn = _au1_gl -> _name_list_f ;
if (_au0_n == _au2_nn ){ 
# 1566 ""
if (_au2_nn -> _name_n_scope )return ;
if (_au0_fn ){ 
# 1568 ""
Pclass _au4_ncl ;
Pname _au4_fncn ;
Pclass _au4_mec ;
Pfct _au4_f ;

# 1568 ""
_au4_ncl = (((struct classdef *)_au2_nn -> _expr__O7.__C7_n_table -> _table_t_name -> _expr__O4.__C4_tp ));
_au4_fncn = _au0_fn -> _expr__O7.__C7_n_table -> _table_t_name ;
_au4_mec = (_au4_fncn ? (((struct classdef *)_au4_fncn -> _expr__O4.__C4_tp )): (((struct classdef *)0 )));
_au4_f = (((struct fct *)_au0_fn -> _expr__O4.__C4_tp ));
if ((((((_au4_ncl == _au4_mec )|| (_au4_mec && _classdef_has_friendFPCclassdef___ ( _au4_ncl , _au4_mec ) ))|| _classdef_has_friendFPCfct___ ( _au4_ncl , _au4_f ) )|| ((_au0_n -> _name_n_protect &&
# 1572 ""
_au4_mec )&& _classdef_has_base ( _au4_mec , _au4_ncl ) ))|| ((_au0_n -> _name_n_protect && _au4_mec )&& _classdef_has_friendFPCclassdef___ ( _au0_cl , _au4_mec ) ))|| (((_au0_n -> _name_n_protect &&
# 1572 ""
_classdef_has_base ( _au0_cl , _au4_ncl ) )&& _classdef_has_friendFPCfct___ ( _au0_cl , _au4_f ) )&& friend_check ( _au0_cl , _au4_ncl , _au4_f ) ))
# 1587 ""
return ;
# 1587 ""
}

# 1589 ""
{ 
# 1594 ""
struct ea _au0__V64 ;

# 1594 ""
struct ea _au0__V65 ;

# 1594 ""
struct ea _au0__V66 ;

# 1589 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"%n cannot access%n: %sM", (struct ea *)( ( (((struct ea *)(& _au0__V64 ))-> _ea__O1.__C1_p = ((char *)_au0_fn )), ((((struct ea *)(&
# 1589 ""
_au0__V64 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V65 ))-> _ea__O1.__C1_p = ((char *)_au2_nn )), ((((struct ea *)(&
# 1589 ""
_au0__V65 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V66 ))-> _ea__O1.__C1_p = ((char *)(_au2_nn -> _name_n_protect ? "protected":
# 1589 ""
"private"))), ((((struct ea *)(& _au0__V66 ))))) ) , (struct ea *)ea0 ) ;
return ;
} }
}
errorFI_PC__ ( (int )'i' , (char *)"visibility check failed") ;
}
;

/* the end */
