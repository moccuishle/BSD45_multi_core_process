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
extern char _ctype [];
extern Pname Ntmp ;
Pname find_vptr ();
extern int no_of_returns ;
extern Pname new_fct ;
extern Pstmt del_list ;
extern Pstmt break_del_list ;
extern Pstmt continue_del_list ;
extern Pname curr_fct ;
extern Pexpr init_list ;
extern struct loc no_where ;
extern int imeasure ;
Pexpr cdvec (_au0_f , _au0_vec , _au0_cl , _au0_cd , _au0_tail , _au0_i )Pname _au0_f ;

# 843 ""
Pexpr _au0_vec ;

# 843 ""
Pclass _au0_cl ;

# 843 ""
Pname _au0_cd ;

# 843 ""
int _au0_tail ;

# 843 ""
Pexpr _au0_i ;
{ 
# 845 ""
Pexpr _au1_sz ;

# 848 ""
Pexpr _au1_esz ;

# 850 ""
Pexpr _au1_noe ;

# 854 ""
Pexpr _au1_arg ;

# 855 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 855 ""
struct call *_au0__Xthis__ctor_call ;

# 845 ""
_au1_sz = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 845 ""
((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au0_cl )),
# 845 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
_au1_sz -> _expr__O4.__C4_tp = (struct type *)uint_type ;
(_type_tsizeof ( (struct type *)_au0_cl ) );
_au1_esz = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 848 ""
((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au0_cl )),
# 848 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
_au1_esz -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au1_noe = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 850 ""
((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au0_vec -> _expr__O4.__C4_tp ),
# 850 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
_au1_noe -> _expr__O4.__C4_tp = (struct type *)int_type ;
_au1_noe = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )51 , _au1_noe , _au1_esz ) ;
_au1_noe -> _expr__O4.__C4_tp = (struct type *)uint_type ;
_au1_arg = (_au0_i ? _expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_i , (struct expr *)0 ) : (((struct expr *)0 )));
# 854 ""

# 855 ""
_au1_arg = ((0 <= _au0_tail )? _expr__ctor ( (struct expr *)0 , (unsigned char )140 , zero , _au1_arg ) : _au1_arg );
_au1_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , (struct expr *)_au0_cd , _au1_arg ) ;
_expr_lval ( (struct expr *)_au0_cd , (unsigned char )112 ) ;
_au1_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au1_sz , _au1_arg ) ;
_au1_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au1_noe , _au1_arg ) ;
_au1_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_vec , _au1_arg ) ;
_au1_arg = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
# 861 ""
(unsigned char )109 , ((struct expr *)_au0_f ), _au1_arg ) )) , ((_au0__Xthis__ctor_call ))) ) ;
_au1_arg -> _node_base = 146 ;
_au1_arg -> _expr__O7.__C7_fct_name = _au0_f ;
return _au1_arg ;
}
;

# 866 ""
Pstmt trim_tail (_au0_tt )Pstmt _au0_tt ;
{ 
# 868 ""
if (_au0_tt == 0 )return (struct stmt *)0 ;
while (_au0_tt -> _stmt_s_list ){ 
# 870 ""
Pstmt _au2_tpx ;
switch (_au0_tt -> _node_base ){ 
# 872 ""
case 166 : 
# 873 ""
_au2_tpx = trim_tail ( _au0_tt -> _stmt__O10.__C10_s2 ) ;
goto tpxl ;
case 116 : 
# 876 ""
_au2_tpx = trim_tail ( _au0_tt -> _stmt_s ) ;
tpxl :
# 878 ""
if (_au2_tpx == 0 )return (struct stmt *)0 ;
switch (_au2_tpx -> _node_base ){ 
# 880 ""
case 72 : 
# 881 ""
break ;
case 7 : 
# 883 ""
case 3 : 
# 884 ""
case 19 : 
# 885 ""
case 28 : 
# 886 ""
if (_au0_tt -> _stmt_s_list -> _node_base != 115 )_au0_tt -> _stmt_s_list =
# 886 ""
0 ;
default : 
# 888 ""
return _au2_tpx ;
}
default : 
# 891 ""
if (_au0_tt = _au0_tt -> _stmt_s_list )break ;
return (struct stmt *)0 ;
case 28 : 
# 894 ""
if (_au0_tt -> _stmt_s_list -> _node_base != 115 )_au0_tt -> _stmt_s_list = 0 ;
return _au0_tt ;
}
}
switch (_au0_tt -> _node_base ){ 
# 899 ""
case 166 : return trim_tail ( _au0_tt -> _stmt__O10.__C10_s2 ) ;
case 116 : if (_au0_tt -> _stmt_s )return trim_tail ( _au0_tt -> _stmt_s ) ;
default : return _au0_tt ;
}
}
;

# 904 ""
extern Ptype Pfct_type ;
Pexpr mptr_assign (_au0_n , _au0_in )Pexpr _au0_n ;

# 905 ""
Pexpr _au0_in ;
{ 
# 907 ""
Pexpr _au1_i1 ;
Pexpr _au1_i2 ;
Pexpr _au1_i3 ;

# 925 ""
Pexpr _au1_nd ;

# 927 ""
Pexpr _au1_e1 ;
Pexpr _au1_ni ;

# 930 ""
Pexpr _au1_e2 ;
Pexpr _au1_nf ;

# 933 ""
Pexpr _au1_e3 ;
Pexpr _au1_ee ;

# 935 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 910 ""
if (_au0_n -> _node_base == 85 )
# 911 ""
( ((((struct name *)_au0_n ))-> _name_n_used ++ )) ;
if (_au0_in -> _node_base == 85 ){ 
# 913 ""
_au1_i1 = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot =
# 913 ""
(struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ), (unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , (
# 913 ""
(_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "d"), ( (_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_in ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au1_i1 -> _expr__O5.__C5_i1 = 9 ;
_au1_i2 = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 915 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "i"), (
# 915 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_in ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au1_i2 -> _expr__O5.__C5_i1 = 9 ;
_au1_i3 = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 917 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "f"), (
# 917 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_in ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au1_i3 -> _expr__O5.__C5_i1 = 9 ;
}
else { 
# 921 ""
_au1_i1 = _au0_in -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ;
_au1_i2 = _au0_in -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 ;
_au1_i3 = _au0_in -> _expr__O6.__C6_e2 ;
}
_au1_nd = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 925 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "d"), (
# 925 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_n ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au1_nd -> _expr__O5.__C5_i1 = 9 ;
_au1_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au1_nd , _au1_i1 ) ;

# 927 ""
_au1_ni = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 927 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "i"), (
# 927 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_n ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;

# 929 ""
_au1_ni -> _expr__O5.__C5_i1 = 9 ;
_au1_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au1_ni , _au1_i2 ) ;

# 930 ""
_au1_nf = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 930 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "f"), (
# 930 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_n ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;

# 932 ""
_au1_nf -> _expr__O5.__C5_i1 = 9 ;
_au1_e3 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au1_nf , _au1_i3 ) ;

# 933 ""
_au1_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au1_e2 , _au1_e3 ) ;

# 935 ""
return (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au1_e1 , _au1_ee ) ;
}
;

# 937 ""
Pstmt _block_simpl (_au0_this )
# 701 ""
struct block *_au0_this ;

# 938 ""
{ 
# 939 ""
int _au1_i ;
Pname _au1_n ;
Pstmt _au1_ss ;

# 941 ""
Pstmt _au1_sst ;
Pstmt _au1_dd ;

# 942 ""
Pstmt _au1_ddt ;
Pstmt _au1_stail ;
Ptable _au1_old_scope ;

# 941 ""
_au1_ss = 0 ;

# 941 ""
_au1_sst = 0 ;
_au1_dd = 0 ;

# 942 ""
_au1_ddt = 0 ;

# 944 ""
_au1_old_scope = scope ;
if (_au0_this -> _stmt__O10.__C10_own_tbl == 0 ){ 
# 946 ""
_au1_ss = (_au0_this -> _stmt_s ? _stmt_simpl ( _au0_this -> _stmt_s ) : (((struct stmt *)0 )));
return _au1_ss ;
}
scope = _au0_this -> _stmt_memtbl ;
if (scope -> _table_init_stat == 0 )scope -> _table_init_stat = 1 ;
for(_au1_n = _table_get_mem ( scope , _au1_i = 1 ) ;_au1_n ;_au1_n = _table_get_mem ( scope , ++ _au1_i ) ) { 
# 952 ""
Pstmt _au2_st ;
Pname _au2_cln ;
Pexpr _au2_in ;

# 955 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 952 ""
_au2_st = 0 ;

# 954 ""
_au2_in = _au1_n -> _expr__O6.__C6_n_initializer ;
if (_au2_in ){ 
# 956 ""
scope -> _table_init_stat = 2 ;
if (_au1_n -> _name_n_sto == 14 ){ 
# 958 ""
{ 
# 1179 ""
struct ea _au0__V12 ;

# 958 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au1_n -> _name_where , (char *)"Id local extern%n", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char
# 958 ""
*)_au1_n )), ((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
continue ;
} }
}
switch (_au1_n -> _name_n_scope ){ 
# 963 ""
case 136 : 
# 964 ""
case 0 : 
# 965 ""
case 25 : 
# 966 ""
continue ;
}
if (_au1_n -> _name_n_stclass == 31 ){ 
# 969 ""
if (_au2_in && (_au2_in -> _node_base == 186 )){ 
# 970 ""
Pname _au4_cn ;
Pname _au4_x ;
Ptype _au4_ct ;

# 985 ""
Pexpr _au4_set ;

# 986 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 973 ""
if (_au4_cn = _type_is_cl_obj ( _au1_n -> _expr__O4.__C4_tp ) ){ 
# 974 ""
_au4_ct = (struct type *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct
# 974 ""
ptr *)_new ( (long )(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ =
# 974 ""
_au1_n -> _expr__O4.__C4_tp ), ((_au0__Xthis__ctor_ptr ))) ) ) ) ;
_au4_x = make_tmp ( 'F' , _au4_ct , gtbl ) ;
_au4_x -> _expr__O6.__C6_n_initializer = zero ;
}
else 
# 979 ""
_au4_x = make_tmp ( 'F' , (struct type *)int_type , scope ) ;
_au4_x -> _name_n_sto = (_au1_n -> _name_n_stclass = 31 );
if (_au2_in -> _expr__O6.__C6_e2 )
# 982 ""
_au2_in -> _node_base = 70 ;
else 
# 984 ""
_au2_in = _au2_in -> _expr__O5.__C5_e1 ;
;
if (_au4_cn ){ 
# 987 ""
_name_dcl_print ( _au4_x , (unsigned char )0 ) ;
{ Pclass _au5_cl ;
Pname _au5_dtor ;

# 1000 ""
Pexpr _au5_xe ;

# 988 ""
_au5_cl = (((struct classdef *)_au4_cn -> _expr__O4.__C4_tp ));
_au5_dtor = ( _au5_cl -> _classdef_c_dtor ) ;
if (_au5_dtor ){ 
# 991 ""
Pexpr _au6_eee ;
Pexpr _au6_c ;

# 994 ""
Pexpr _au6_cc ;

# 996 ""
Pstmt _au6_dls ;

# 997 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 991 ""
_au6_eee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , (struct expr *)_au4_x , (struct expr *)0 ) ;
_au6_c = call_dtor ( _au6_eee , (struct expr *)_au5_dtor , (struct expr *)0 , 45 , one ) ;
_au6_c -> _expr__O4.__C4_tp = (struct type *)any_type ;
_au6_cc = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )68 , _au6_c , zero ) ;
_au6_cc -> _expr__O7.__C7_cond = (struct expr *)_au4_x ;
_au6_dls = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 996 ""
((unsigned char )72 ), _au1_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au6_cc ), ((_au0__Xthis__ctor_estmt )))
# 996 ""
) ) ;
if (st_dlist )_au6_dls -> _stmt_s_list = st_dlist ;
st_dlist = _au6_dls ;
}
_au5_xe = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )145 , (struct expr *)0 , (struct expr *)_au1_n ) ;
_au4_set = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au4_x , _au5_xe ) ;
_au4_set -> _expr__O4.__C4_tp = _au4_ct ;
}
}
else 
# 1004 ""
{ 
# 1005 ""
_au4_set = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au4_x , one ) ;
# 1005 ""

# 1006 ""
_au4_set -> _expr__O4.__C4_tp = (struct type *)int_type ;
}
_au2_in = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au2_in , _au4_set ) ;
_au2_in = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )186 , zero , _au2_in ) ;
_au2_in -> _expr__O7.__C7_cond = (struct expr *)_au4_x ;
}
else 
# 1013 ""
continue ;
}
if (_au2_in ){ 
# 1016 ""
if (((_au2_in -> _node_base == 124 )&& (_au2_in -> _expr__O6.__C6_e2 == 0 ))|| ((_au2_in -> _node_base == 81 )&& (_au1_n -> _expr__O4.__C4_tp ->
# 1016 ""
_node_base == 110 )))
# 1018 ""
if (ansi_opt == 0 ){ 
# 1019 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'s' , & _au1_n -> _name_where , (char *)"initialization of automatic aggregate", (struct ea *)ea0 ,
# 1019 ""
(struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
continue ;
}
}
if (_au1_n -> _expr__O4.__C4_tp == 0 )continue ;
if (_au1_n -> _name_n_evaluated )continue ;
{ char *_au3_s ;
register char _au3_c3 ;

# 1025 ""
_au3_s = _au1_n -> _expr__O5.__C5_string ;
_au3_c3 = (_au3_s [4 ]);
if (((((_au3_s [0 ])== '_' )&& ((_au3_s [1 ])== '_' ))&& ((_au3_s [2 ])== 'D' ))&& (((_ctype + 1 )[_au3_c3 ])& 04 ))continue ;
}
if (_au2_cln = _type_is_cl_obj ( _au1_n -> _expr__O4.__C4_tp ) ){ 
# 1030 ""
Pclass _au3_cl ;
Pname _au3_d ;

# 1032 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1030 ""
_au3_cl = (((struct classdef *)_au2_cln -> _expr__O4.__C4_tp ));
_au3_d = ( _au3_cl -> _classdef_c_dtor ) ;
if (_au3_d ){ 
# 1033 ""
if (((_au1_n -> _name_n_stclass == 31 )&& _au2_in )&& (_au2_in -> _node_base == 186 ))
# 1036 ""
goto stat_init ;
{ Pexpr _au4_dl ;
Pstmt _au4_dls ;

# 1039 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1037 ""
_au4_dl = call_dtor ( (struct expr *)_au1_n , (struct expr *)_au3_d , (struct expr *)0 , 45 , one ) ;
_au4_dls = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1038 ""
((unsigned char )72 ), no_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au4_dl ), ((_au0__Xthis__ctor_estmt ))) )
# 1038 ""
) ;
if (_au1_dd ){ 
# 1040 ""
_au4_dls -> _stmt_s_list = _au1_dd ;
_au1_dd = _au4_dls ;
}
else 
# 1044 ""
_au1_ddt = (_au1_dd = _au4_dls );
}
}

# 1046 ""
if (_au2_in ){ 
# 1047 ""
switch (_au2_in -> _node_base ){ 
# 1048 ""
case 111 : 
# 1049 ""
if (_au2_in -> _expr__O5.__C5_e1 -> _node_base == 146 ){ 
# 1050 ""
Pname _au6_fn ;

# 1051 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1050 ""
_au6_fn = _au2_in -> _expr__O5.__C5_e1 -> _expr__O7.__C7_fct_name ;
if ((_au6_fn == 0 )|| (_au6_fn -> _name_n_oper != 161 ))goto ddd ;
_au2_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1052 ""
((unsigned char )72 ), _au1_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au2_in -> _expr__O5.__C5_e1 ),
# 1052 ""
((_au0__Xthis__ctor_estmt ))) ) ) ;
_au1_n -> _expr__O6.__C6_n_initializer = 0 ;
break ;
}
goto ddd ;
case 186 : 
# 1058 ""
stat_init :
# 1059 ""
_au2_in -> _node_base = 68 ;
_au2_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1060 ""
((unsigned char )72 ), _au1_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au2_in ), ((_au0__Xthis__ctor_estmt )))
# 1060 ""
) ) ;
_au1_n -> _expr__O6.__C6_n_initializer = 0 ;
break ;
case 147 : 
# 1064 ""
_au2_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor (
# 1064 ""
((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), _au1_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e =
# 1064 ""
_au2_in -> _expr__O5.__C5_e1 ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
_au1_n -> _expr__O6.__C6_n_initializer = 0 ;
break ;
case 70 : 
# 1068 ""
if (_au2_in -> _expr__O5.__C5_e1 == (struct expr *)_au1_n ){ 
# 1069 ""
_au2_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( (
# 1069 ""
(_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), _au1_n -> _name_where , ((struct stmt *)0 ))
# 1069 ""
)) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au2_in ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
_au1_n -> _expr__O6.__C6_n_initializer = 0 ;
break ;
}
default : 
# 1074 ""
goto ddd ;
}
}
}
else if (cl_obj_vec ){ 
# 1079 ""
Pclass _au3_cl ;
Pname _au3_d ;
Pname _au3_c ;

# 1082 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1079 ""
_au3_cl = (((struct classdef *)cl_obj_vec -> _expr__O4.__C4_tp ));
_au3_d = ( _au3_cl -> _classdef_c_dtor ) ;
_au3_c = _classdef_has_ictor ( _au3_cl ) ;
_au1_n -> _expr__O6.__C6_n_initializer = 0 ;
if (_au3_c ){ 
# 1084 ""
if ((_au2_in == 0 )|| (_au2_in -> _node_base == 124 )){ 
# 1085 ""
Pexpr _au5_a ;

# 1086 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1085 ""
_au5_a = cdvec ( vec_new_fct , (struct expr *)_au1_n , _au3_cl , _au3_c , -1, (struct expr *)0 ) ;
_au2_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1086 ""
((unsigned char )72 ), _au1_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au5_a ), ((_au0__Xthis__ctor_estmt )))
# 1086 ""
) ) ;
}
else 
# 1089 ""
_au2_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct
# 1089 ""
stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )72 ), _au1_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au2_in ),
# 1089 ""
((_au0__Xthis__ctor_estmt ))) ) ) ;
}
if (_au3_d ){ 
# 1092 ""
Pfct _au4_f ;
int _au4_i ;

# 1092 ""
_au4_f = (((struct fct *)_au3_d -> _expr__O4.__C4_tp ));
_au4_i = 0 ;
{ Pname _au4_nn ;

# 1094 ""
_au4_nn = _au4_f -> _fct_f_args -> _name_n_list ;

# 1094 ""
for(;_au4_nn && _au4_nn -> _name_n_list ;_au4_nn = _au4_nn -> _name_n_list ) _au4_i ++ ;
{ Pexpr _au4_a ;
Pstmt _au4_dls ;

# 1097 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1097 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1095 ""
_au4_a = cdvec ( vec_del_fct , (struct expr *)_au1_n , _au3_cl , _au3_d , (int )0 , (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), (
# 1095 ""
( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct
# 1095 ""
expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long )_au4_i )), ((_au0__Xthis__ctor_ival ))) ) ) ) ;
_au4_dls = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1096 ""
((unsigned char )72 ), no_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au4_a ), ((_au0__Xthis__ctor_estmt ))) )
# 1096 ""
) ;
if (_au1_dd ){ 
# 1098 ""
_au4_dls -> _stmt_s_list = _au1_dd ;
_au1_dd = _au4_dls ;
}
else 
# 1102 ""
_au1_ddt = (_au1_dd = _au4_dls );
}
}
}
}
else 
# 1105 ""
if (_au2_in ){ 
# 1106 ""
switch (_au2_in -> _node_base ){ 
# 1107 ""
case 124 : 
# 1108 ""
switch (_au1_n -> _name_n_scope ){ 
# 1109 ""
case 108 : 
# 1110 ""
if
# 1110 ""
(_au2_in -> _expr__O6.__C6_e2 ){ 
# 1111 ""
Pexpr _au6_ee ;

# 1112 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1111 ""
_au6_ee = mptr_assign ( (struct expr *)_au1_n , _au2_in ) ;
_au2_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1112 ""
((unsigned char )72 ), _au1_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au6_ee ), ((_au0__Xthis__ctor_estmt )))
# 1112 ""
) ) ;
_au1_n -> _expr__O6.__C6_n_initializer = 0 ;
break ;
}
case 136 : 
# 1117 ""
if (ansi_opt == 0 ){ 
# 1179 ""
struct ea _au0__V13 ;

# 1117 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"Ir list for localV%n", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_p = ((char *)_au1_n )),
# 1117 ""
((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
break ;
case 186 : 
# 1121 ""
_au2_in -> _node_base = 68 ;
_au2_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1122 ""
((unsigned char )72 ), _au1_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au2_in ), ((_au0__Xthis__ctor_estmt )))
# 1122 ""
) ) ;
_au1_n -> _expr__O6.__C6_n_initializer = 0 ;
break ;
case 81 : 
# 1126 ""
if (_au1_n -> _expr__O4.__C4_tp -> _node_base == 110 )break ;
default : 
# 1128 ""
ddd :
# 1129 ""
{ Pexpr _au5_ee ;

# 1130 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1129 ""
_au5_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au1_n , _au2_in ) ;
_au2_st = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1130 ""
((unsigned char )72 ), _au1_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au5_ee ), ((_au0__Xthis__ctor_estmt )))
# 1130 ""
) ) ;
_au1_n -> _expr__O6.__C6_n_initializer = 0 ;
}
}
}
if (_au2_st ){ 
# 1136 ""
if (_au1_ss )
# 1137 ""
_au1_sst -> _stmt_s_list = _au2_st ;
else 
# 1139 ""
_au1_ss = _au2_st ;
_au1_sst = _au2_st ;
}
}
if (_au1_dd ){ 
# 1144 ""
Pstmt _au2_od ;
Pstmt _au2_obd ;
Pstmt _au2_ocd ;

# 1147 ""
struct pair *_au0__Xthis__ctor_pair ;

# 1144 ""
_au2_od = del_list ;
_au2_obd = break_del_list ;
_au2_ocd = continue_del_list ;
_stmt_simpl ( _au1_dd ) ;
del_list = (_au2_od ? (((struct stmt *)( (_au0__Xthis__ctor_pair = 0 ), ( ( (_au0__Xthis__ctor_pair = 0 ), (_au0__Xthis__ctor_pair = (struct pair *)_stmt__ctor ( ((struct
# 1148 ""
stmt *)_au0__Xthis__ctor_pair ), (unsigned char )166 , curloc , _au1_dd ) )) , ( (_au0__Xthis__ctor_pair -> _stmt__O10.__C10_s2 = _au2_od ), ((_au0__Xthis__ctor_pair ))) )
# 1148 ""
) )): _au1_dd );
break_del_list = ((break_del_list && _au2_obd )? (((struct stmt *)( (_au0__Xthis__ctor_pair = 0 ), ( ( (_au0__Xthis__ctor_pair = 0 ), (_au0__Xthis__ctor_pair = (struct pair *)_stmt__ctor (
# 1149 ""
((struct stmt *)_au0__Xthis__ctor_pair ), (unsigned char )166 , curloc , _au1_dd ) )) , ( (_au0__Xthis__ctor_pair -> _stmt__O10.__C10_s2 = _au2_obd ), ((_au0__Xthis__ctor_pair )))
# 1149 ""
) ) )): _au1_dd );
continue_del_list = ((continue_del_list && _au2_ocd )? (((struct stmt *)( (_au0__Xthis__ctor_pair = 0 ), ( ( (_au0__Xthis__ctor_pair = 0 ), (_au0__Xthis__ctor_pair = (struct pair *)_stmt__ctor (
# 1150 ""
((struct stmt *)_au0__Xthis__ctor_pair ), (unsigned char )166 , curloc , _au1_dd ) )) , ( (_au0__Xthis__ctor_pair -> _stmt__O10.__C10_s2 = _au2_ocd ), ((_au0__Xthis__ctor_pair )))
# 1150 ""
) ) )): _au1_dd );
_au1_stail = (_au0_this -> _stmt_s ? _stmt_simpl ( _au0_this -> _stmt_s ) : (((struct stmt *)0 )));
{ Pfct _au2_f ;

# 1152 ""
_au2_f = (((struct fct *)curr_fct -> _expr__O4.__C4_tp ));
if ((((_au0_this != _au2_f -> _fct_body )|| (_au2_f -> _fct_returns -> _node_base == 38 ))|| ((_au2_f -> _fct_returns -> _node_base != 38 )&& (no_of_returns == 0 )))||
# 1153 ""
(strcmp ( (char *)curr_fct -> _expr__O5.__C5_string , (char *)"main") == 0 ))
# 1156 ""
{ 
# 1157 ""
if (_au1_stail ){ 
# 1158 ""
Pstmt _au4_tt ;

# 1158 ""
_au4_tt = (((_au1_stail -> _node_base == 28 )|| (_au1_stail -> _node_base == 115 ))? _au1_stail : trim_tail ( _au1_stail ) );
if (_au4_tt -> _node_base != 28 )_au1_stail -> _stmt_s_list = _au1_dd ;
}
else 
# 1162 ""
_au0_this -> _stmt_s = _au1_dd ;
_au1_stail = _au1_ddt ;
}
del_list = _au2_od ;
continue_del_list = _au2_ocd ;
break_del_list = _au2_obd ;
}
}
else _au1_stail = (_au0_this -> _stmt_s ? _stmt_simpl ( _au0_this -> _stmt_s ) : (((struct stmt *)0 )));
if (_au1_ss ){ 
# 1172 ""
_stmt_simpl ( _au1_ss ) ;
_au1_sst -> _stmt_s_list = _au0_this -> _stmt_s ;
_au0_this -> _stmt_s = _au1_ss ;
if (_au1_stail == 0 )_au1_stail = _au1_sst ;
}
scope = _au1_old_scope ;
return _au1_stail ;
}
;

# 1180 ""
int no_sizeof = 0 ;
char _expr_simpl (_au0_this )
# 557 ""
struct expr *_au0_this ;

# 1182 ""
{ 
# 1183 ""
if ((_au0_this == 0 )|| (_au0_this -> _node_permanent == 2 ))return ;
switch (_au0_this -> _node_base ){ 
# 1185 ""
case 177 : 
# 1186 ""
_expr_simpl ( _au0_this -> _expr__O7.__C7_mem ) ;
case 168 : 
# 1188 ""
return ;
case 145 : 
# 1190 ""
case 112 : 
# 1191 ""
_expr_simpl ( _au0_this -> _expr__O6.__C6_e2 ) ;
switch (_au0_this -> _expr__O6.__C6_e2 -> _node_base ){ 
# 1193 ""
case 45 : 
# 1194 ""
case 44 : 
# 1195 ""
{ Pref _au4_r ;
Pname _au4_m ;

# 1195 ""
_au4_r = (((struct ref *)_au0_this -> _expr__O6.__C6_e2 ));
_au4_m = (((struct name *)_au4_r -> _expr__O7.__C7_mem ));
while (_au4_m -> _node_base == 177 )_au4_m = (((struct name *)_au4_m -> _expr__O7.__C7_mem ));
if (_au4_m -> _name_n_stclass == 31 ){ 
# 1199 ""
Pexpr _au5_x ;
delp :
# 1201 ""
_au5_x = _au0_this -> _expr__O6.__C6_e2 ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_au4_m ;
_au4_r -> _expr__O7.__C7_mem = 0 ;
if (_au5_x && (_au5_x -> _node_permanent == 0 ))_expr_del ( _au5_x ) ;
}
else if (_au4_m -> _expr__O4.__C4_tp -> _node_base == 108 ){ 
# 1207 ""
Pfct _au5_f ;

# 1207 ""
_au5_f = (((struct fct *)_au4_m -> _expr__O4.__C4_tp ));
if (_au5_f -> _fct_f_virtual ){ 
# 1209 ""
int _au6_index ;
Pexpr _au6_ie ;

# 1211 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1209 ""
_au6_index = _au5_f -> _fct_f_virtual ;
_au6_ie = (struct expr *)(_au6_index ? ( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct
# 1210 ""
expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long
# 1210 ""
)_au6_index )), ((_au0__Xthis__ctor_ival ))) ) ) : (((struct ival *)0 )));
if (_au6_ie )_au6_ie -> _expr__O4.__C4_tp = (struct type *)int_type ;
{ Pname _au6_cn ;
Pname _au6_vp ;

# 1212 ""
_au6_cn = _au4_m -> _expr__O7.__C7_n_table -> _table_t_name ;
_au6_vp = find_vptr ( ((struct classdef *)_au6_cn -> _expr__O4.__C4_tp )) ;
_au4_r -> _expr__O7.__C7_mem = (struct expr *)_au6_vp ;
_au0_this -> _node_base = 111 ;
_au0_this -> _expr__O5.__C5_e1 = _au0_this -> _expr__O6.__C6_e2 ;
_au0_this -> _expr__O6.__C6_e2 = _au6_ie ;
}
}
else 
# 1219 ""
{ 
# 1220 ""
goto delp ;
}
}
break ;
}
}
break ;
case 66 : 
# 1228 ""
case 67 : 
# 1229 ""
Ntmp = 0 ;
default : 
# 1231 ""
if (_au0_this -> _expr__O5.__C5_e1 )_expr_simpl ( _au0_this -> _expr__O5.__C5_e1 ) ;
if (_au0_this -> _expr__O6.__C6_e2 )_expr_simpl ( _au0_this -> _expr__O6.__C6_e2 ) ;
break ;
case 71 : 
# 1235 ""
case 147 : 
# 1236 ""
{ Pname _au3_n ;

# 1236 ""
_au3_n = 0 ;
_expr_simpl ( _au0_this -> _expr__O5.__C5_e1 ) ;
_expr_simpl ( _au0_this -> _expr__O6.__C6_e2 ) ;
if ((_au0_this -> _expr__O5.__C5_e1 -> _node_base == 168 )&& (_au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 == 0 ))_au3_n = _au0_this -> _expr__O5.__C5_e1 -> _expr__O7.__C7_il -> _iline_fct_name ;
if ((_au0_this -> _expr__O6.__C6_e2 -> _node_base == 168 )&& (_au0_this -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 == 0 ))_au3_n = _au0_this -> _expr__O6.__C6_e2 -> _expr__O7.__C7_il -> _iline_fct_name ;
if (_au3_n ){ 
# 1354 ""
struct ea _au0__V14 ;

# 1241 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"call of inline void%n in commaE", (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)_au3_n )),
# 1241 ""
((((struct ea *)(& _au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
case 85 : 
# 1244 ""
case 144 : 
# 1245 ""
case 82 : 
# 1246 ""
case 83 : 
# 1247 ""
case 84 : 
# 1248 ""
case 150 : 
# 1249 ""
case
# 1249 ""
151 : 
# 1250 ""
case 152 : 
# 1251 ""
case 81 : 
# 1252 ""
case 86 : 
# 1253 ""
case 124 : 
# 1254 ""
return ;
case 30 : 
# 1256 ""
if (_au0_this -> _expr__O5.__C5_e1 )_expr_simpl ( _au0_this -> _expr__O5.__C5_e1 ) ;
return ;
case 146 : 
# 1259 ""
case 109 : 
# 1260 ""
_call_simpl ( ((struct call *)_au0_this )) ;
break ;
case 23 : 
# 1263 ""
case 184 : 
# 1264 ""
_expr_simpl_new ( _au0_this ) ;
return ;
case 9 : 
# 1267 ""
case 188 : 
# 1268 ""
_expr_simpl_delete ( _au0_this ) ;
break ;
case 68 : 
# 1271 ""
_expr_simpl ( _au0_this -> _expr__O7.__C7_cond ) ;
Ntmp = 0 ;
_expr_simpl ( _au0_this -> _expr__O6.__C6_e2 ) ;
case 113 : 
# 1275 ""
case 44 : 
# 1276 ""
_expr_simpl ( _au0_this -> _expr__O5.__C5_e1 ) ;
break ;
case 45 : 
# 1279 ""
_expr_simpl ( _au0_this -> _expr__O5.__C5_e1 ) ;
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1281 ""
case 71 : 
# 1282 ""
case 147 : 
# 1283 ""
{ 
# 1284 ""
Pexpr _au4_ex ;

# 1284 ""
_au4_ex = _au0_this -> _expr__O5.__C5_e1 ;
cfr :
# 1286 ""
switch (_au4_ex -> _expr__O6.__C6_e2 -> _node_base ){ 
# 1287 ""
case 85 : 
# 1288 ""
_au0_this -> _node_base = 44 ;
_au4_ex -> _expr__O6.__C6_e2 = _expr_address ( _au4_ex -> _expr__O6.__C6_e2 ) ;
break ;
case 71 : 
# 1292 ""
case 147 : 
# 1293 ""
_au4_ex = _au4_ex -> _expr__O6.__C6_e2 ;
goto cfr ;
}
}
}
break ;
case 70 : 
# 1300 ""
{ 
# 1301 ""
Pfct _au3_f ;
Pexpr _au3_th ;

# 1301 ""
_au3_f = 0 ;
_au3_th = 0 ;
if (curr_fct ){ 
# 1304 ""
_au3_f = (((struct fct *)curr_fct -> _expr__O4.__C4_tp ));
_au3_th = (struct expr *)_au3_f -> _fct_f_this ;
}
imeasure ++ ;
if (_au0_this -> _expr__O5.__C5_e1 )_expr_simpl ( _au0_this -> _expr__O5.__C5_e1 ) ;
if (_au0_this -> _expr__O6.__C6_e2 ){ 
# 1310 ""
Pexpr _au4_c ;

# 1310 ""
_au4_c = _au0_this -> _expr__O6.__C6_e2 ;
_expr_simpl ( _au4_c ) ;
while (_au4_c -> _node_base == 113 )_au4_c = _au4_c -> _expr__O5.__C5_e1 ;
if (_au4_c -> _node_base == 124 )_au0_this -> _expr__O6.__C6_e2 = _au4_c ;
if (_au0_this -> _expr__O6.__C6_e2 -> _node_base == 124 ){ 
# 1315 ""
Pexpr _au5_ee ;
Pexpr _au5_eee ;

# 1315 ""
_au5_ee = mptr_assign ( _au0_this -> _expr__O5.__C5_e1 , _au0_this -> _expr__O6.__C6_e2 ) ;
_au5_eee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au5_ee -> _expr__O6.__C6_e2 , _au0_this -> _expr__O5.__C5_e1 ) ;
_au0_this -> _expr__O5.__C5_e1 = _au5_ee -> _expr__O5.__C5_e1 ;
_au0_this -> _expr__O6.__C6_e2 = _au5_eee ;
_au0_this -> _node_base = 71 ;
_expr__dtor ( _au5_ee , 1) ;
}
}
if (((_au3_th && (_au3_th == _au0_this -> _expr__O5.__C5_e1 ))&& (curr_fct -> _name_n_oper == 161 ))&& init_list ){ 
# 1324 ""
Pclass _au4_cl ;

# 1324 ""
_au4_cl = (((struct classdef *)(((struct basetype *)(((struct ptr *)_au3_th -> _expr__O4.__C4_tp ))-> _pvtyp_typ ))-> _basetype_b_name -> _expr__O4.__C4_tp ));
if (_au4_cl -> _classdef_c_body == 1 )_classdef_dcl_print ( _au4_cl , (struct name *)0 ) ;
imeasure ++ ;
_au0_this -> _node_base = 71 ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au0_this -> _expr__O5.__C5_e1 , _au0_this -> _expr__O6.__C6_e2 ) ;
# 1328 ""

# 1329 ""
_au0_this -> _expr__O6.__C6_e2 = init_list ;
if (warning_opt )
# 1331 ""
{ 
# 1354 ""
struct ea _au0__V15 ;

# 1331 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"assignment to ``this'' inK: try defining%t::operator new() instead", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)_au3_f ->
# 1331 ""
_fct_memof )), ((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
break ;
}
}
switch (_au0_this -> _node_base ){ 
# 1337 ""
case 68 : 
# 1338 ""
case 66 : 
# 1339 ""
case 67 : 
# 1340 ""
if (Ntmp ){ 
# 1354 ""
struct ea _au0__V16 ;

# 1354 ""
struct ea _au0__V17 ;

# 1340 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"temporary ofC%n with destructor needed in%kE", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_p = ((char *)Ntmp )),
# 1340 ""
((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1340 ""
_node_base )), ((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} default : 
# 1342 ""
Ntmp = 0 ;
}
if ((_au0_this -> _expr__O4.__C4_tp == (struct type *)int_type )|| (_au0_this -> _expr__O4.__C4_tp == (struct type *)defa_type )){ 
# 1345 ""
Neval = 0 ;
no_sizeof = 1 ;
{ long _au2_i ;

# 1347 ""
_au2_i = _expr_eval ( _au0_this ) ;
no_sizeof = 0 ;
if (Neval == 0 ){ 
# 1350 ""
_au0_this -> _node_base = 150 ;
_au0_this -> _expr__O5.__C5_i1 = _au2_i ;
}
}
}
}
;

# 1355 ""
Pexpr vptr_entry (_au0_pp , _au0_ie , _au0_cl )Pexpr _au0_pp ;

# 1355 ""
Pexpr _au0_ie ;

# 1355 ""
Pclass _au0_cl ;
{ 
# 1357 ""
Pptr _au1_ttemp ;

# 1363 ""
Pname _au1_vp ;

# 1365 ""
Pexpr _au1_vptr ;

# 1366 ""
struct ref *_au0__Xthis__ctor_ref ;

# 1357 ""
_au1_ttemp = _type_is_ptr_or_ref ( _au0_pp -> _expr__O4.__C4_tp ) ;
if (_au1_ttemp ){ 
# 1359 ""
Ptype _au2_pt ;
Pclass _au2_pc ;

# 1361 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1359 ""
_au2_pt = _au1_ttemp -> _pvtyp_typ ;
_au2_pc = (((struct classdef *)_type_is_cl_obj ( _au2_pt ) -> _expr__O4.__C4_tp ));
if (_au2_pc != _au0_cl )_au0_pp = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor (
# 1361 ""
((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au0_pp , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast ->
# 1361 ""
_expr__O7.__C7_tp2 = ((struct type *)_au0_cl ))), ((_au0__Xthis__ctor_cast ))) ) ) ;
}
_au1_vp = find_vptr ( _au0_cl ) ;
if (_au1_vp == 0 )errorFI_PC__ ( (int )'i' , (char *)"can't find vptr") ;
_au1_vptr = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 1365 ""
((unsigned char )44 ), _au0_pp , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au1_vp )), ((_au0__Xthis__ctor_ref )))
# 1365 ""
) ) ;
return (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au1_vptr , _au0_ie ) ;
}
;

# 1368 ""
Pexpr new_this (_au0_pp , _au0_ee )Pexpr _au0_pp ;

# 1368 ""
Pexpr _au0_ee ;
{ 
# 1370 ""
Pexpr _au1_dee ;

# 1372 ""
Pexpr _au1_nthis ;

# 1374 ""
Ptype _au1_ct ;

# 1375 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1375 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1375 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1370 ""
_au1_dee = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1370 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "d"), (
# 1370 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au0_ee ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au1_dee -> _expr__O5.__C5_i1 = 9 ;
_au1_nthis = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 1372 ""
(unsigned char )113 , _au0_pp , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = Pchar_type )),
# 1372 ""
((_au0__Xthis__ctor_cast ))) ) ) ;
_au1_nthis = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )54 , _au1_nthis , _au1_dee ) ;
_au1_ct = _au0_pp -> _expr__O4.__C4_tp ;
if ((_au0_pp -> _node_base == 85 )&& (((struct name *)_au0_pp ))-> _name_n_xref )_au1_ct = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), (
# 1375 ""
(_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), (
# 1375 ""
(_au0__Xthis__ctor_ptr -> _pvtyp_typ = _au0_pp -> _expr__O4.__C4_tp ), ((_au0__Xthis__ctor_ptr ))) ) ) ) ))) ;
return (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 1376 ""
(unsigned char )113 , _au1_nthis , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au1_ct )),
# 1376 ""
((_au0__Xthis__ctor_cast ))) ) ) ;
}
;

# 1378 ""
Pcall vcall (_au0_pp , _au0_ie , _au0_f , _au0_cl , _au0_args )Pexpr _au0_pp ;

# 1378 ""
Pexpr _au0_ie ;

# 1378 ""
Pfct _au0_f ;

# 1378 ""
Pclass _au0_cl ;

# 1378 ""
Pexpr _au0_args ;
{ 
# 1382 ""
Pexpr _au1_ee ;
Pexpr _au1_fee ;

# 1385 ""
Ptype _au1_pft ;

# 1387 ""
Pexpr _au1_r ;

# 1389 ""
Pexpr _au1_nthis ;

# 1392 ""
Pcall _au1_c ;

# 1393 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1393 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1393 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1393 ""
struct call *_au0__Xthis__ctor_call ;

# 1380 ""
if (_au0_cl -> _classdef_c_body == 1 )_classdef_dcl_print ( _au0_cl , (struct name *)0 ) ;
imeasure += 6 ;
_au1_ee = vptr_entry ( _au0_pp , _au0_ie , _au0_cl ) ;

# 1382 ""
_au1_fee = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1382 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "f"), (
# 1382 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au1_ee ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;

# 1384 ""
_au1_fee -> _expr__O5.__C5_i1 = 9 ;
_au1_pft = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), ( (_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr)))
# 1385 ""
), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), ( (_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)_au0_f )), ((_au0__Xthis__ctor_ptr ))) )
# 1385 ""
) ) ))) ;
_au1_fee = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 1386 ""
(unsigned char )113 , _au1_fee , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au1_pft )),
# 1386 ""
((_au0__Xthis__ctor_cast ))) ) ) ;
_au1_r = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au1_fee , (struct expr *)0 ) ;
_au1_r -> _expr__O7.__C7_tp2 = (((struct type *)_au0_f -> _fct_f_this ));
_au1_nthis = new_this ( _au0_pp , _au1_ee ) ;
_au0_args = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au1_nthis , _au0_args ) ;
_expr_simpl ( _au0_args ) ;
_au1_c = (struct call *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
# 1392 ""
(unsigned char )109 , _au1_r , _au0_args ) )) , ((_au0__Xthis__ctor_call ))) ) ;
_au1_c -> _expr__O4.__C4_tp = _au0_f -> _fct_returns ;
return _au1_c ;
}
;

# 1396 ""
char _call_simpl (_au0_this )
# 571 ""
struct call *_au0_this ;

# 1397 ""
{ 
# 1398 ""
Pname _au1_fn ;
Pfct _au1_f ;

# 1398 ""
_au1_fn = _au0_this -> _expr__O7.__C7_fct_name ;
_au1_f = (_au1_fn ? (((struct fct *)_au1_fn -> _expr__O4.__C4_tp )): (((struct fct *)0 )));
if (_au1_fn == 0 )_expr_simpl ( _au0_this -> _expr__O5.__C5_e1 ) ;
if (_au1_f ){ 
# 1402 ""
switch (_au1_f -> _node_base ){ 
# 1403 ""
case 141 : 
# 1404 ""
return ;
case 76 : 
# 1406 ""
_au0_this -> _expr__O7.__C7_fct_name = (_au1_fn = (((struct gen *)_au1_f ))-> _gen_fct_list -> _name_list_f );
_au1_f = (((struct fct *)_au1_fn -> _expr__O4.__C4_tp ));
}
}
switch (_au0_this -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1411 ""
case 173 : 
# 1412 ""
{ 
# 1413 ""
Pexpr _au3_p ;
Pexpr _au3_q ;
Pclass _au3_cl ;
Pfct _au3_f ;

# 1428 ""
extern int has_virt ();
extern int nin ;

# 1433 ""
Pexpr _au3_qq ;

# 1436 ""
Pexpr _au3_nc ;

# 1438 ""
Pexpr _au3_nthis ;
Pexpr _au3_args ;

# 1456 ""
Pexpr _au3_c ;

# 1459 ""
Pexpr _au3_ie ;

# 1460 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 1460 ""
struct ptr *_au0__Xthis__ctor_ptr ;

# 1460 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1460 ""
Ptype _au1__Xtt__ctor_cast ;

# 1460 ""
struct call *_au0__Xthis__ctor_call ;

# 1413 ""
_au3_p = _au0_this -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 ;
_au3_q = _au0_this -> _expr__O5.__C5_e1 -> _expr__O6.__C6_e2 ;
_au3_cl = (((struct classdef *)_au0_this -> _expr__O5.__C5_e1 -> _expr__O7.__C7_tp2 ));
_au3_f = (((struct fct *)_type_deref ( _au3_q -> _expr__O4.__C4_tp ) ));
if (_au0_this -> _expr__O6.__C6_e2 )_expr_simpl ( _au0_this -> _expr__O6.__C6_e2 ) ;
if (_au3_f -> _fct_f_this == 0 ){ 
# 1419 ""
if (_au3_f -> _fct_memof == 0 )errorFI_PC__ ( (int )'i' , (char *)"memof missing") ;
{ Pname _au4_tt ;

# 1420 ""
_au4_tt = (struct name *)_name__ctor ( (struct name *)0 , "this") ;
_au4_tt -> _name_n_scope = 136 ;
_au4_tt -> _expr__O4.__C4_tp = _au3_f -> _fct_memof -> _classdef_this_type ;
_au4_tt -> _node_permanent = 1 ;
_au4_tt -> _name_n_list = _au3_f -> _fct_argtype ;
_au4_tt -> _name_n_list = (_au3_f -> _fct_f_result ? _au3_f -> _fct_f_result : _au3_f -> _fct_argtype );
_au3_f -> _fct_f_this = (_au3_f -> _fct_f_args = _au4_tt );
}
}

# 1428 ""
;

# 1428 ""
;

# 1430 ""
nin = 1 ;
if (_expr_not_simple ( _au3_q ) )errorFI_PC__ ( (int )'s' , (char *)"2nd operand of .* too complicated") ;
nin = 0 ;
_au3_qq = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1433 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "f"), (
# 1433 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au3_q ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au3_qq -> _expr__O5.__C5_i1 = 9 ;
_au3_qq = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( (_au1__Xtt__ctor_cast = (struct type *)( (((struct ptr *)( (_au0__Xthis__ctor_ptr = 0 ), (
# 1435 ""
(_au0__Xthis__ctor_ptr = (struct ptr *)_new ( (long )(sizeof (struct ptr))) ), ( (_au0__Xthis__ctor_ptr -> _node_base = ((unsigned char )125 )), (
# 1435 ""
(_au0__Xthis__ctor_ptr -> _pvtyp_typ = ((struct type *)_au3_f )), ((_au0__Xthis__ctor_ptr ))) ) ) ) ))) ), ( ( (_au0__Xthis__ctor_cast = 0 ),
# 1435 ""
(_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ), (unsigned char )113 , _au3_qq , (struct expr *)0 ) )) , (
# 1435 ""
(_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au1__Xtt__ctor_cast )), ((_au0__Xthis__ctor_cast ))) ) ) ) ;
_au3_nc = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )111 , _au3_qq , (struct expr *)0 ) ;
_au3_nc -> _expr__O7.__C7_tp2 = (((struct type *)_au3_f -> _fct_f_this ));
_au3_nthis = new_this ( _au3_p , _au3_q ) ;

# 1438 ""
_au3_args = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au3_nthis , _au0_this -> _expr__O6.__C6_e2 ) ;

# 1440 ""
imeasure += 3 ;
if (has_virt ( _au3_cl ) == 0 ){ 
# 1442 ""
if (_au3_cl -> _type_defined == 0 )
# 1443 ""
{ 
# 1583 ""
struct ea _au0__V18 ;

# 1443 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"call throughP toMF before definition ofC %t", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))-> _ea__O1.__C1_p = ((char *)_au3_cl )), ((((struct ea *)(&
# 1443 ""
_au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au0_this -> _expr__O5.__C5_e1 = _au3_nc ;
_au0_this -> _expr__O6.__C6_e2 = _au3_args ;
return ;
}
if (find_vptr ( _au3_cl ) == 0 ){ 
# 1449 ""
_au0_this -> _expr__O5.__C5_e1 = _au3_nc ;
_au0_this -> _expr__O6.__C6_e2 = _au3_args ;
return ;
}
nin = 1 ;
if (_expr_not_simple ( _au3_p ) )errorFI_PC__ ( (int )'s' , (char *)"1st operand of .* too complicated") ;
nin = 0 ;
_au3_c = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1456 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "i"), (
# 1456 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au3_q ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au3_c -> _expr__O5.__C5_i1 = 9 ;
_au3_c = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )58 , _au3_c , zero ) ;
_au3_ie = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 1459 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "i"), (
# 1459 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au3_q ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au3_ie -> _expr__O5.__C5_i1 = 9 ;
_au0_this -> _node_base = 68 ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct
# 1462 ""
expr *)_au0__Xthis__ctor_call ), (unsigned char )109 , _au3_nc , _au3_args ) )) , ((_au0__Xthis__ctor_call ))) ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)vcall ( _au3_p , _au3_ie , _au3_f , _au3_cl , _au0_this -> _expr__O6.__C6_e2 ) ;
_au0_this -> _expr__O7.__C7_cond = _au3_c ;
return ;
}
case 45 : 
# 1468 ""
case 44 : 
# 1469 ""
{ Pref _au3_r ;
Pexpr _au3_a1 ;
int _au3_obj ;

# 1544 ""
Ptype _au3_tt ;

# 1469 ""
_au3_r = (((struct ref *)_au0_this -> _expr__O5.__C5_e1 ));
_au3_a1 = _au3_r -> _expr__O5.__C5_e1 ;
_au3_obj = (_au3_r -> _expr__O6.__C6_n_initializer != 0 );
if (_au3_obj == 0 ){ 
# 1473 ""
if ((_au0_this -> _expr__O5.__C5_e1 -> _node_base == 45 )&& (_au3_a1 -> _node_base != 111 ))_au3_obj = 1 ;
}
if ((_au1_f && (_au3_obj == 0 ))&& _au1_f -> _fct_f_virtual ){ 
# 1476 ""
Pexpr _au4_a11 ;

# 1531 ""
int _au4_i ;
Pexpr _au4_ie ;
Pname _au4_cn ;

# 1540 ""
Pcall _au4_vc ;

# 1541 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1476 ""
_au4_a11 = 0 ;
switch (_au3_a1 -> _node_base ){ 
# 1478 ""
case 85 : 
# 1479 ""
case 177 : 
# 1480 ""
_au4_a11 = _au3_a1 ;
break ;
case 44 : 
# 1483 ""
case 45 : 
# 1484 ""
if ((_au3_a1 -> _expr__O5.__C5_e1 -> _node_base == 85 )|| (((_au3_a1 -> _expr__O5.__C5_e1 -> _node_base == 45 )|| (_au3_a1 ->
# 1484 ""
_expr__O5.__C5_e1 -> _node_base == 44 ))&& (_au3_a1 -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 -> _node_base == 85 )))
# 1485 ""
_au4_a11 = _au3_a1 ;
break ;
case 112 : 
# 1488 ""
case 145 : 
# 1489 ""
if ((_au3_a1 -> _expr__O6.__C6_e2 -> _node_base == 85 )|| (((_au3_a1 -> _expr__O6.__C6_e2 -> _node_base == 45 )|| (_au3_a1 ->
# 1489 ""
_expr__O6.__C6_e2 -> _node_base == 44 ))&& (_au3_a1 -> _expr__O6.__C6_e2 -> _expr__O5.__C5_e1 -> _node_base == 85 )))
# 1490 ""
_au4_a11 = _au3_a1 ;
break ;
case 113 : 
# 1493 ""
switch (_au3_a1 -> _expr__O5.__C5_e1 -> _node_base ){ 
# 1494 ""
case 85 : 
# 1495 ""
case 177 : 
# 1496 ""
_au4_a11 = _au3_a1 ;
}
}
if (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 45 ){ 
# 1500 ""
if (_au4_a11 )_au4_a11 = _expr_address ( _au4_a11 ) ;
_au3_a1 = _expr_address ( _au3_a1 ) ;
}
if (_au4_a11 == 0 ){ 
# 1504 ""
if (_au3_a1 -> _node_base == 85 )
# 1505 ""
_au4_a11 = _au3_a1 ;
else { 
# 1507 ""
Pname _au6_nx ;

# 1509 ""
Pname _au6_n ;

# 1511 ""
Pname _au6_cln ;

# 1523 ""
Pcall _au6_cc ;

# 1524 ""
struct call *_au0__Xthis__ctor_call ;

# 1507 ""
_au6_nx = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'K' ) ) ;
_au6_nx -> _expr__O4.__C4_tp = _au3_a1 -> _expr__O4.__C4_tp ;
_au6_n = _name_dcl ( _au6_nx , scope , (unsigned char )136 ) ;
_name__dtor ( _au6_nx , 1) ;
_au6_cln = _type_is_cl_obj ( _au3_a1 -> _expr__O4.__C4_tp ) ;
if (_au6_cln ){ 
# 1513 ""
Pclass _au7_cl ;

# 1513 ""
_au7_cl = (((struct classdef *)_au6_cln -> _expr__O4.__C4_tp ));
if ((Ntmp == 0 )&& ( _au7_cl -> _classdef_c_dtor ) )Ntmp = _au6_cln ;
if (( _au7_cl -> _classdef_c_itor ) )_au6_n -> _name_n_xref = 1 ;
}
_au6_n -> _name_n_scope = 108 ;
_name_assign ( _au6_n ) ;
_au4_a11 = (struct expr *)_au6_n ;
_au3_a1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au6_n , _au3_a1 ) ;
_au3_a1 -> _expr__O4.__C4_tp = _au6_n -> _expr__O4.__C4_tp ;
_expr_simpl ( _au3_a1 ) ;
_au6_cc = (struct call *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
# 1523 ""
(unsigned char )109 , ((struct expr *)0 ), ((struct expr *)0 )) )) , ((_au0__Xthis__ctor_call ))) ) ;
(*_au6_cc )= (*_au0_this );
_au0_this -> _node_base = 71 ;
_au0_this -> _expr__O5.__C5_e1 = _au3_a1 ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_au6_cc ;
_au0_this = _au6_cc ;
}
}
_au4_i = _au1_f -> _fct_f_virtual ;

# 1531 ""
_au4_ie = (struct expr *)(_au4_i ? ( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct
# 1531 ""
expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long
# 1531 ""
)_au4_i )), ((_au0__Xthis__ctor_ival ))) ) ) : (((struct ival *)0 )));

# 1531 ""
_au4_cn = _au1_fn -> _expr__O7.__C7_n_table -> _table_t_name ;

# 1534 ""
if ((((_au1_fn && _au1_fn -> _expr__O6.__C6_n_initializer )&& cc -> _dcl_context_nof )&& (cc -> _dcl_context_nof -> _name_n_oper == 161 ))&& (((struct fct *)cc -> _dcl_context_nof -> _expr__O4.__C4_tp ))->
# 1534 ""
_fct_memof -> _classdef_c_abstract )
# 1539 ""
{ 
# 1583 ""
struct ea _au0__V19 ;

# 1583 ""
struct ea _au0__V20 ;

# 1539 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"call of pure virtualF%n inK%n", (struct ea *)( ( (((struct ea *)(& _au0__V19 ))-> _ea__O1.__C1_p = ((char *)_au1_fn )), ((((struct ea *)(&
# 1539 ""
_au0__V19 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V20 ))-> _ea__O1.__C1_p = ((char *)cc -> _dcl_context_nof )), ((((struct
# 1539 ""
ea *)(& _au0__V20 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au4_vc = vcall ( _au4_a11 , _au4_ie , _au1_f , ((struct classdef *)_au4_cn -> _expr__O4.__C4_tp ), _au0_this -> _expr__O6.__C6_e2 ) ;
(*_au0_this )= (*_au4_vc );
return ;
}
_au3_tt = _au3_r -> _expr__O7.__C7_mem -> _expr__O4.__C4_tp ;
llp :
# 1546 ""
switch (_au3_tt -> _node_base ){ 
# 1547 ""
case 97 : 
# 1548 ""
_au3_tt = (((struct basetype *)_au3_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto llp ;
case 76 : 
# 1551 ""
case 108 : 
# 1552 ""
if (_au0_this -> _expr__O7.__C7_fct_name == 0 ){ 
# 1553 ""
_au0_this -> _expr__O7.__C7_fct_name = (_au1_fn = (((struct name *)_au0_this -> _expr__O5.__C5_e1 ->
# 1553 ""
_expr__O6.__C6_n_initializer )));
_au1_f = (((struct fct *)_au1_fn -> _expr__O4.__C4_tp ));
}
if (_au0_this -> _expr__O5.__C5_e1 -> _node_base == 45 )_au3_a1 = _expr_address ( _au3_a1 ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au3_a1 , _au0_this -> _expr__O6.__C6_e2 ) ;
_au0_this -> _expr__O5.__C5_e1 = _au3_r -> _expr__O7.__C7_mem ;
}
}
}
if (_au0_this -> _expr__O6.__C6_e2 )_expr_simpl ( _au0_this -> _expr__O6.__C6_e2 ) ;
if ((_au1_fn && _au1_f -> _fct_f_inline )&& (debug_opt == 0 )){ 
# 1564 ""
imeasure += _au1_f -> _fct_f_imeasure ;
{ Pclass _au2_cl ;

# 1565 ""
_au2_cl = _au1_f -> _fct_memof ;
if (_au2_cl && _au2_cl -> _classdef_c_body )_classdef_dcl_print ( _au2_cl , (struct name *)0 ) ;
{ Ptable _au2_oscope ;
Pexpr _au2_ee ;

# 1567 ""
_au2_oscope = scope ;
_au2_ee = _fct_expand ( _au1_f , _au1_fn , scope , _au0_this -> _expr__O6.__C6_e2 ) ;
scope = _au2_oscope ;
if (_au2_ee )(*(((struct expr *)_au0_this )))= (*_au2_ee );
}
}
}
else 
# 1572 ""
if ((_au1_fn && (_au1_f -> _fct_f_inline == 0 ))&& _au1_f -> _fct_f_imeasure ){ 
# 1573 ""
extern char uninline ();
uninline ( _au1_fn ) ;
imeasure += 3 ;
}
else if ((_au1_fn && debug_opt )&& (_au1_f -> _fct_f_inline == 77 )){ 
# 1578 ""
extern char expand_itor ();
expand_itor ( _au1_f -> _fct_memof ) ;
}
else 
# 1582 ""
imeasure += 3 ;
}
;

# 1584 ""
extern char uninline (_au0_fn )Pname _au0_fn ;
{ 
# 1586 ""
Pfct _au1_f ;

# 1589 ""
Pstmt _au1_s ;

# 1586 ""
_au1_f = (((struct fct *)_au0_fn -> _expr__O4.__C4_tp ));
if (warning_opt ){ 
# 1609 ""
struct ea _au0__V21 ;

# 1587 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n too complex for inlining", (struct ea *)( ( (((struct ea *)(& _au0__V21 ))-> _ea__O1.__C1_p = ((char *)_au0_fn )),
# 1587 ""
((((struct ea *)(& _au0__V21 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} _au1_f -> _fct_f_imeasure = 0 ;
_au1_s = _au1_f -> _fct_body -> _stmt_s ;
while (_au1_s ){ 
# 1591 ""
if (_au1_s -> _node_base == 72 ){ 
# 1592 ""
Pexpr _au3_e ;

# 1592 ""
_au3_e = _au1_s -> _stmt__O10.__C10_e ;
if (_au3_e )
# 1594 ""
switch (_au3_e -> _node_base ){ 
# 1595 ""
case 71 : 
# 1596 ""
case 147 : 
# 1597 ""
{ Pstmt _au5_ss ;

# 1598 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1597 ""
_au5_ss = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1597 ""
((unsigned char )72 ), no_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au3_e -> _expr__O6.__C6_e2 ), ((_au0__Xthis__ctor_estmt )))
# 1597 ""
) ) ;
_au1_s -> _stmt__O10.__C10_e = _au3_e -> _expr__O5.__C5_e1 ;
_au5_ss -> _stmt_s_list = _au1_s -> _stmt_s_list ;
_au1_s -> _stmt_s_list = _au5_ss ;
_expr__dtor ( _au3_e , 1) ;
continue ;
}
}
}
_au1_s = _au1_s -> _stmt_s_list ;
}
_name_dcl_print ( _au0_fn , (unsigned char )0 ) ;
}
;

# 1610 ""
char temp_in_cond (_au0_ee , _au0_ss , _au0_tbl )Pexpr _au0_ee ;

# 1610 ""
Pstmt _au0_ss ;

# 1610 ""
Ptable _au0_tbl ;
{ 
# 1613 ""
Ptype _au1_ct ;
Pname _au1_n ;

# 1616 ""
Pname _au1_tmp ;

# 1619 ""
Pexpr _au1_v ;

# 1623 ""
Pexpr _au1_c ;

# 1627 ""
Pexpr _au1_ex ;
Pstmt _au1_sx ;

# 1629 ""
struct cast *_au0__Xthis__ctor_cast ;

# 1612 ""
while ((_au0_ee -> _node_base == 71 )|| (_au0_ee -> _node_base == 147 ))_au0_ee = _au0_ee -> _expr__O6.__C6_e2 ;
_au1_ct = _au0_ee -> _expr__O4.__C4_tp ;

# 1613 ""
_au1_n = (struct name *)_name__ctor ( (struct name *)0 , make_name ( (unsigned char )'Q' ) ) ;

# 1615 ""
_au1_n -> _expr__O4.__C4_tp = _au1_ct ;
_au1_tmp = _name_dcl ( _au1_n , _au0_tbl , (unsigned char )136 ) ;
_name__dtor ( _au1_n , 1) ;
_au1_tmp -> _name_n_scope = 108 ;
_au1_v = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )0 , (struct expr *)0 , (struct expr *)0 ) ;
(*_au1_v )= (*_au0_ee );
_au1_ct -> _node_permanent = 1 ;
_au1_v = (struct expr *)( (_au0__Xthis__ctor_cast = 0 ), ( ( (_au0__Xthis__ctor_cast = 0 ), (_au0__Xthis__ctor_cast = (struct cast *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_cast ),
# 1622 ""
(unsigned char )113 , _au1_v , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_cast -> _expr__O4.__C4_tp = (_au0__Xthis__ctor_cast -> _expr__O7.__C7_tp2 = _au1_ct )),
# 1622 ""
((_au0__Xthis__ctor_cast ))) ) ) ;
_au1_c = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au1_tmp , _au1_v ) ;
_au1_c -> _expr__O4.__C4_tp = _au1_ct ;
_au0_ee -> _node_base = 71 ;
_au0_ee -> _expr__O5.__C5_e1 = _au1_c ;
_au1_ex = 0 ;
for(_au1_sx = _au0_ss ;_au1_sx ;_au1_sx = _au1_sx -> _stmt_s_list ) { 
# 1629 ""
if (_au1_ex ){ 
# 1630 ""
_au1_ex = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char
# 1630 ""
)71 , _au1_ex , _au1_sx -> _stmt__O10.__C10_e ) ;
_au1_ex -> _expr__O4.__C4_tp = _au1_sx -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp ;
}
else 
# 1634 ""
_au1_ex = _au1_sx -> _stmt__O10.__C10_e ;
}
_au0_ee -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au1_ex , (struct expr *)_au1_tmp ) ;
_au0_ee -> _expr__O6.__C6_e2 -> _expr__O4.__C4_tp = _au1_ct ;
}
;

# 1639 ""
bit not_safe (_au0_e )Pexpr _au0_e ;
{ 
# 1641 ""
switch (_au0_e -> _node_base ){ 
# 1642 ""
default : 
# 1643 ""
return (unsigned char )1 ;
case 85 : 
# 1645 ""
{ Pname _au3_n ;

# 1645 ""
_au3_n = (((struct name *)_au0_e ));
if ((_au3_n -> _expr__O7.__C7_n_table != gtbl )&& (_au3_n -> _expr__O7.__C7_n_table -> _table_t_name == 0 )){ 
# 1647 ""
Pname _au4_cn ;

# 1647 ""
_au4_cn = _type_is_cl_obj ( _au3_n -> _expr__O4.__C4_tp ) ;
if (_au4_cn && ( (((struct classdef *)_au4_cn -> _expr__O4.__C4_tp ))-> _classdef_c_dtor ) )return (unsigned char )1 ;
}
}
case 150 : 
# 1652 ""
case 82 : 
# 1653 ""
case 84 : 
# 1654 ""
case 83 : 
# 1655 ""
case 81 : 
# 1656 ""
return (unsigned char )0 ;
# 1656 ""

# 1657 ""
case 46 : 
# 1658 ""
case 47 : 
# 1659 ""
case 112 : 
# 1660 ""
case 145 : 
# 1661 ""
return not_safe ( _au0_e -> _expr__O6.__C6_e2 ) ;
case 111 : 
# 1663 ""
{ int _au3_i ;

# 1663 ""
_au3_i = not_safe ( _au0_e -> _expr__O5.__C5_e1 ) ;
if (_au3_i )return (unsigned char )_au3_i ;
if (_au0_e -> _expr__O6.__C6_e2 )return not_safe ( _au0_e -> _expr__O6.__C6_e2 ) ;
return (unsigned char )0 ;
}
case 71 : 
# 1669 ""
case 54 : 
# 1670 ""
case 55 : 
# 1671 ""
case 50 : 
# 1672 ""
case 51 : 
# 1673 ""
case 53 : 
# 1674 ""
case 70 :
# 1674 ""

# 1675 ""
case 126 : 
# 1676 ""
case 127 : 
# 1677 ""
case 128 : 
# 1678 ""
case 129 : 
# 1679 ""
case 65 : 
# 1680 ""
case 52 : 
# 1681 ""
case 67 :
# 1681 ""

# 1682 ""
case 66 : 
# 1683 ""
case 58 : 
# 1684 ""
case 59 : 
# 1685 ""
case 60 : 
# 1686 ""
case 61 : 
# 1687 ""
case 62 : 
# 1688 ""
case 63 :
# 1688 ""

# 1689 ""
return (unsigned char )(not_safe ( _au0_e -> _expr__O5.__C5_e1 ) || not_safe ( _au0_e -> _expr__O6.__C6_e2 ) );
case 68 : 
# 1691 ""
return (unsigned char )((not_safe ( _au0_e -> _expr__O7.__C7_cond ) || not_safe ( _au0_e -> _expr__O5.__C5_e1 ) )|| not_safe (
# 1691 ""
_au0_e -> _expr__O6.__C6_e2 ) );
}
}
;

# 1694 ""
Pexpr curr_expr ;
Pstmt _stmt_simpl (_au0_this )
# 675 ""
struct stmt *_au0_this ;

# 1696 ""
{ 
# 1697 ""
if (_au0_this == 0 )errorFI_PC__ ( (int )'i' , (char *)"0->S::simpl()") ;
curr_expr = _au0_this -> _stmt__O10.__C10_e ;
switch (_au0_this -> _node_base ){ 
# 1700 ""
default : 
# 1701 ""
{ 
# 2053 ""
struct ea _au0__V22 ;

# 1701 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'i' , (char *)"S::simpl(%k)", (struct ea *)( ( (((struct ea *)(& _au0__V22 ))-> _ea__O1.__C1_i = ((long )_au0_this ->
# 1701 ""
_node_base )), ((((struct ea *)(& _au0__V22 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
case 1 : 
# 1703 ""
break ;
case 3 : 
# 1705 ""
if (break_del_list ){ 
# 1706 ""
Pstmt _au3_bs ;
Pstmt _au3_dl ;

# 1708 ""
struct pair *_au0__Xthis__ctor_pair ;

# 1706 ""
_au3_bs = (struct stmt *)_stmt__ctor ( (struct stmt *)0 , _au0_this -> _node_base , _au0_this -> _stmt_where , (struct stmt *)0 ) ;
_au3_dl = _stmt_copy ( break_del_list ) ;
_au0_this -> _node_base = 116 ;
_au0_this -> _stmt_s = (struct stmt *)( (_au0__Xthis__ctor_pair = 0 ), ( ( (_au0__Xthis__ctor_pair = 0 ), (_au0__Xthis__ctor_pair = (struct pair *)_stmt__ctor ( ((struct
# 1709 ""
stmt *)_au0__Xthis__ctor_pair ), (unsigned char )166 , _au0_this -> _stmt_where , _au3_dl ) )) , ( (_au0__Xthis__ctor_pair -> _stmt__O10.__C10_s2 = _au3_bs ), ((_au0__Xthis__ctor_pair )))
# 1709 ""
) ) ;
}
break ;
case 7 : 
# 1713 ""
if (continue_del_list ){ 
# 1714 ""
Pstmt _au3_bs ;
Pstmt _au3_dl ;

# 1716 ""
struct pair *_au0__Xthis__ctor_pair ;

# 1714 ""
_au3_bs = (struct stmt *)_stmt__ctor ( (struct stmt *)0 , _au0_this -> _node_base , _au0_this -> _stmt_where , (struct stmt *)0 ) ;
_au3_dl = _stmt_copy ( continue_del_list ) ;
_au0_this -> _node_base = 116 ;
_au0_this -> _stmt_s = (struct stmt *)( (_au0__Xthis__ctor_pair = 0 ), ( ( (_au0__Xthis__ctor_pair = 0 ), (_au0__Xthis__ctor_pair = (struct pair *)_stmt__ctor ( ((struct
# 1717 ""
stmt *)_au0__Xthis__ctor_pair ), (unsigned char )166 , _au0_this -> _stmt_where , _au3_dl ) )) , ( (_au0__Xthis__ctor_pair -> _stmt__O10.__C10_s2 = _au3_bs ), ((_au0__Xthis__ctor_pair )))
# 1717 ""
) ) ;
}
break ;
case 8 : 
# 1721 ""
_stmt_simpl ( _au0_this -> _stmt_s ) ;
break ;
case 72 : 
# 1724 ""
if (_au0_this -> _stmt__O10.__C10_e ){ 
# 1725 ""
if (_au0_this -> _stmt__O10.__C10_e -> _node_base == 111 )_au0_this -> _stmt__O10.__C10_e = _au0_this -> _stmt__O10.__C10_e -> _expr__O5.__C5_e1 ;
# 1725 ""

# 1726 ""
_expr_simpl ( _au0_this -> _stmt__O10.__C10_e ) ;
if (_au0_this -> _stmt__O10.__C10_e -> _node_base == 111 )_au0_this -> _stmt__O10.__C10_e = _au0_this -> _stmt__O10.__C10_e -> _expr__O5.__C5_e1 ;
}
break ;
case 28 : 
# 1731 ""
{ 
# 1732 ""
Pstmt _au3_sx ;
Pexpr _au3_ex ;

# 1735 ""
Pstmt _au3_dl ;
Pfct _au3_f ;

# 1739 ""
Pexpr _au3_tt ;

# 1740 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1732 ""
_au3_sx = _au0_this ;
_au3_ex = _au0_this -> _stmt__O10.__C10_e ;
no_of_returns ++ ;
_au3_dl = (del_list ? _stmt_copy ( del_list ) : (((struct stmt *)0 )));

# 1735 ""
_au3_f = (((struct fct *)curr_fct -> _expr__O4.__C4_tp ));

# 1737 ""
if (_au0_this -> _stmt__O10.__C10_e == 0 )_au0_this -> _stmt__O10.__C10_e = dummy ;
if ((_au0_this -> _stmt__O10.__C10_e == dummy )&& (curr_fct -> _name_n_oper == 161 ))_au0_this -> _stmt__O10.__C10_e = (struct expr *)_au3_f -> _fct_f_this ;
_au3_tt = _au0_this -> _stmt__O10.__C10_e ;
while (_au3_tt -> _node_base == 113 )
# 1741 ""
_au3_tt = _au3_tt -> _expr__O5.__C5_e1 ;
if (_au3_tt -> _node_base == 124 )
# 1743 ""
_au0_this -> _stmt__O10.__C10_e = _au3_tt ;
if (_au0_this -> _stmt__O10.__C10_e -> _node_base == 124 ){ 
# 1745 ""
extern Pbase mptr_type ;
extern Ptype Pvptr_type ;
extern Pexpr mptr_assign ();
Ptable _au4_ftbl ;
Pname _au4_temp ;

# 1748 ""
_au4_ftbl = (((struct fct *)curr_fct -> _expr__O4.__C4_tp ))-> _fct_body -> _stmt_memtbl ;
_au4_temp = make_tmp ( 'A' , (struct type *)mptr_type , _au4_ftbl ) ;
_au0_this -> _stmt__O10.__C10_e = mptr_assign ( (struct expr *)_au4_temp , _au0_this -> _stmt__O10.__C10_e ) ;
_au0_this -> _stmt__O10.__C10_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au0_this -> _stmt__O10.__C10_e , (struct expr *)_au4_temp ) ;
# 1751 ""

# 1752 ""
_au0_this -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp = (struct type *)mptr_type ;
}
if (_au3_f -> _fct_f_result ){ 
# 1755 ""
if (_au0_this -> _stmt__O10.__C10_e -> _node_base == 147 )_au0_this -> _stmt__O10.__C10_e = replace_temp ( _au0_this -> _stmt__O10.__C10_e , (struct expr *)_au3_f ->
# 1755 ""
_fct_f_result ) ;
_expr_simpl ( _au0_this -> _stmt__O10.__C10_e ) ;
{ Pstmt _au4_cs ;

# 1758 ""
struct pair *_au0__Xthis__ctor_pair ;

# 1758 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1757 ""
_au4_cs = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1757 ""
((unsigned char )72 ), _au0_this -> _stmt_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au0_this -> _stmt__O10.__C10_e ),
# 1757 ""
((_au0__Xthis__ctor_estmt ))) ) ) ;
if (_au3_dl )_au4_cs = (struct stmt *)( (_au0__Xthis__ctor_pair = 0 ), ( ( (_au0__Xthis__ctor_pair = 0 ), (_au0__Xthis__ctor_pair = (struct pair *)_stmt__ctor ( ((struct
# 1758 ""
stmt *)_au0__Xthis__ctor_pair ), (unsigned char )166 , _au0_this -> _stmt_where , _au4_cs ) )) , ( (_au0__Xthis__ctor_pair -> _stmt__O10.__C10_s2 = _au3_dl ), ((_au0__Xthis__ctor_pair )))
# 1758 ""
) ) ;
_au0_this -> _node_base = 166 ;
_au0_this -> _stmt_s = _au4_cs ;
_au0_this -> _stmt__O10.__C10_s2 = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct
# 1761 ""
stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )28 ), _au0_this -> _stmt_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = ((struct
# 1761 ""
expr *)0 )), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}
}
else 
# 1763 ""
{ 
# 1764 ""
_expr_simpl ( _au0_this -> _stmt__O10.__C10_e ) ;
if (_au3_dl ){ 
# 1766 ""
if ((_au0_this -> _stmt__O10.__C10_e != dummy )&& not_safe ( _au0_this -> _stmt__O10.__C10_e ) ){ 
# 1767 ""
Ptable _au6_ftbl ;
Pname _au6_r ;

# 1779 ""
Pexpr _au6_as ;

# 1781 ""
Pstmt _au6_cs ;

# 1782 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1782 ""
struct pair *_au0__Xthis__ctor_pair ;

# 1767 ""
_au6_ftbl = (((struct fct *)curr_fct -> _expr__O4.__C4_tp ))-> _fct_body -> _stmt_memtbl ;
_au6_r = _table_look ( _au6_ftbl , "_result", (unsigned char )0 ) ;
if (_au6_r == 0 ){ 
# 1770 ""
_au6_r = (struct name *)_name__ctor ( (struct name *)0 , "_result") ;
_au6_r -> _expr__O4.__C4_tp = _au0_this -> _stmt__O9.__C9_ret_tp ;
{ Pname _au7_rn ;

# 1772 ""
_au7_rn = _name_dcl ( _au6_r , _au6_ftbl , (unsigned char )136 ) ;
_au7_rn -> _name_n_scope = 108 ;
_au7_rn -> _name_where = no_where ;
_name_assign ( _au7_rn ) ;
_name__dtor ( _au6_r , 1) ;
_au6_r = _au7_rn ;
}
}

# 1779 ""
_au6_as = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au6_r , _au0_this -> _stmt__O10.__C10_e ) ;
_au6_as -> _expr__O4.__C4_tp = _au0_this -> _stmt__O9.__C9_ret_tp ;
_au6_cs = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1781 ""
((unsigned char )72 ), _au0_this -> _stmt_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au6_as ), ((_au0__Xthis__ctor_estmt )))
# 1781 ""
) ) ;
_au6_cs = (struct stmt *)( (_au0__Xthis__ctor_pair = 0 ), ( ( (_au0__Xthis__ctor_pair = 0 ), (_au0__Xthis__ctor_pair = (struct pair *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_pair ),
# 1782 ""
(unsigned char )166 , _au0_this -> _stmt_where , _au6_cs ) )) , ( (_au0__Xthis__ctor_pair -> _stmt__O10.__C10_s2 = _au3_dl ), ((_au0__Xthis__ctor_pair ))) )
# 1782 ""
) ;
_au0_this -> _node_base = 166 ;
_au0_this -> _stmt_s = _au6_cs ;
_au0_this -> _stmt__O10.__C10_s2 = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct
# 1785 ""
stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )28 ), _au0_this -> _stmt_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = ((struct
# 1785 ""
expr *)_au6_r )), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}
else { 
# 1788 ""
_au0_this -> _node_base = 166 ;
_au0_this -> _stmt_s = _au3_dl ;
_au0_this -> _stmt__O10.__C10_s2 = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct
# 1790 ""
stmt *)_au0__Xthis__ctor_estmt ), ((unsigned char )28 ), _au0_this -> _stmt_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au0_this ->
# 1790 ""
_stmt__O10.__C10_e ), ((_au0__Xthis__ctor_estmt ))) ) ) ;
}
_au0_this -> _stmt__O10.__C10_s2 -> _stmt__O9.__C9_ret_tp = _au0_this -> _stmt__O9.__C9_ret_tp ;
}
}
break ;
}
case 39 : 
# 1798 ""
case 10 : 
# 1799 ""
_expr_simpl ( _au0_this -> _stmt__O10.__C10_e ) ;
{ Pstmt _au3_obl ;
Pstmt _au3_ocl ;

# 1800 ""
_au3_obl = break_del_list ;
_au3_ocl = continue_del_list ;
break_del_list = 0 ;
continue_del_list = 0 ;
_stmt_simpl ( _au0_this -> _stmt_s ) ;
break_del_list = _au3_obl ;
continue_del_list = _au3_ocl ;
}
break ;
case 33 : 
# 1810 ""
_expr_simpl ( _au0_this -> _stmt__O10.__C10_e ) ;
{ Pstmt _au3_obl ;

# 1811 ""
_au3_obl = break_del_list ;
break_del_list = 0 ;
_stmt_simpl ( _au0_this -> _stmt_s ) ;
break_del_list = _au3_obl ;
}
switch (_au0_this -> _stmt_s -> _node_base ){ 
# 1817 ""
case 8 : 
# 1818 ""
case 115 : 
# 1819 ""
case 4 : 
# 1820 ""
break ;
case 116 : 
# 1822 ""
if (_au0_this -> _stmt_s -> _stmt_s )
# 1823 ""
switch (_au0_this -> _stmt_s -> _stmt_s -> _node_base ){ 
# 1824 ""
case 3 : 
# 1825 ""
case 4 :
# 1825 ""

# 1826 ""
case 115 : 
# 1827 ""
case 8 : 
# 1828 ""
break ;
default : 
# 1830 ""
goto df ;
}
break ;
default : 
# 1834 ""
df :
# 1835 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _stmt_s -> _stmt_where , (char *)"S orIdE not reached: (case label missing?)", (struct ea *)ea0 , (struct ea *)ea0 , (struct
# 1835 ""
ea *)ea0 , (struct ea *)ea0 ) ;
}
break ;
case 4 : 
# 1839 ""
_expr_simpl ( _au0_this -> _stmt__O10.__C10_e ) ;
_stmt_simpl ( _au0_this -> _stmt_s ) ;
break ;
case 115 : 
# 1843 ""
if (del_list )errorFI_PC__ ( (int )'s' , (char *)"label in blockW destructors") ;
_stmt_simpl ( _au0_this -> _stmt_s ) ;
break ;
case 19 : 
# 1847 ""
{ 
# 1848 ""
Pname _au3_n ;

# 1848 ""
_au3_n = _table_look ( scope , _au0_this -> _stmt__O9.__C9_d -> _expr__O5.__C5_string , (unsigned char )115 ) ;
if (_au3_n == 0 ){ 
# 2053 ""
struct ea _au0__V23 ;

# 1849 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'i' , & _au0_this -> _stmt_where , (char *)"label%n missing", (struct ea *)( ( (((struct ea *)(& _au0__V23 ))->
# 1849 ""
_ea__O1.__C1_p = ((char *)_au0_this -> _stmt__O9.__C9_d )), ((((struct ea *)(& _au0__V23 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct
# 1849 ""
ea *)ea0 ) ;
} if ((_au3_n -> _name__O8.__C8_n_realscope != scope )&& _au3_n -> _name_n_assigned_to ){ 
# 1851 ""
Ptable _au4_r ;

# 1851 ""
_au4_r = 0 ;
{ Ptable _au4_q ;

# 1852 ""
_au4_q = _au3_n -> _name__O8.__C8_n_realscope ;

# 1852 ""
for(;_au4_q != gtbl ;_au4_q = _au4_q -> _table_next ) { 
# 1853 ""
{ Ptable _au5_p ;

# 1853 ""
_au5_p = scope ;

# 1853 ""
for(;_au5_p != gtbl ;_au5_p = _au5_p -> _table_next ) { 
# 1854 ""
if (_au5_p == _au4_q ){ 
# 1855 ""
_au4_r = _au5_p ;
goto xyzzy ;
}
}
}
}

# 1860 ""
xyzzy :if (_au4_r == 0 )errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'i' , & _au0_this -> _stmt_where , (char *)"finding root of subtree", (struct ea *)ea0 , (struct ea *)ea0 ,
# 1860 ""
(struct ea *)ea0 , (struct ea *)ea0 ) ;
{ Ptable _au4_p ;

# 1861 ""
_au4_p = _au3_n -> _name__O8.__C8_n_realscope ;

# 1861 ""
for(;_au4_p != _au4_r ;_au4_p = _au4_p -> _table_next ) 
# 1862 ""
if (_au4_p -> _table_init_stat == 2 ){ 
# 1863 ""
{ 
# 2053 ""
struct ea _au0__V24 ;

# 1863 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au0_this -> _stmt_where , (char *)"goto%n pastDWIr", (struct ea *)( ( (((struct ea *)(& _au0__V24 ))-> _ea__O1.__C1_p = ((char
# 1863 ""
*)_au0_this -> _stmt__O9.__C9_d )), ((((struct ea *)(& _au0__V24 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
# 1863 ""

# 1864 ""
goto plugh ;
} }
else if (_au4_p -> _table_init_stat == 0 ){ 
# 1867 ""
int _au5_i ;
{ Pname _au5_nn ;

# 1868 ""
_au5_nn = _table_get_mem ( _au4_p , _au5_i = 1 ) ;

# 1868 ""
for(;_au5_nn ;_au5_nn = _table_get_mem ( _au4_p , ++ _au5_i ) ) 
# 1869 ""
if (_au5_nn -> _expr__O6.__C6_n_initializer || _au5_nn -> _name_n_evaluated ){ 
# 1870 ""
{ 
# 2053 ""
struct ea _au0__V25 ;
# 2053 ""
struct ea _au0__V26 ;

# 1870 ""
errorFPCloc__PC_RCea__RCea__RCea__RCea___ ( & _au5_nn -> _name_where , (char *)"goto%n pastId%n", (struct ea *)( ( (((struct ea *)(& _au0__V25 ))-> _ea__O1.__C1_p = ((char
# 1870 ""
*)_au0_this -> _stmt__O9.__C9_d )), ((((struct ea *)(& _au0__V25 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V26 ))-> _ea__O1.__C1_p =
# 1870 ""
((char *)_au5_nn )), ((((struct ea *)(& _au0__V26 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
goto plugh ;
} }
}
}

# 1874 ""
plugh :
# 1875 ""
{ 
# 1876 ""
Pstmt _au5_dd ;

# 1876 ""
Pstmt _au5_ddt ;

# 1876 ""
_au5_dd = 0 ;

# 1876 ""
_au5_ddt = 0 ;
{ Ptable _au5_p ;

# 1877 ""
_au5_p = scope ;

# 1877 ""
for(;_au5_p != _au4_r ;_au5_p = _au5_p -> _table_next ) { 
# 1878 ""
int _au6_i ;
{ Pname _au6_n ;

# 1879 ""
_au6_n = _table_get_mem ( _au5_p , _au6_i = 1 ) ;

# 1879 ""
for(;_au6_n ;_au6_n = _table_get_mem ( _au5_p , ++ _au6_i ) ) { 
# 1880 ""
Pname _au7_cln ;
if (_au6_n -> _expr__O4.__C4_tp == 0 )continue ;
if (_au7_cln = _type_is_cl_obj ( _au6_n -> _expr__O4.__C4_tp ) ){ 
# 1883 ""
Pclass _au8_cl ;
Pname _au8_d ;

# 1883 ""
_au8_cl = (((struct classdef *)_au7_cln -> _expr__O4.__C4_tp ));
_au8_d = ( _au8_cl -> _classdef_c_dtor ) ;
if (_au8_d ){ 
# 1886 ""
Pexpr _au9_dl ;
Pstmt _au9_dls ;

# 1888 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1886 ""
_au9_dl = call_dtor ( (struct expr *)_au6_n , (struct expr *)_au8_d , (struct expr *)0 , 45 , one ) ;
_au9_dls = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1887 ""
((unsigned char )72 ), _au6_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au9_dl ), ((_au0__Xthis__ctor_estmt )))
# 1887 ""
) ) ;
if (_au5_dd )
# 1889 ""
_au5_ddt -> _stmt_s_list = _au9_dls ;
else 
# 1891 ""
_au5_dd = _au9_dls ;
_au5_ddt = _au9_dls ;
}
}
else if (cl_obj_vec ){ 
# 1896 ""
Pclass _au8_cl ;
Pname _au8_d ;

# 1896 ""
_au8_cl = (((struct classdef *)cl_obj_vec -> _expr__O4.__C4_tp ));
_au8_d = ( _au8_cl -> _classdef_c_dtor ) ;
if (_au8_d ){ 
# 1899 ""
Pfct _au9_f ;
int _au9_i ;

# 1899 ""
_au9_f = (((struct fct *)_au8_d -> _expr__O4.__C4_tp ));
_au9_i = 0 ;
{ Pname _au9_nn ;

# 1901 ""
_au9_nn = _au9_f -> _fct_f_args -> _name_n_list ;

# 1901 ""
for(;_au9_nn && _au9_nn -> _name_n_list ;_au9_nn = _au9_nn -> _name_n_list ) _au9_i ++ ;
{ Pexpr _au9_a ;
Pstmt _au9_dls ;

# 1904 ""
struct ival *_au0__Xthis__ctor_ival ;

# 1904 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1902 ""
_au9_a = cdvec ( vec_del_fct , (struct expr *)_au6_n , _au8_cl , _au8_d , (int )0 , (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), (
# 1902 ""
( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct
# 1902 ""
expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long )_au9_i )), ((_au0__Xthis__ctor_ival ))) ) ) ) ;
_au9_dls = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1903 ""
((unsigned char )72 ), _au6_n -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au9_a ), ((_au0__Xthis__ctor_estmt )))
# 1903 ""
) ) ;
if (_au5_dd )
# 1905 ""
_au5_ddt -> _stmt_s_list = _au9_dls ;
else 
# 1907 ""
_au5_dd = _au9_dls ;
_au5_ddt = _au9_dls ;
}
}
}
}
}
}
}

# 1913 ""
if (_au5_dd ){ 
# 1914 ""
_stmt_simpl ( _au5_dd ) ;
{ Pstmt _au6_bs ;

# 1915 ""
_au6_bs = (struct stmt *)_stmt__ctor ( (struct stmt *)0 , _au0_this -> _node_base , _au0_this -> _stmt_where , (struct stmt *)0 ) ;
(*_au6_bs )= (*_au0_this );
_au0_this -> _node_base = 166 ;
_au0_this -> _stmt_s = _au5_dd ;
_au0_this -> _stmt__O10.__C10_s2 = _au6_bs ;
}
}
}
}
}
}
}
}

# 1924 ""
break ;
case 20 : 
# 1926 ""
_expr_simpl ( _au0_this -> _stmt__O10.__C10_e ) ;
_stmt_simpl ( _au0_this -> _stmt_s ) ;
if (_au0_this -> _stmt__O11.__C11_else_stmt )_stmt_simpl ( _au0_this -> _stmt__O11.__C11_else_stmt ) ;
break ;
case 16 : 
# 1931 ""
if (_au0_this -> _stmt__O11.__C11_for_init )_stmt_simpl ( _au0_this -> _stmt__O11.__C11_for_init ) ;
if (_au0_this -> _stmt__O10.__C10_e ){ 
# 1933 ""
curr_expr = _au0_this -> _stmt__O10.__C10_e ;
_expr_simpl ( _au0_this -> _stmt__O10.__C10_e ) ;
}
if (_au0_this -> _stmt__O9.__C9_e2 ){ 
# 1937 ""
curr_expr = _au0_this -> _stmt__O9.__C9_e2 ;
_expr_simpl ( _au0_this -> _stmt__O9.__C9_e2 ) ;
if (_au0_this -> _stmt__O9.__C9_e2 -> _node_base == 168 )
# 1940 ""
if (_au0_this -> _stmt__O9.__C9_e2 -> _expr__O5.__C5_e1 == 0 ){ 
# 2053 ""
struct ea _au0__V27 ;

# 1940 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'s' , (char *)"cannot expand inline void%n called in forE", (struct ea *)( ( (((struct ea *)(& _au0__V27 ))-> _ea__O1.__C1_p = ((char *)_au0_this ->
# 1940 ""
_stmt__O9.__C9_e2 -> _expr__O7.__C7_il -> _iline_fct_name )), ((((struct ea *)(& _au0__V27 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
# 1940 ""
;
} }
{ Pstmt _au3_obl ;
Pstmt _au3_ocl ;

# 1942 ""
_au3_obl = break_del_list ;
_au3_ocl = continue_del_list ;
break_del_list = 0 ;
continue_del_list = 0 ;
_stmt_simpl ( _au0_this -> _stmt_s ) ;
break_del_list = _au3_obl ;
continue_del_list = _au3_ocl ;
}
break ;
case 116 : 
# 1952 ""
_block_simpl ( ((struct block *)_au0_this )) ;
break ;
case 166 : 
# 1955 ""
break ;
} }
if ((_au0_this -> _node_base != 116 )&& _au0_this -> _stmt_memtbl ){ 
# 1958 ""
Pstmt _au2_t1 ;
Pstmt _au2_tpx ;
Pstmt _au2_ss ;
Pname _au2_cln ;
int _au2_i ;
Pname _au2_tn ;

# 1958 ""
_au2_t1 = (_au0_this -> _stmt_s_list ? _stmt_simpl ( _au0_this -> _stmt_s_list ) : (((struct stmt *)0 )));
_au2_tpx = (_au2_t1 ? _au2_t1 : _au0_this );
_au2_ss = 0 ;

# 1963 ""
_au2_tn = _table_get_mem ( _au0_this -> _stmt_memtbl , _au2_i = 1 ) ;
for(;_au2_tn ;_au2_tn = _table_get_mem ( _au0_this -> _stmt_memtbl , ++ _au2_i ) ) { 
# 1965 ""
if (_au2_cln = _type_is_cl_obj ( _au2_tn -> _expr__O4.__C4_tp ) ){
# 1965 ""

# 1966 ""
Pname _au4_d ;

# 1966 ""
_au4_d = ( (((struct classdef *)_au2_cln -> _expr__O4.__C4_tp ))-> _classdef_c_dtor ) ;
if (_au4_d ){ 
# 1968 ""
Pexpr _au5_dl ;
Pstmt _au5_dls ;

# 1970 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1968 ""
_au5_dl = call_dtor ( (struct expr *)_au2_tn , (struct expr *)_au4_d , (struct expr *)0 , 45 , one ) ;
_au5_dls = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1969 ""
((unsigned char )72 ), _au2_tn -> _name_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = _au5_dl ), ((_au0__Xthis__ctor_estmt )))
# 1969 ""
) ) ;
_au5_dls -> _stmt_s_list = _au2_ss ;
_au2_ss = _au5_dls ;
}
}
}
if (_au2_ss ){ 
# 1976 ""
Pstmt _au3_t2 ;

# 1976 ""
_au3_t2 = _stmt_simpl ( _au2_ss ) ;
switch (_au0_this -> _node_base ){ 
# 1978 ""
case 20 : 
# 1979 ""
case 39 : 
# 1980 ""
case 10 : 
# 1981 ""
case 33 : 
# 1982 ""
temp_in_cond ( _au0_this -> _stmt__O10.__C10_e ,
# 1982 ""
_au2_ss , _au0_this -> _stmt_memtbl ) ;
break ;
case 166 : 
# 1985 ""
{ Pstmt _au5_ts ;

# 1985 ""
_au5_ts = _au0_this -> _stmt__O10.__C10_s2 ;
while (_au5_ts -> _node_base == 166 )_au5_ts = _au5_ts -> _stmt__O10.__C10_s2 ;
if (_au5_ts -> _node_base == 28 ){ 
# 1988 ""
_au0_this = _au5_ts ;
goto retu ;
}
goto def ;
}
case 28 : 
# 1994 ""
retu :
# 1995 ""
{ 
# 1996 ""
if (_au0_this -> _stmt__O10.__C10_e == 0 ){ 
# 1997 ""
Pstmt _au6_rs ;

# 1998 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 1997 ""
_au6_rs = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 1997 ""
((unsigned char )28 ), _au0_this -> _stmt_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = ((struct expr *)0 )),
# 1997 ""
((_au0__Xthis__ctor_estmt ))) ) ) ;
_au6_rs -> _stmt__O11.__C11_empty = _au0_this -> _stmt__O11.__C11_empty ;
_au6_rs -> _stmt__O9.__C9_ret_tp = _au0_this -> _stmt__O9.__C9_ret_tp ;
_au0_this -> _node_base = 166 ;
_au0_this -> _stmt_s = _au2_ss ;
_au0_this -> _stmt__O10.__C10_s2 = _au6_rs ;
return (_au2_t1 ? _au2_t1 : _au6_rs );
}
{ Pname _au5_cln ;

# 2005 ""
_au5_cln = _type_is_cl_obj ( _au0_this -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp ) ;
if ((_au5_cln == 0 )|| (_classdef_has_oper ( ((struct classdef *)_au5_cln -> _expr__O4.__C4_tp ), (unsigned char )70 ) == 0 ))
# 2007 ""
{ 
# 2008 ""
Pname _au6_rv ;

# 2008 ""
_au6_rv = (struct name *)_name__ctor ( (struct name *)0 , "_rresult") ;
_au6_rv -> _expr__O4.__C4_tp = _au0_this -> _stmt__O9.__C9_ret_tp ;
if (_au0_this -> _stmt_memtbl == 0 )_au0_this -> _stmt_memtbl = (struct table *)_table__ctor ( (struct table *)0 , (short )4 , (struct table *)0 , (struct
# 2010 ""
name *)0 ) ;
{ Pname _au6_n ;

# 2011 ""
_au6_n = _name_dcl ( _au6_rv , _au0_this -> _stmt_memtbl , (unsigned char )136 ) ;
_au6_n -> _name_where = no_where ;
_au6_n -> _name_n_scope = 108 ;
_au6_n -> _name_n_assigned_to = 1 ;
_name__dtor ( _au6_rv , 1) ;
{ Pstmt _au6_rs ;

# 2017 ""
struct estmt *_au0__Xthis__ctor_estmt ;

# 2016 ""
_au6_rs = (struct stmt *)( (_au0__Xthis__ctor_estmt = 0 ), ( ( (_au0__Xthis__ctor_estmt = 0 ), (_au0__Xthis__ctor_estmt = (struct estmt *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_estmt ),
# 2016 ""
((unsigned char )28 ), _au0_this -> _stmt_where , ((struct stmt *)0 )) )) , ( (_au0__Xthis__ctor_estmt -> _stmt__O10.__C10_e = ((struct expr *)_au6_n )),
# 2016 ""
((_au0__Xthis__ctor_estmt ))) ) ) ;
_au6_rs -> _stmt__O9.__C9_ret_tp = _au0_this -> _stmt__O9.__C9_ret_tp ;
_au0_this -> _node_base = 72 ;
_au0_this -> _stmt__O10.__C10_e = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , (struct expr *)_au6_n , _au0_this -> _stmt__O10.__C10_e ) ;
# 2019 ""

# 2020 ""
_au0_this -> _stmt__O10.__C10_e -> _expr__O4.__C4_tp = _au6_n -> _expr__O4.__C4_tp ;
{ Pstmt _au6_ps ;

# 2022 ""
struct pair *_au0__Xthis__ctor_pair ;

# 2021 ""
_au6_ps = (struct stmt *)( (_au0__Xthis__ctor_pair = 0 ), ( ( (_au0__Xthis__ctor_pair = 0 ), (_au0__Xthis__ctor_pair = (struct pair *)_stmt__ctor ( ((struct stmt *)_au0__Xthis__ctor_pair ),
# 2021 ""
(unsigned char )166 , _au0_this -> _stmt_where , _au2_ss ) )) , ( (_au0__Xthis__ctor_pair -> _stmt__O10.__C10_s2 = _au6_rs ), ((_au0__Xthis__ctor_pair ))) )
# 2021 ""
) ;
_au6_ps -> _stmt_s_list = _au0_this -> _stmt_s_list ;
_au0_this -> _stmt_s_list = _au6_ps ;
return (_au2_t1 ? _au2_t1 : _au6_rs );
}
}
}
}
}
}

# 2027 ""
case 16 : 
# 2028 ""
{ 
# 2053 ""
struct ea _au0__V28 ;

# 2053 ""
struct ea _au0__V29 ;

# 2028 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'s' , & _au0_this -> _stmt_where , (char *)"E in %kS needs temporary ofC%nW destructor", (struct ea *)( ( (((struct ea *)(& _au0__V28 ))->
# 2028 ""
_ea__O1.__C1_i = ((long )_au0_this -> _node_base )), ((((struct ea *)(& _au0__V28 ))))) ) , (struct ea *)( ( (((struct ea *)(&
# 2028 ""
_au0__V29 ))-> _ea__O1.__C1_p = ((char *)_au2_cln )), ((((struct ea *)(& _au0__V29 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
# 2028 ""

# 2029 ""
break ;
case 72 : 
# 2031 ""
if (_au2_t1 ){ 
# 2032 ""
{ Pstmt _au5_ttt ;

# 2032 ""
Pstmt _au5_tt ;

# 2032 ""
_au5_tt = _au0_this ;

# 2032 ""
for(;(_au5_ttt = _au5_tt -> _stmt_s_list )&& (_au5_ttt -> _node_base == 72 );_au5_tt = _au5_ttt ) 
# 2034 ""
;
_au3_t2 -> _stmt_s_list = _au5_ttt ;
_au5_tt -> _stmt_s_list = _au2_ss ;
return ((_au2_t1 != _au5_tt )? _au2_t1 : _au3_t2 );
}
}

# 2039 ""
default : 
# 2040 ""
def :
# 2041 ""
if (_au2_t1 ){ 
# 2042 ""
_au3_t2 -> _stmt_s_list = _au0_this -> _stmt_s_list ;
_au0_this -> _stmt_s_list = _au2_ss ;
return _au2_t1 ;
}
_au0_this -> _stmt_s_list = _au2_ss ;
return _au3_t2 ;
} }
}
return (_au2_t1 ? _au2_t1 : _au0_this );
}
return (_au0_this -> _stmt_s_list ? _stmt_simpl ( _au0_this -> _stmt_s_list ) : _au0_this );
}
;

# 2054 ""
Pstmt _stmt_copy (_au0_this )
# 675 ""
struct stmt *_au0_this ;

# 2055 ""
{ 
# 2056 ""
Pstmt _au1_ns ;

# 2056 ""
_au1_ns = (struct stmt *)_stmt__ctor ( (struct stmt *)0 , (unsigned char )0 , curloc , (struct stmt *)0 ) ;
(*_au1_ns )= (*_au0_this );
if (_au0_this -> _stmt_s )_au1_ns -> _stmt_s = _stmt_copy ( _au0_this -> _stmt_s ) ;
if (_au0_this -> _stmt_s_list )_au1_ns -> _stmt_s_list = _stmt_copy ( _au0_this -> _stmt_s_list ) ;
switch (_au0_this -> _node_base ){ 
# 2061 ""
case 166 : 
# 2062 ""
_au1_ns -> _stmt__O10.__C10_s2 = _stmt_copy ( _au0_this -> _stmt__O10.__C10_s2 ) ;
break ;
}
return _au1_ns ;
}
;

# 2067 ""
char _expr_simpl_new (_au0_this )
# 557 ""
struct expr *_au0_this ;

# 2068 ""
{ 
# 2069 ""
Pname _au1_cln ;
Pname _au1_ctor ;
int _au1_sz ;
Pexpr _au1_var_expr ;
Pexpr _au1_const_expr ;
Ptype _au1_tt ;
Pexpr _au1_arg ;
Pexpr _au1_szof ;
Pname _au1_nf ;
Pexpr _au1_init ;

# 2079 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2079 ""
struct ival *_au0__Xthis__ctor_ival ;

# 2071 ""
_au1_sz = 1 ;
_au1_var_expr = 0 ;
_au1_const_expr = 0 ;
_au1_tt = _au0_this -> _expr__O7.__C7_tp2 ;

# 2078 ""
_au1_init = _au0_this -> _expr__O5.__C5_e1 ;
if (_au1_init && _au1_init -> _node_base )_au1_init = 0 ;
if (_au1_cln = _type_is_cl_obj ( _au1_tt ) ){ 
# 2081 ""
Pclass _au2_cl ;
Pexpr _au2_p ;

# 2081 ""
_au2_cl = (((struct classdef *)_au1_cln -> _expr__O4.__C4_tp ));

# 2083 ""
_au1_ctor = ( _au2_cl -> _classdef_c_ctor ) ;
if ((_au0_this -> _expr__O6.__C6_e2 || (_au1_ctor == 0 ))|| (_au1_ctor -> _expr__O7.__C7_n_table != _au2_cl -> _classdef_memtbl ))
# 2087 ""
{ 
# 2088 ""
Pexpr _au3_ce ;

# 2092 ""
char *_au3_s ;
Pname _au3_n ;

# 2094 ""
struct call *_au0__Xthis__ctor_call ;

# 2094 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2088 ""
_au3_ce = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 2088 ""
((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au1_tt ), ((_au0__Xthis__ctor_texpr )))
# 2088 ""
) ) ;
(_type_tsizeof ( _au1_tt ) );
_au3_ce -> _expr__O4.__C4_tp = (struct type *)uint_type ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au3_ce , _au0_this -> _expr__O6.__C6_e2 ) ;
_au3_s = oper_name ( (unsigned char )23 ) ;

# 2092 ""
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , _au3_s ) ;

# 2094 ""
if (_au0_this -> _node_base == 184 )
# 2095 ""
_au2_p = (struct expr *)_table_look ( gtbl , _au3_s , (unsigned char )0 ) ;
else 
# 2097 ""
_au2_p = find_name ( _au3_n , _au2_cl , scope , 109 , curr_fct ) ;
_au2_p = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_call ),
# 2098 ""
(unsigned char )109 , _au2_p , _au0_this -> _expr__O6.__C6_e2 ) )) , ((_au0__Xthis__ctor_call ))) ) ;
(_expr_call_fct ( _au2_p , _au2_cl -> _classdef_memtbl ) );
}
else 
# 2102 ""
_au2_p = zero ;
if (_au1_ctor ){ 
# 2104 ""
Pexpr _au3_c ;
Ptype _au3_ttt ;

# 2104 ""
_au3_c = _au0_this -> _expr__O5.__C5_e1 ;
_au3_ttt = _au0_this -> _expr__O4.__C4_tp ;
_au3_c -> _expr__O5.__C5_e1 -> _expr__O5.__C5_e1 = _au2_p ;
_expr_simpl ( _au3_c ) ;
(*_au0_this )= (*_au3_c );
_au0_this -> _expr__O4.__C4_tp = _au3_ttt ;
_expr__dtor ( _au3_c , 1) ;
}
else { 
# 2113 ""
_au0_this -> _node_base = 113 ;
_au0_this -> _expr__O7.__C7_tp2 = _au0_this -> _expr__O4.__C4_tp ;
_au0_this -> _expr__O5.__C5_e1 = _au2_p ;
_au0_this -> _expr__O6.__C6_e2 = 0 ;
_expr_simpl ( _au0_this ) ;
}
return ;
}
if (cl_obj_vec ){ 
# 2122 ""
Pclass _au2_cl ;

# 2122 ""
_au2_cl = (((struct classdef *)cl_obj_vec -> _expr__O4.__C4_tp ));
_au1_ctor = _classdef_has_ictor ( _au2_cl ) ;
if (_au1_ctor == 0 ){ 
# 2125 ""
if (( _au2_cl -> _classdef_c_ctor ) ){ 
# 2199 ""
struct ea _au0__V30 ;

# 2125 ""
errorFPC_RCea__RCea__RCea__RCea___ ( (char *)"new %s[], no defaultK", (struct ea *)( ( (((struct ea *)(& _au0__V30 ))-> _ea__O1.__C1_p = ((char *)_au2_cl -> _classdef_string )), ((((struct
# 2125 ""
ea *)(& _au0__V30 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} cl_obj_vec = 0 ;
}
}
xxx :
# 2130 ""
switch (_au1_tt -> _node_base ){ 
# 2131 ""
case 97 : 
# 2132 ""
_au1_tt = (((struct basetype *)_au1_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ;
goto xxx ;
default : 
# 2135 ""
(_type_tsizeof ( _au1_tt ) );
_au1_szof = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 2136 ""
((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au1_tt ), ((_au0__Xthis__ctor_texpr )))
# 2136 ""
) ) ;
_au1_szof -> _expr__O4.__C4_tp = (struct type *)uint_type ;
break ;
case 110 : 
# 2140 ""
{ Pvec _au3_v ;

# 2140 ""
_au3_v = (((struct vec *)_au1_tt ));
if (_au3_v -> _vec_size )
# 2142 ""
_au1_sz *= _au3_v -> _vec_size ;
else if (_au3_v -> _vec_dim )
# 2144 ""
_au1_var_expr = _au3_v -> _vec_dim ;
else 
# 2146 ""
_au1_sz = 0 ;
_au1_tt = _au3_v -> _pvtyp_typ ;
goto xxx ;
}
}
if (cl_obj_vec ){ 
# 2152 ""
_au1_const_expr = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor (
# 2152 ""
((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 =
# 2152 ""
((long )_au1_sz )), ((_au0__Xthis__ctor_ival ))) ) ) ;
{ Pexpr _au2_noe ;

# 2153 ""
_au2_noe = (_au1_var_expr ? ((_au1_sz != 1 )? _expr__ctor ( (struct expr *)0 , (unsigned char )50 , _au1_const_expr , _au1_var_expr ) : _au1_var_expr ):
# 2153 ""
_au1_const_expr );
_au1_const_expr = _au1_szof ;
_au1_const_expr -> _expr__O4.__C4_tp = (struct type *)uint_type ;
_au0_this -> _node_base = 109 ;
_au1_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , (struct expr *)_au1_ctor , (struct expr *)0 ) ;
_expr_lval ( (struct expr *)_au1_ctor , (unsigned char )112 ) ;
_au1_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au1_const_expr , _au1_arg ) ;
_au1_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au2_noe , _au1_arg ) ;
_au1_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_this -> _expr__O6.__C6_e2 ? _au0_this -> _expr__O6.__C6_e2 : zero , _au1_arg )
# 2161 ""
;
_au0_this -> _node_base = 113 ;
_au0_this -> _expr__O7.__C7_tp2 = _au0_this -> _expr__O4.__C4_tp ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , (struct expr *)vec_new_fct , _au1_arg ) ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O7.__C7_fct_name = vec_new_fct ;
_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp = (((struct fct *)vec_new_fct -> _expr__O4.__C4_tp ))-> _fct_returns ;
_expr_simpl ( _au0_this ) ;
return ;
}
}

# 2170 ""
if (_au1_sz == 1 )
# 2171 ""
_au1_arg = (_au1_var_expr ? _expr__ctor ( (struct expr *)0 , (unsigned char )50 , _au1_szof , _au1_var_expr ) : _au1_szof );
# 2171 ""
else 
# 2172 ""
{ 
# 2173 ""
_au1_const_expr = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor (
# 2173 ""
((struct expr *)_au0__Xthis__ctor_ival ), (unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 =
# 2173 ""
((long )_au1_sz )), ((_au0__Xthis__ctor_ival ))) ) ) ;
_au1_const_expr -> _expr__O4.__C4_tp = (struct type *)uint_type ;
_au1_const_expr = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )50 , _au1_const_expr , _au1_szof ) ;
_au1_const_expr -> _expr__O4.__C4_tp = (struct type *)uint_type ;
_au1_arg = (_au1_var_expr ? _expr__ctor ( (struct expr *)0 , (unsigned char )50 , _au1_const_expr , _au1_var_expr ) : _au1_const_expr );
}
_au1_arg -> _expr__O4.__C4_tp = (struct type *)uint_type ;
_au0_this -> _node_base = 113 ;
_au0_this -> _expr__O7.__C7_tp2 = _au0_this -> _expr__O4.__C4_tp ;
_au1_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au1_arg , _au0_this -> _expr__O6.__C6_e2 ) ;
_au1_nf = _table_look ( gtbl , oper_name ( (unsigned char )23 ) , (unsigned char )0 ) ;
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , (struct expr *)_au1_nf , _au1_arg ) ;
(_expr_call_fct ( _au0_this -> _expr__O5.__C5_e1 , gtbl ) );
_expr_simpl ( _au0_this ) ;
if (_au1_init ){ 
# 2188 ""
Pexpr _au2_p ;
Pexpr _au2_ee ;

# 2188 ""
_au2_p = _au1_init -> _expr__O5.__C5_e1 ;
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )0 , (struct expr *)0 , (struct expr *)0 ) ;
(*_au2_ee )= (*_au0_this );
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )70 , _au2_p , _au2_ee ) ;
_au1_init -> _node_base = 70 ;
_au1_init -> _expr__O5.__C5_e1 = _expr_contents ( _au2_p ) ;
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )71 , _au2_ee , _au1_init ) ;
_au0_this -> _node_base = 71 ;
_au0_this -> _expr__O5.__C5_e1 = _au2_ee ;
_au0_this -> _expr__O6.__C6_e2 = _au2_p ;
}
}
;

# 2200 ""
char _expr_simpl_delete (_au0_this )
# 557 ""
struct expr *_au0_this ;

# 2201 ""
{ 
# 2202 ""
Ptype _au1_tt ;

# 2204 ""
Pname _au1_cln ;
Pname _au1_n ;
Pclass _au1_cl ;

# 2202 ""
for(_au1_tt = _au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;_au1_tt -> _node_base == 97 ;_au1_tt = (((struct basetype *)_au1_tt ))-> _basetype_b_name -> _expr__O4.__C4_tp ) ;
_au1_tt = (((struct ptr *)_au1_tt ))-> _pvtyp_typ ;
_au1_cln = _type_is_cl_obj ( _au1_tt ) ;

# 2204 ""
;

# 2204 ""
;

# 2207 ""
if (_au1_cln ){ 
# 2208 ""
_au1_cl = (((struct classdef *)_au1_cln -> _expr__O4.__C4_tp ));
if ((_au1_cl -> _type_defined & 01 )== 0 ){ 
# 2302 ""
struct ea _au0__V31 ;

# 2302 ""
struct ea _au0__V32 ;

# 2209 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"delete%t (%t not defined)", (struct ea *)( ( (((struct ea *)(& _au0__V31 ))-> _ea__O1.__C1_p = ((char *)_au1_cl )),
# 2209 ""
((((struct ea *)(& _au0__V31 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V32 ))-> _ea__O1.__C1_p = ((char *)_au1_cl )),
# 2209 ""
((((struct ea *)(& _au0__V32 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
else 
# 2212 ""
_au1_cl = 0 ;
if (_au1_cl && (_au1_n = ( _au1_cl -> _classdef_c_dtor ) )){ 
# 2214 ""
Pexpr _au2_r ;

# 2214 ""
_au2_r = _au0_this -> _expr__O5.__C5_e1 ;
if (_au1_n -> _name_n_scope != 25 )check_visibility ( _au1_n , (struct name *)0 , _au1_cl , cc -> _dcl_context_ftbl , cc -> _dcl_context_nof ) ;
if (_au0_this -> _expr__O6.__C6_e2 == 0 ){ 
# 2217 ""
Pexpr _au3_ee ;

# 2217 ""
_au3_ee = call_dtor ( _au2_r , (struct expr *)_au1_n , (_au0_this -> _node_base == 188 )? (((struct expr *)0 )): one , 44 , one ) ;
# 2217 ""

# 2218 ""
if ((((struct fct *)_au1_n -> _expr__O4.__C4_tp ))-> _fct_f_virtual ){ 
# 2219 ""
extern int nin ;
nin = 1 ;
if (_expr_not_simple ( _au2_r ) )errorFI_PC__ ( (int )'s' , (char *)"PE too complicated for delete") ;
nin = 0 ;
if (ansi_opt ){ 
# 2224 ""
_au3_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )147 , _au3_ee , zero ) ;
_au3_ee -> _expr__O4.__C4_tp = (struct type *)zero_type ;
}
_au3_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )68 , _au3_ee , zero ) ;
_au3_ee -> _expr__O4.__C4_tp = _au3_ee -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ;
_au3_ee -> _expr__O7.__C7_cond = _au2_r ;
}
if (_au0_this -> _node_base == 188 ){ 
# 2232 ""
char *_au4_s ;
Pexpr _au4_p ;

# 2234 ""
struct call *_au0__Xthis__ctor_call ;

# 2232 ""
_au4_s = oper_name ( (unsigned char )9 ) ;
_au4_p = (struct expr *)_table_look ( gtbl , _au4_s , (unsigned char )0 ) ;
_au0_this -> _expr__O6.__C6_e2 = (struct expr *)( (_au0__Xthis__ctor_call = 0 ), ( ( (_au0__Xthis__ctor_call = 0 ), (_au0__Xthis__ctor_call = (struct call *)_expr__ctor ( ((struct
# 2234 ""
expr *)_au0__Xthis__ctor_call ), (unsigned char )109 , _au4_p , _au0_this -> _expr__O5.__C5_e1 ) )) , ((_au0__Xthis__ctor_call ))) ) ;
_au0_this -> _node_base = 71 ;
_au0_this -> _expr__O5.__C5_e1 = _au3_ee ;
}
else { 
# 2239 ""
(*_au0_this )= (*_au3_ee );
_expr__dtor ( _au3_ee , 1) ;
}
_expr_simpl ( _au0_this ) ;
return ;
}
else { 
# 2246 ""
Pexpr _au3_sz ;

# 2248 ""
Pfct _au3_f ;
int _au3_i ;
Pname _au3_nn ;
Pexpr _au3_arg ;

# 2272 ""
Pexpr _au3_ee ;

# 2273 ""
struct ival *_au0__Xthis__ctor_ival ;

# 2273 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2246 ""
_au3_sz = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 2246 ""
((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = _au1_tt ), ((_au0__Xthis__ctor_texpr )))
# 2246 ""
) ) ;
(_type_tsizeof ( _au1_tt ) );
_au3_f = (((struct fct *)_au1_n -> _expr__O4.__C4_tp ));

# 2248 ""
_au3_i = 0 ;

# 2250 ""
for(_au3_nn = _au3_f -> _fct_f_args -> _name_n_list ;_au3_nn && _au3_nn -> _name_n_list ;_au3_nn = _au3_nn -> _name_n_list ) _au3_i ++ ;
_au3_arg = (struct expr *)( (_au0__Xthis__ctor_ival = 0 ), ( ( (_au0__Xthis__ctor_ival = 0 ), (_au0__Xthis__ctor_ival = (struct ival *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ival ),
# 2251 ""
(unsigned char )150 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ival -> _expr__O5.__C5_i1 = ((long )_au3_i )),
# 2251 ""
((_au0__Xthis__ctor_ival ))) ) ) ;
_au3_sz -> _expr__O4.__C4_tp = (struct type *)uint_type ;
_au3_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , one , _au3_arg ) ;
if ((((struct fct *)_au1_n -> _expr__O4.__C4_tp ))-> _fct_f_virtual ){ 
# 2255 ""
extern int nin ;

# 2259 ""
Pexpr _au4_a ;

# 2260 ""
struct ref *_au0__Xthis__ctor_ref ;

# 2260 ""
struct mdot *_au0__Xthis__ctor_mdot ;

# 2256 ""
nin = 1 ;
if (_expr_not_simple ( _au2_r ) )errorFI_PC__ ( (int )'s' , (char *)"PE too complicated for delete[]") ;
nin = 0 ;
_au4_a = (struct expr *)( (_au0__Xthis__ctor_ref = 0 ), ( ( (_au0__Xthis__ctor_ref = 0 ), (_au0__Xthis__ctor_ref = (struct ref *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_ref ),
# 2259 ""
((unsigned char )44 ), _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_ref -> _expr__O7.__C7_mem = ((struct expr *)_au1_n )),
# 2259 ""
((_au0__Xthis__ctor_ref ))) ) ) ;
_au4_a = _expr_address ( _au4_a ) ;
_au4_a = (struct expr *)( (_au0__Xthis__ctor_mdot = 0 ), ( ( (_au0__Xthis__ctor_mdot = 0 ), (_au0__Xthis__ctor_mdot = (struct mdot *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_mdot ),
# 2261 ""
(unsigned char )177 , (struct expr *)0 , (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_mdot -> _expr__O6.__C6_string2 = "f"), (
# 2261 ""
(_au0__Xthis__ctor_mdot -> _expr__O7.__C7_mem = _au4_a ), ((_au0__Xthis__ctor_mdot ))) ) ) ) ;
_au4_a -> _expr__O5.__C5_i1 = 9 ;
_au3_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au4_a , _au3_arg ) ;
}
else { 
# 2266 ""
_au3_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , (struct expr *)_au1_n , _au3_arg ) ;
# 2266 ""

# 2267 ""
_expr_lval ( (struct expr *)_au1_n , (unsigned char )112 ) ;
}
_au3_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au3_sz , _au3_arg ) ;
_au3_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_this -> _expr__O6.__C6_e2 , _au3_arg ) ;
_au3_arg = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_this -> _expr__O5.__C5_e1 , _au3_arg ) ;
_au3_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )146 , (struct expr *)vec_del_fct , _au3_arg ) ;
_au3_ee -> _expr__O7.__C7_fct_name = vec_del_fct ;
_au3_ee -> _expr__O4.__C4_tp = _au0_this -> _expr__O4.__C4_tp ;
(*_au0_this )= (*_au3_ee );
_expr_simpl ( _au0_this ) ;
return ;
}
}
else if (cl_obj_vec ){ 
# 2281 ""
error ( (char *)"delete array of arrays") ;
}
else { 
# 2284 ""
Pexpr _au2_ee ;
char *_au2_s ;

# 2284 ""
_au2_ee = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au0_this -> _expr__O5.__C5_e1 , (struct expr *)0 ) ;
_au2_s = oper_name ( (unsigned char )9 ) ;
if (_au1_cl && (_au0_this -> _node_base != 188 )){ 
# 2287 ""
Pname _au3_n ;

# 2287 ""
_au3_n = (struct name *)_name__ctor ( (struct name *)0 , _au2_s ) ;
_au0_this -> _expr__O5.__C5_e1 = find_name ( _au3_n , _au1_cl , scope , 109 , curr_fct ) ;
if ((_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp -> _node_base == 76 )|| ((((struct fct *)_au0_this -> _expr__O5.__C5_e1 -> _expr__O4.__C4_tp ))-> _fct_nargs == 2 )){ 
# 2290 ""
Pexpr _au4_ss ;

# 2291 ""
struct texpr *_au0__Xthis__ctor_texpr ;

# 2290 ""
_au4_ss = (struct expr *)( (_au0__Xthis__ctor_texpr = 0 ), ( ( (_au0__Xthis__ctor_texpr = 0 ), (_au0__Xthis__ctor_texpr = (struct texpr *)_expr__ctor ( ((struct expr *)_au0__Xthis__ctor_texpr ),
# 2290 ""
((unsigned char )30 ), ((struct expr *)0 ), (struct expr *)0 ) )) , ( (_au0__Xthis__ctor_texpr -> _expr__O7.__C7_tp2 = ((struct type *)_au1_cl )),
# 2290 ""
((_au0__Xthis__ctor_texpr ))) ) ) ;
_au4_ss -> _expr__O4.__C4_tp = (struct type *)uint_type ;
_au2_ee -> _expr__O6.__C6_e2 = (struct expr *)_expr__ctor ( (struct expr *)0 , (unsigned char )140 , _au4_ss , (struct expr *)0 ) ;
}
}
else 
# 2296 ""
_au0_this -> _expr__O5.__C5_e1 = (struct expr *)_table_look ( gtbl , _au2_s , (unsigned char )0 ) ;
_au0_this -> _node_base = 146 ;
_au0_this -> _expr__O6.__C6_e2 = _au2_ee ;
(_expr_call_fct ( _au0_this , scope ) );
}
_call_simpl ( ((struct call *)_au0_this )) ;
}
;

/* the end */
