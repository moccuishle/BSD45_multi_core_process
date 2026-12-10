# 1 ""

/* <<cfront 1.2.1 2/16/87>> */
char *_new(); char _delete(); char *_vec_new(); char _vec_delete();

# 1 ""
extern char _ctype [];
struct mallinfo {	/* sizeof mallinfo == 40 */

# 3 ""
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

# 14 ""
extern char *malloc ();
extern char free ();
extern char *realloc ();
extern int mallopt ();
extern struct mallinfo mallinfo ();
extern char *calloc ();

# 21 ""
extern char *strcpy ();
extern char *strncpy ();
extern char *strcat ();
extern char *strncat ();
extern char *strchr ();
extern char *strrchr ();
extern char *strpbrk ();
extern char *strtok ();
extern char *strdup ();

# 31 ""
extern int strcmp ();
extern int strncmp ();
extern int strlen ();
extern int strspn ();
extern int strcspn ();

# 37 ""
extern char *memccpy ();
extern char *memchr ();
extern char *memcpy ();
extern char *memset ();
extern int memcmp ();
struct _iobuf {	/* sizeof _iobuf == 16 */

# 43 ""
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

# 149 ""
struct loc {	/* sizeof loc == 4 */

# 150 ""
short _loc_file ;
short _loc_line ;
};
char _loc_put ();
char _loc_putline ();

# 155 ""
extern Loc curloc ;
extern int curr_file ;
union _C1 {	/* sizeof _C1 == 4 */

# 159 ""
char *__C1_p ;
long __C1_i ;
};
struct ea {	/* sizeof ea == 4 */
union _C1 _ea__O1 ;
};
	/* overload _ctor: */

# 163 ""

# 164 ""

# 166 ""
extern struct ea *ea0 ;

# 168 ""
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

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;
};

# 229 ""
extern Pclass Ebase ;

# 229 ""
extern Pclass Epriv ;
struct table {	/* sizeof table == 32 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 231 ""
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

# 246 ""
Pname _table_get_mem ();

# 248 ""
char _table_dcl_print ();
char _table_del ();

# 251 ""
extern bit Nold ;
extern bit vec_const ;

# 252 ""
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

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 265 ""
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

# 286 ""
bit _type_vec_type ();
Ptype _type_deref ();

# 289 ""
Pfct _type_memptr ();

# 291 ""
struct enumdef {	/* sizeof enumdef == 24 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 265 ""
bit _type_defined ;

# 292 ""
bit _enumdef_e_body ;
short _enumdef_no_of_enumerators ;
unsigned char _enumdef_strlen ;
char *_enumdef_string ;
Pname _enumdef_mem ;
Pbase _enumdef_e_type ;
};

# 299 ""
char _enumdef_print ();
char _enumdef_dcl_print ();
char _enumdef_dcl ();
char _enumdef_simpl ();

# 304 ""
struct velem {	/* sizeof velem == 8 */

# 305 ""
Pname _velem_n ;
int _velem_offset ;
};

# 308 ""
struct virt {	/* sizeof virt == 20 */

# 309 ""
Pvirt _virt_next ;
struct velem *_virt_virt_init ;
Pclass _virt_vclass ;
char *_virt_string ;
bit _virt_is_vbase ;
bit _virt_printed ;
};

# 317 ""
/* enum _E2 */

# 318 ""
struct classdef {	/* sizeof classdef == 92 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 265 ""
bit _type_defined ;

# 319 ""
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

# 349 ""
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

# 364 ""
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

# 380 ""
struct clist {	/* sizeof clist == 8 */

# 381 ""
Pclass _clist_cl ;
struct clist *_clist_next ;
};

# 385 ""
int _clist_onlist ();
char _clist_clear ();

# 388 ""
extern struct clist *vcllist ;
struct vl {	/* sizeof vl == 12 */

# 390 ""
struct vl *_vl_next ;
Pvirt _vl_vt ;
struct classdef *_vl_cl ;
};

# 396 ""
extern struct vl *vlist ;
extern int Nvis ;
extern int Noffset ;
extern Pexpr Nptr ;
extern Pexpr rptr ();
extern Pexpr vbase_args ();
Pexpr find ();
Pexpr find_name ();

# 405 ""
union _C3 {	/* sizeof _C3 == 4 */

# 423 ""
Ptype __C3_b_fieldtype ;
char *__C3_b_linkage ;
};
struct basetype {	/* sizeof basetype == 36 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 265 ""
bit _type_defined ;

# 406 ""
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

# 425 ""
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

# 437 ""
struct fct {	/* sizeof fct == 68 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 265 ""
bit _type_defined ;

# 438 ""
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

# 468 ""
char _fct_simpl ();
int _fct_ctor_simpl ();
Pstmt _fct_dtor_simpl ();
Pexpr _fct_expand ();
char _fct_sign ();

# 474 ""
struct name_list {	/* sizeof name_list == 8 */

# 475 ""
Pname _name_list_f ;
Plist _name_list_l ;
};

# 479 ""
struct gen {	/* sizeof gen == 8 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 265 ""
bit _type_defined ;

# 480 ""
Plist _gen_fct_list ;
};

# 482 ""
Pname _gen_add ();
Pname _gen_find ();
Pname _gen_match ();

# 486 ""
struct pvtyp {	/* sizeof pvtyp == 8 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 265 ""
bit _type_defined ;

# 487 ""
Ptype _pvtyp_typ ;
};

# 490 ""
struct vec {	/* sizeof vec == 16 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 265 ""
bit _type_defined ;

# 487 ""
Ptype _pvtyp_typ ;

# 491 ""
Pexpr _vec_dim ;
int _vec_size ;
};

# 494 ""
Ptype _vec_normalize ();

# 497 ""
struct ptr {	/* sizeof ptr == 16 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 265 ""
bit _type_defined ;

# 487 ""
Ptype _pvtyp_typ ;

# 498 ""
Pclass _ptr_memof ;
bit _ptr_rdo ;
};

# 501 ""
Ptype _ptr_normalize ();

# 503 ""

# 504 ""
extern bit vrp_equiv ;
extern Pexpr next_elem ();
extern char new_list ();
extern char list_check ();
extern Pexpr ref_init ();
extern Pexpr class_init ();
extern Pexpr check_cond ();

# 512 ""
union _C4 {	/* sizeof _C4 == 4 */

# 514 ""
Ptype __C4_tp ;
int __C4_syn_class ;
};
union _C5 {	/* sizeof _C5 == 4 */

# 518 ""
Pexpr __C5_e1 ;
long __C5_i1 ;
char *__C5_string ;
};
union _C6 {	/* sizeof _C6 == 4 */

# 523 ""
Pexpr __C6_e2 ;
int __C6_i2 ;
char *__C6_string2 ;
Pexpr __C6_n_initializer ;
};
union _C7 {	/* sizeof _C7 == 4 */

# 529 ""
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

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 516 ""
union _C4 _expr__O4 ;

# 521 ""
union _C5 _expr__O5 ;

# 527 ""
union _C6 _expr__O6 ;

# 537 ""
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

# 559 ""
struct texpr {	/* sizeof texpr == 20 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 516 ""
union _C4 _expr__O4 ;

# 521 ""
union _C5 _expr__O5 ;

# 527 ""
union _C6 _expr__O6 ;

# 537 ""
union _C7 _expr__O7 ;
};

# 562 ""
struct cast {	/* sizeof cast == 20 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 516 ""
union _C4 _expr__O4 ;

# 521 ""
union _C5 _expr__O5 ;

# 527 ""
union _C6 _expr__O6 ;

# 537 ""
union _C7 _expr__O7 ;
};

# 565 ""
struct ival {	/* sizeof ival == 20 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 516 ""
union _C4 _expr__O4 ;

# 521 ""
union _C5 _expr__O5 ;

# 527 ""
union _C6 _expr__O6 ;

# 537 ""
union _C7 _expr__O7 ;
};

# 568 ""
struct call {	/* sizeof call == 20 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 516 ""
union _C4 _expr__O4 ;

# 521 ""
union _C5 _expr__O5 ;

# 527 ""
union _C6 _expr__O6 ;

# 537 ""
union _C7 _expr__O7 ;
};

# 570 ""
char _call_simpl ();
Pexpr _call_expand ();

# 573 ""
struct qexpr {	/* sizeof qexpr == 20 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 516 ""
union _C4 _expr__O4 ;

# 521 ""
union _C5 _expr__O5 ;

# 527 ""
union _C6 _expr__O6 ;

# 537 ""
union _C7 _expr__O7 ;
};

# 576 ""
struct ref {	/* sizeof ref == 20 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 516 ""
union _C4 _expr__O4 ;

# 521 ""
union _C5 _expr__O5 ;

# 527 ""
union _C6 _expr__O6 ;

# 537 ""
union _C7 _expr__O7 ;
};

# 579 ""
struct mdot {	/* sizeof mdot == 20 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 516 ""
union _C4 _expr__O4 ;

# 521 ""
union _C5 _expr__O5 ;

# 527 ""
union _C6 _expr__O6 ;

# 537 ""
union _C7 _expr__O7 ;
};

# 582 ""
struct text_expr {	/* sizeof text_expr == 20 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 516 ""
union _C4 _expr__O4 ;

# 521 ""
union _C5 _expr__O5 ;

# 527 ""
union _C6 _expr__O6 ;

# 537 ""
union _C7 _expr__O7 ;
};

# 586 ""
char *vtbl_name ();
struct basecl {	/* sizeof basecl == 32 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 588 ""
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

# 599 ""
union _C8 {	/* sizeof _C8 == 4 */

# 619 ""
Pname __C8_n_qualifier ;
Ptable __C8_n_realscope ;
};
struct name {	/* sizeof name == 68 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 516 ""
union _C4 _expr__O4 ;

# 521 ""
union _C5 _expr__O5 ;

# 527 ""
union _C6 _expr__O6 ;

# 537 ""
union _C7 _expr__O7 ;

# 600 ""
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

# 621 ""
union _C8 _name__O8 ;
long _name_n_val ;
};
struct name *_name__ctor ();
char _name__dtor ();
Pname _name_normalize ();
Pname _name_tdef ();
Pname _name_tname ();
char _name_hide ();

# 630 ""
Pname _name_dcl ();
int _name_no_of_names ();

# 633 ""
char _name_assign ();

# 635 ""
char _name_check_oper ();
char _name_simpl ();
char _name_del ();
char _name_print ();
char _name_dcl_print ();
char _name_field_align ();
Pname _name_dofct ();

# 643 ""
extern int friend_in_class ;
union _C9 {	/* sizeof _C9 == 4 */

# 649 ""
Pname __C9_d ;
Pexpr __C9_e2 ;
Pstmt __C9_has_default ;
int __C9_case_value ;
Ptype __C9_ret_tp ;
};
union _C10 {	/* sizeof _C10 == 4 */

# 656 ""
Pexpr __C10_e ;
bit __C10_own_tbl ;
Pstmt __C10_s2 ;
};
union _C11 {	/* sizeof _C11 == 4 */

# 662 ""
Pstmt __C11_for_init ;
Pstmt __C11_else_stmt ;
Pstmt __C11_case_list ;
bit __C11_empty ;
};
struct stmt {	/* sizeof stmt == 32 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 645 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 654 ""
union _C9 _stmt__O9 ;

# 659 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 666 ""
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

# 677 ""
extern char *Neval ;
extern Ptable scope ;
extern Ptable expand_tbl ;
extern Pname expand_fn ;

# 682 ""
struct estmt {	/* sizeof estmt == 32 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 645 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 654 ""
union _C9 _stmt__O9 ;

# 659 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 666 ""
union _C11 _stmt__O11 ;
};

# 686 ""
struct ifstmt {	/* sizeof ifstmt == 32 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 645 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 654 ""
union _C9 _stmt__O9 ;

# 659 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 666 ""
union _C11 _stmt__O11 ;
};

# 691 ""
struct lstmt {	/* sizeof lstmt == 32 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 645 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 654 ""
union _C9 _stmt__O9 ;

# 659 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 666 ""
union _C11 _stmt__O11 ;
};

# 694 ""
struct forstmt {	/* sizeof forstmt == 32 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 645 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 654 ""
union _C9 _stmt__O9 ;

# 659 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 666 ""
union _C11 _stmt__O11 ;
};

# 698 ""
struct block {	/* sizeof block == 32 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 645 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 654 ""
union _C9 _stmt__O9 ;

# 659 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 666 ""
union _C11 _stmt__O11 ;
};

# 700 ""
char _block_dcl ();
Pstmt _block_simpl ();

# 703 ""
struct pair {	/* sizeof pair == 32 */

# 225 ""
TOK _node_base ;
TOK _node_n_key ;
bit _node_permanent ;

# 645 ""
Pstmt _stmt_s ;
Pstmt _stmt_s_list ;
Loc _stmt_where ;

# 654 ""
union _C9 _stmt__O9 ;

# 659 ""
union _C10 _stmt__O10 ;
Ptable _stmt_memtbl ;

# 666 ""
union _C11 _stmt__O11 ;
};

# 706 ""
struct nlist {	/* sizeof nlist == 8 */

# 707 ""
Pname _nlist_head ;
Pname _nlist_tail ;
};
struct nlist *_nlist__ctor ();

# 711 ""
char _nlist_add_list ();

# 713 ""
extern Pname name_unlist ();
struct slist {	/* sizeof slist == 8 */

# 715 ""
Pstmt _slist_head ;
Pstmt _slist_tail ;
};

# 720 ""
extern Pstmt stmt_unlist ();
struct elist {	/* sizeof elist == 8 */

# 722 ""
Pexpr _elist_head ;
Pexpr _elist_tail ;
};

# 727 ""
extern Pexpr expr_unlist ();
extern struct dcl_context *cc ;
struct dcl_context {	/* sizeof dcl_context == 24 */

# 730 ""
Pname _dcl_context_c_this ;
Ptype _dcl_context_tot ;
Pname _dcl_context_not ;
Pclass _dcl_context_cot ;
Ptable _dcl_context_ftbl ;
Pname _dcl_context_nof ;
};

# 739 ""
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

# 757 ""
Pname _ia_local ;
Pexpr _ia_arg ;
Ptype _ia_tp ;
};

# 761 ""
struct iline {	/* sizeof iline == 20 */

# 762 ""
Pname _iline_fct_name ;
Pin _iline_i_next ;
Ptable _iline_i_table ;
int _iline_i_slots ;
struct ia *_iline_i_args ;
};

# 768 ""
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

# 777 ""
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
char *prog_name = "<<AT&T C++ Translator 2.00 06/30/89>>";
char *src_file_name = 0 ;
char *line_format = "\n# %d \"%s\"\n";
Plist isf_list ;
Pstmt st_ilist ;
Pstmt st_dlist ;
Ptable sti_tbl ;
Ptable std_tbl ;
Plist stat_mem_list ;
int Nfile = 0 ;
int vtbl_opt = -1;
int debug_opt = 0 ;
int ansi_opt = 0 ;
int strict_opt = 0 ;
int warning_opt = 0 ;
extern int simpl_init ();
extern int typ_init ();
extern int syn_init ();
extern int lex_init ();
extern int error_init ();
static char *st_name ();
static Pname def_name ;
char run ()
# 827 ""
{ 
# 828 ""
Pname _au1_n ;
while (_au1_n = syn ( ) ){ 
# 830 ""
if (_au1_n == (((struct name *)1 )))continue ;
if (_au1_n -> _name_n_list )_au1_n -> _expr__O4.__C4_tp -> _node_permanent = 1 ;
{ Pname _au2_nx ;

# 832 ""
Pname _au2_nn ;

# 832 ""
_au2_nn = _au1_n ;

# 832 ""
for(;_au2_nn ;_au2_nn = _au2_nx ) { 
# 833 ""
Pname _au3_rr ;
_au2_nx = _au2_nn -> _name_n_list ;
_au2_nn -> _name_n_list = 0 ;
if ((((_au3_rr = _name_dcl ( _au2_nn , gtbl , (unsigned char )14 ) )== 0 )|| (_au2_nn -> _node_base == 0 ))|| error_count )
# 838 ""
continue
# 838 ""
;
_name_simpl ( _au2_nn ) ;
if (error_count )continue ;
if (_au2_nn -> _node_base == 123 )
# 842 ""
_name_dcl_print ( _au2_nn , (unsigned char )0 ) ;
else { 
# 844 ""
Ptype _au4_t ;

# 844 ""
_au4_t = _au2_nn -> _expr__O4.__C4_tp ;
llxx :
# 846 ""
switch (_au4_t -> _node_base ){ 
# 847 ""
case 97 : 
# 848 ""
_au4_t = (((struct basetype *)_au4_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 848 ""
goto llxx ;
case 6 : 
# 850 ""
if (vtbl_opt == 1 )_name_dcl_print ( _au1_n , (unsigned char )0 ) ;
break ;
case 13 : 
# 853 ""
_enumdef_dcl_print ( ((struct enumdef *)_au1_n -> _expr__O4.__C4_tp ), (struct name *)0 ) ;
break ;
case 108 : 
# 856 ""
if ((((((struct fct *)_au4_t ))-> _fct_body == 0 )|| ((debug_opt == 0 )&& (((struct fct *)_au4_t ))-> _fct_f_inline ))|| ((((struct fct *)_au4_t ))->
# 856 ""
_fct_f_imeasure && ((((struct fct *)_au4_t ))-> _fct_f_inline == 0 )))
# 858 ""
break ;
_name_dcl_print ( _au3_rr , (unsigned char )0 ) ;
break ;
default : 
# 862 ""
_name_dcl_print ( _au2_nn , (unsigned char )0 ) ;
}
}
if (error_count )continue ;
switch (_au2_nn -> _expr__O4.__C4_tp -> _node_base ){ 
# 867 ""
default : 
# 868 ""
{ Pexpr _au5_i ;

# 868 ""
_au5_i = _au2_nn -> _expr__O6.__C6_n_initializer ;
if (_au5_i && (_au5_i != (((struct expr *)1 )))){ 
# 870 ""
if (_au5_i && (_au5_i -> _node_permanent == 0 ))_expr_del ( _au5_i ) ;
_au2_nn -> _expr__O6.__C6_n_initializer = 0 ;
if (def_name == 0 )def_name = _au3_rr ;
}
break ;
}
case 108 : 
# 877 ""
{ 
# 878 ""
Pfct _au5_f ;

# 878 ""
_au5_f = (((struct fct *)_au2_nn -> _expr__O4.__C4_tp ));
if ((_au5_f -> _fct_body && (_au5_f -> _fct_f_inline == 0 ))&& (_au5_f -> _fct_f_imeasure == 0 ))
# 881 ""
{ 
# 882 ""
extern char delete_local ();
if (local_class = _au5_f -> _fct_local_class ){ 
# 884 ""
delete_local ( ) ;
local_class = 0 ;
}
if (_au5_f -> _fct_body && (_au5_f -> _fct_body -> _node_permanent == 0 ))_stmt_del ( (struct stmt *)_au5_f -> _fct_body ) ;
if (def_name == 0 )def_name = _au3_rr ;
}
break ;
}
case 6 : 
# 893 ""
{ Pclass _au5_cl ;

# 893 ""
_au5_cl = (((struct classdef *)_au2_nn -> _expr__O4.__C4_tp ));
{ Pname _au5_px ;

# 894 ""
Pname _au5_p ;

# 894 ""
_au5_p = _au5_cl -> _classdef_mem_list ;

# 894 ""
for(;_au5_p ;_au5_p = _au5_px ) { 
# 895 ""
_au5_px = _au5_p -> _name_n_list ;
if (_au5_p -> _expr__O4.__C4_tp )
# 897 ""
switch (_au5_p -> _expr__O4.__C4_tp -> _node_base ){ 
# 898 ""
case 108 : 
# 899 ""
{ Pfct _au8_f ;

# 899 ""
_au8_f = (((struct fct *)_au5_p -> _expr__O4.__C4_tp ));
if (_au8_f -> _fct_body ){ 
# 901 ""
if ((_au8_f -> _fct_f_inline == 0 )&& (_au8_f -> _fct_f_imeasure == 0 ))
# 902 ""
{ 
# 903 ""
extern char delete_local ();
if (local_class = _au8_f -> _fct_local_class ){ 
# 905 ""
delete_local ( ) ;
local_class = 0 ;
}
if (_au8_f -> _fct_body && (_au8_f -> _fct_body -> _node_permanent == 0 ))_stmt_del ( (struct stmt *)_au8_f -> _fct_body ) ;
_au8_f -> _fct_body = 0 ;
}
}
}
case 6 : 
# 914 ""
case 13 : 
# 915 ""
break ;
case 119 : 
# 917 ""
case 121 : 
# 918 ""
if (_au5_p && (_au5_p -> _node_permanent == 0 ))_name_del ( _au5_p ) ;
break ;
default : 
# 921 ""
_name__dtor ( _au5_p , 1) ;
}
else { 
# 924 ""
_name__dtor ( _au5_p , 1) ;
}
}
_au5_cl -> _classdef_mem_list = 0 ;
_au5_cl -> _node_permanent = 3 ;
break ;
}
}
}

# 932 ""
if (_au2_nn && (_au2_nn -> _node_permanent == 0 ))_name_del ( _au2_nn ) ;
}
lex_clear ( ) ;
}
}

# 936 ""
switch (no_of_undcl ){ 
# 937 ""
case 1 : { { 
# 1040 ""
struct ea _au0__V12 ;

# 937 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"undeclaredF%n called", (struct ea *)( ( (((struct ea *)(& _au0__V12 ))-> _ea__O1.__C1_p = ((char *)undcl )),
# 937 ""
((((struct ea *)(& _au0__V12 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

# 938 ""
case 0 : break ;
default : { { 
# 1040 ""
struct ea _au0__V13 ;

# 1040 ""
struct ea _au0__V14 ;

# 939 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%d undeclaredFs called; for example%n", (struct ea *)( ( (((struct ea *)(& _au0__V13 ))-> _ea__O1.__C1_i = ((long )no_of_undcl )),
# 939 ""
((((struct ea *)(& _au0__V13 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V14 ))-> _ea__O1.__C1_p = ((char *)undcl )),
# 939 ""
((((struct ea *)(& _au0__V14 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}

# 941 ""
switch (no_of_badcall ){ 
# 942 ""
case 1 : { { 
# 1040 ""
struct ea _au0__V15 ;

# 942 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%n declaredWoutAs calledWAs", (struct ea *)( ( (((struct ea *)(& _au0__V15 ))-> _ea__O1.__C1_p = ((char *)badcall )),
# 942 ""
((((struct ea *)(& _au0__V15 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }

# 943 ""
case 0 : break ;
default : { { 
# 1040 ""
struct ea _au0__V16 ;

# 1040 ""
struct ea _au0__V17 ;

# 944 ""
errorFI_PC_RCea__RCea__RCea__RCea___ ( (int )'w' , (char *)"%d Fs declaredWoutAs calledWAs; for example%n", (struct ea *)( ( (((struct ea *)(& _au0__V16 ))-> _ea__O1.__C1_i = ((long )no_of_badcall )),
# 944 ""
((((struct ea *)(& _au0__V16 ))))) ) , (struct ea *)( ( (((struct ea *)(& _au0__V17 ))-> _ea__O1.__C1_p = ((char *)badcall )),
# 944 ""
((((struct ea *)(& _au0__V17 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 ) ;
} }
}

# 946 ""
if (error_count )return ;
{ int _au1_i ;

# 947 ""
_au1_i = 1 ;
{ Pname _au1_m ;

# 948 ""
_au1_m = _table_get_mem ( gtbl , _au1_i ) ;

# 948 ""
for(;_au1_m ;_au1_m = _table_get_mem ( gtbl , ++ _au1_i ) ) { 
# 949 ""
if (((_au1_m -> _node_base == 123 )|| (_au1_m -> _name_n_sto == 14 ))||
# 949 ""
(_au1_m -> _name_n_stclass == 13 ))
# 951 ""
continue ;
{ Ptype _au2_t ;

# 952 ""
_au2_t = _au1_m -> _expr__O4.__C4_tp ;
if (_au2_t == 0 )continue ;
ll :
# 955 ""
switch (_au2_t -> _node_base ){ 
# 956 ""
case 97 : _au2_t = (((struct basetype *)_au2_t ))-> _basetype_b_name -> _expr__O4.__C4_tp ;

# 956 ""
goto ll ;
case 6 : 
# 958 ""
case 167 : 
# 959 ""
case 13 : 
# 960 ""
case 119 : 
# 961 ""
case 76 : 
# 962 ""
case 110 : continue ;
# 962 ""

# 963 ""
case 108 : 
# 964 ""
if ((((struct fct *)_au2_t ))-> _fct_f_inline || ((((struct fct *)_au2_t ))-> _fct_body == 0 ))continue ;
}
if ((((_au1_m -> _name_n_addr_taken == 0 )&& (_au1_m -> _name_n_used == 0 ))&& (_type_tconst ( _au1_m -> _expr__O4.__C4_tp ) == 0 ))&& (_au1_m -> _name_n_sto ==
# 966 ""
31 ))
# 970 ""
{ 
# 1040 ""
struct ea _au0__V18 ;

# 970 ""
errorFI_PCloc__PC_RCea__RCea__RCea__RCea___ ( (int )'w' , & _au1_m -> _name_where , (char *)"%n defined but not used", (struct ea *)( ( (((struct ea *)(& _au0__V18 ))->
# 970 ""
_ea__O1.__C1_p = ((char *)_au1_m )), ((((struct ea *)(& _au0__V18 ))))) ) , (struct ea *)ea0 , (struct ea *)ea0 , (struct ea *)ea0 )
# 970 ""
;
} }
}

# 972 ""
{ Pname _au1_ctor ;
Pname _au1_dtor ;

# 972 ""
_au1_ctor = 0 ;
_au1_dtor = 0 ;
-- curloc . _loc_line ;
if (st_ilist ){ 
# 976 ""
Pname _au2_n ;
Pfct _au2_f ;

# 982 ""
extern int ignore_const ;

# 983 ""
struct block *_au0__Xthis__ctor_block ;

# 976 ""
_au2_n = (struct name *)_name__ctor ( (struct name *)0 , st_name ( "__sti__") ) ;
_au2_f = (struct fct *)_fct__ctor ( (struct fct *)0 , (struct type *)void_type , (struct name *)0 , (unsigned char )1 ) ;
_au2_n -> _expr__O4.__C4_tp = (struct type *)_au2_f ;
_au2_f -> _fct_body = (struct block *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct block *)_stmt__ctor ( ((struct
# 979 ""
stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , st_ilist -> _stmt_where , st_ilist ) )) , ( (_au0__Xthis__ctor_block -> _stmt__O9.__C9_d = ((struct name *)0 )),
# 979 ""
((_au0__Xthis__ctor_block ))) ) ) ;
_au2_f -> _fct_body -> _stmt_memtbl = sti_tbl ;
_au2_n -> _name_n_sto = 14 ;
;
ignore_const ++ ;
set_linkage ( "C") ;
(_name_dcl ( _au2_n , gtbl , (unsigned char )14 ) );
set_linkage ( (char *)0 ) ;
ignore_const -- ;
_name_simpl ( _au2_n ) ;
_name_dcl_print ( _au2_n , (unsigned char )0 ) ;
_au1_ctor = _au2_n ;
}
if (st_dlist ){ 
# 993 ""
Pname _au2_n ;
Pfct _au2_f ;

# 995 ""
struct block *_au0__Xthis__ctor_block ;

# 993 ""
_au2_n = (struct name *)_name__ctor ( (struct name *)0 , st_name ( "__std__") ) ;
_au2_f = (struct fct *)_fct__ctor ( (struct fct *)0 , (struct type *)void_type , (struct name *)0 , (unsigned char )1 ) ;
_au2_n -> _expr__O4.__C4_tp = (struct type *)_au2_f ;
_au2_f -> _fct_body = (struct block *)( (_au0__Xthis__ctor_block = 0 ), ( ( (_au0__Xthis__ctor_block = 0 ), (_au0__Xthis__ctor_block = (struct block *)_stmt__ctor ( ((struct
# 996 ""
stmt *)_au0__Xthis__ctor_block ), (unsigned char )116 , st_dlist -> _stmt_where , st_dlist ) )) , ( (_au0__Xthis__ctor_block -> _stmt__O9.__C9_d = ((struct name *)0 )),
# 996 ""
((_au0__Xthis__ctor_block ))) ) ) ;
_au2_f -> _fct_body -> _stmt_memtbl = std_tbl ;
_au2_n -> _name_n_sto = 14 ;
set_linkage ( "C") ;
(_name_dcl ( _au2_n , gtbl , (unsigned char )14 ) );
set_linkage ( (char *)0 ) ;
_name_simpl ( _au2_n ) ;
_name_dcl_print ( _au2_n , (unsigned char )0 ) ;
_au1_dtor = _au2_n ;
}
do { 
# 1007 ""
{ struct vl *_au2_v ;

# 1007 ""
_au2_v = vlist ;

# 1007 ""
for(;_au2_v ;_au2_v = _au2_v -> _vl_next ) _classdef_really_print ( _au2_v -> _vl_cl , _au2_v -> _vl_vt ) ;
vlist = 0 ;
{ Plist _au2_l ;

# 1009 ""
_au2_l = isf_list ;

# 1009 ""
for(;_au2_l ;_au2_l = _au2_l -> _name_list_l ) { 
# 1010 ""
Pname _au3_n ;
Pfct _au3_f ;

# 1010 ""
_au3_n = _au2_l -> _name_list_f ;
_au3_f = (((struct fct *)_au3_n -> _expr__O4.__C4_tp ));
if (_au3_f -> _node_base == 76 ){ 
# 1013 ""
_au3_n = (((struct gen *)_au3_f ))-> _gen_fct_list -> _name_list_f ;
_au3_f = (((struct fct *)_au3_n -> _expr__O4.__C4_tp ));
}
if ((debug_opt == 0 )&& _au3_n -> _name_n_addr_taken ){ 
# 1017 ""
_au3_f -> _fct_f_inline = 0 ;
if (_au3_n -> _name_n_dcl_printed < 2 )_name_dcl_print ( _au3_n , (unsigned char )0 ) ;
}
}
}
}
}
while (vlist );

# 1022 ""
if (strict_opt == 0 ){ 
# 1023 ""
{ Plist _au2_l ;

# 1023 ""
_au2_l = stat_mem_list ;

# 1023 ""
for(;_au2_l ;_au2_l = _au2_l -> _name_list_l ) { 
# 1024 ""
Pname _au3_n ;

# 1024 ""
_au3_n = _au2_l -> _name_list_f ;
if ((_au3_n -> _expr__O6.__C6_n_initializer == 0 )&& (_au3_n -> _name_n_evaluated == 0 )){ 
# 1026 ""
Ptype _au4_t ;

# 1026 ""
_au4_t = _au3_n -> _expr__O4.__C4_tp ;
_au3_n -> _name_n_sto = 0 ;
{ Pname _au4_cn ;

# 1028 ""
_au4_cn = _type_is_cl_obj ( _au4_t ) ;
if (_au4_cn )(_type_tsizeof ( _au4_t ) );
if ((_au4_cn && ( (((struct classdef *)_au4_cn -> _expr__O4.__C4_tp ))-> _classdef_c_ctor ) )|| _type_is_ref ( _au4_t ) )
# 1032 ""
;
else 
# 1034 ""
_name_dcl_print ( _au3_n , (unsigned char )0 ) ;
}
}
}
}
}

# 1038 ""
_loc_putline ( & curloc ) ;
fprintf ( out_file , (char *)"\n/* the end */\n") ;
}
}
}
}
;

# 1041 ""
char *afile = "";
int no_of_undcl = 0 ;

# 1042 ""
int no_of_badcall = 0 ;
Pname undcl ;

# 1043 ""
Pname badcall ;
int main (_au0_argc , _au0_argv )int _au0_argc ;

# 1044 ""
char *_au0_argv [];
{ _main(); { 
# 1046 ""
register char *_au1_cp ;

# 1049 ""
int _au1_i ;

# 1047 ""
(malloc ( (unsigned int )0 ) );
error_init ( ) ;
for(_au1_i = 1 ;_au1_i < _au0_argc ;++ _au1_i ) { 
# 1050 ""
switch (*(_au1_cp = (_au0_argv [_au1_i ]))){ 
# 1051 ""
case '+' : 
# 1052 ""
while (*(++ _au1_cp )){ 
# 1053 ""
switch
# 1053 ""
(*_au1_cp ){ 
# 1054 ""
case 'f' : 
# 1055 ""
src_file_name = (_au1_cp + 1 );
goto xx ;
case 'x' : 
# 1058 ""
if (read_align ( afile = (_au1_cp + 1 )) ){ 
# 1059 ""
fprintf ( & (_iob [2 ]), (char *)"bad size-table (option +x)\n") ;
# 1059 ""

# 1060 ""
exit ( 11 ) ;
}
goto xx ;
case 'e' : 
# 1064 ""
switch (*(++ _au1_cp )){ 
# 1065 ""
case '0' : 
# 1066 ""
case '1' : 
# 1067 ""
vtbl_opt = ((*_au1_cp )- '0' );
break ;
default : 
# 1070 ""
fprintf ( & (_iob [2 ]), (char *)"bad +e option\n") ;
exit ( 11 ) ;
}
break ;
case 'd' : 
# 1075 ""
debug_opt = 1 ;
break ;
case 'w' : 
# 1078 ""
warning_opt = 1 ;
break ;
case 'a' : 
# 1081 ""
switch (*(++ _au1_cp )){ 
# 1082 ""
case '0' : 
# 1083 ""
case '1' : 
# 1084 ""
ansi_opt = ((*_au1_cp )- '0' );
break ;
default : 
# 1087 ""
fprintf ( & (_iob [2 ]), (char *)"bad +a option\n") ;
exit ( 11 ) ;
}
break ;
case 'p' : 
# 1092 ""
strict_opt = 1 ;
break ;
case 'L' : 
# 1095 ""
line_format = "\n#line %d \"%s\"\n";
break ;
default : 
# 1098 ""
fprintf ( & (_iob [2 ]), (char *)"%s: unexpected option: +%c ignored\n", prog_name , *_au1_cp ) ;
}
}
xx :
# 1102 ""
break ;
default : 
# 1104 ""
fprintf ( & (_iob [2 ]), (char *)"%s: bad argument \"%s\"\n", prog_name , _au1_cp ) ;
exit ( 11 ) ;
}
}
fprintf ( out_file , (char *)(line_format + 1 ), 1 , src_file_name ? src_file_name : "") ;
fprintf ( out_file , (char *)"\n/* %s */\n", prog_name ) ;
if (src_file_name )fprintf ( out_file , (char *)"/* < %s > */\n", src_file_name ) ;
fflush ( & (_iob [2 ])) ;
otbl_init ( ) ;
lex_init ( ) ;
syn_init ( ) ;
typ_init ( ) ;
simpl_init ( ) ;
scan_started = 1 ;
_loc_putline ( & curloc ) ;
run ( ) ;
exit ( ((0 <= error_count )&& (error_count < 127 ))? error_count : 127 ) ;
}
};

# 1122 ""
static char *st_name (_au0_pref )char *_au0_pref ;
{ 
# 1124 ""
int _au1_prefl ;
int _au1_strl ;

# 1127 ""
char *_au1_defs ;
int _au1_defl ;

# 1137 ""
char *_au1_name ;

# 1142 ""
char *_au1_p ;

# 1124 ""
_au1_prefl = strlen ( (char *)_au0_pref ) ;
_au1_strl = (_au1_prefl + 2 );
if (src_file_name )_au1_strl += strlen ( (char *)src_file_name ) ;
;

# 1127 ""
;

# 1129 ""
if (def_name ){ 
# 1130 ""
_au1_defs = def_name -> _expr__O5.__C5_string ;
_au1_defl = (strlen ( (char *)_au1_defs ) + 1 );
}
else { 
# 1134 ""
_au1_defs = 0 ;
_au1_defl = 0 ;
}
_au1_name = (((char *)_new ( (long )((sizeof (char ))* (_au1_strl + _au1_defl ))) ));
strcpy ( _au1_name , (char *)_au0_pref ) ;
if (src_file_name )strcpy ( _au1_name + _au1_prefl , (char *)src_file_name ) ;
(_au1_name [_au1_strl - 2 ])= '_' ;
(_au1_name [_au1_strl - 1 ])= 0 ;
for(_au1_p = _au1_name ;*_au1_p ;_au1_p ++ ) if ((! (((_ctype + 1 )[*_au1_p ])& 3))&& (! (((_ctype + 1 )[*_au1_p ])& 04 )))(*_au1_p )= '_' ;
if (_au1_defs ){ 
# 1144 ""
strcpy ( (_au1_name + _au1_strl )- 1 , (char *)_au1_defs ) ;
(_au1_name [(_au1_strl + _au1_defl )- 2 ])= '_' ;
(_au1_name [(_au1_strl + _au1_defl )- 1 ])= 0 ;
}
return _au1_name ;
}
;

/* the end */
