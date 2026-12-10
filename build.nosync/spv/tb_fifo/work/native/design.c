#define SPV_RELAXED 0
#define SPV_STATIC_REACTIVE 0
#define SPV_NSWITCH_NODE 0u
#define SPV_NSWITCH_LINK 0u
#define SPV_NFIELD 0u
#define SPV_NFIELDLINK 0u
#define SPV_NCOVER 0u
#define SPV_COVER_CLASS_BASE 0u
#define SPV_NSIG 37u
#define SPV_NDRIVER 2u
#define SPV_NPROC 12u
#define SPV_NWATCH 45u
#define SPV_NGROUP 31u
#define SPV_NFUNC 19u
#define SPV_NSEQ 1u
#define SPV_NMAP 0u
#define SPV_NCLASS 0u
#define SPV_NLINK 45u
#define SPV_NTEMP 17u
#define SPV_DELTA_LIMIT 1000u
#define SPV_RUNTIME_ABI_VERSION 1u
#define SPV_RUNTIME_ABI_HASH "0e0f7f429904ddd8ab5ce20764e509d1093611258eec9295402275201c11bf88"
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
#include <stdlib.h>
#include <math.h>
#define SPV_TEMP __attribute__((cleanup(spv_drop)))
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <inttypes.h>
#include <ctype.h>
#define SPV_OBJECT_RNG_TEMP __attribute__((cleanup(spv_object_rng_leave)))
#define SPV_SCOPE_RNG_TEMP __attribute__((cleanup(spv_scope_rng_leave)))
#define SPV_RAND_SELECTION_TEMP __attribute__((cleanup(spv_rand_selection_leave)))
#define SPV_RAND_GRAPH_TEMP __attribute__((cleanup(spv_rand_graph_destroy)))
#define SPV_R_UNIQUE_ARRAY 65536u
#define SPV_R_UNIQUE_LIMIT 128u
#define SPV_R_TEMP __attribute__((cleanup(spv_r_destroy)))
#define SPV_CROSS_OPEN_NAME (UINT32_C(1)<<31)
#define SPV_CROSS_FAMILY (UINT32_C(1)<<30)
#define SPV_REFS_TEMP __attribute__((cleanup(spv_refs_drop)))
#define SPV_CALL_TEMP __attribute__((cleanup(spv_call_drop)))
#define SPV_FRAME_TEMP __attribute__((cleanup(spv_task_scope_drop)))
#include <ctype.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define SPV_SDF_MAX_BYTES (UINT32_C(64) * 1024 * 1024)
#define SPV_SDF_MAX_ALLOC (UINT32_C(128) * 1024 * 1024)
#define SPV_SDF_MAX_CELLS UINT32_C(1048576)
#define SPV_SDF_MAX_RECORDS UINT32_C(1048576)
#define SPV_SDF_MAX_PARTS UINT32_C(4194304)
#define SPV_SDF_MAX_VALUES UINT32_C(4194304)
#if defined(__TINYC__) && defined(__attribute__)
#undef __attribute__
#endif
typedef struct {
    uint32_t abi_version, struct_size;
    const char *abi_hash;
    unsigned nswitch_node;
    unsigned nswitch_link;
    unsigned nfield;
    unsigned nfieldlink;
    unsigned ncover;
    unsigned cover_class_base;
    unsigned nsig;
    unsigned ndriver;
    unsigned nproc;
    unsigned nwatch;
    unsigned ngroup;
    unsigned nfunc;
    unsigned nseq;
    unsigned nmap;
    unsigned nclass;
    unsigned nlink;
    unsigned ntemp;
    unsigned delta_limit;
    unsigned relaxed;
} spv_runtime_config;
typedef struct {uint64_t a,x,z;} spv_word;
typedef struct {uint64_t a,x,z;unsigned w,h;} spv_v;
typedef struct {spv_word *words;size_t capacity,refs;unsigned next;} spv_tail;
extern spv_tail *spv_tails;
extern size_t spv_tail_n,spv_tail_cap;
typedef struct {unsigned id;int kind;} spv_deferred_ref;
extern unsigned spv_tail_free;
extern spv_deferred_ref *spv_deferred;
extern size_t spv_deferred_n,spv_deferred_cap;
extern void spv_fail(const char *reason);
extern void *spv_grow(void *,size_t *,size_t,size_t);
extern void spv_object_hold(unsigned);
extern void spv_object_drop(unsigned);
extern void spv_objects_maybe_collect(void);
extern void spv_string_hold(unsigned);
extern void spv_string_drop(unsigned);
extern void spv_named_event_hold(unsigned);
extern void spv_named_event_drop(unsigned);
extern void spv_named_events_destroy(void);
extern int spv_string_compare(spv_v,spv_v,int);
extern size_t spv_string_length(spv_v);
extern int spv_is_string(spv_v v);
extern int spv_is_seq(spv_v v);
extern int spv_is_map(spv_v v);
extern int spv_is_named_event(spv_v v);
extern int spv_is_real(spv_v v);
extern spv_v spv_real_from_bits(uint64_t bits);
extern spv_v spv_real(double value);
extern double spv_real_get(spv_v value);
extern double spv_real_number(spv_v,int);
extern spv_v spv_real_integral(spv_v,unsigned);
extern spv_v spv_negate(spv_v,unsigned);
extern void spv_seq_hold(unsigned);
extern void spv_seq_drop(unsigned);
extern void spv_seq_retain(unsigned);
extern void spv_seq_release(unsigned);
extern int spv_seq_equal(spv_v,spv_v);
extern spv_v spv_seq_equality(spv_v,spv_v,int);
extern spv_v spv_seq_merge(spv_v,spv_v);
extern void spv_map_hold(unsigned);
extern void spv_map_drop(unsigned);
extern void spv_map_retain(unsigned);
extern void spv_map_release(unsigned);
extern int spv_map_equal(spv_v,spv_v);
extern spv_v spv_map_equality(spv_v,spv_v,int);
extern unsigned spv_nwords(unsigned w);
extern uint64_t spv_mask(unsigned w);
extern void spv_drop_handle(unsigned h);
extern spv_v spv_hold(spv_v v);
extern void spv_drop(spv_v *v);
extern void spv_internal_hold(spv_v v);
extern void spv_internal_drop(spv_v v);
extern spv_v spv_defer(spv_v owned);
extern spv_v spv_return(spv_v borrowed);
extern void spv_temp_rewind(size_t mark);
extern void spv_temp_sweep(void);
extern void spv_assign(spv_v *target,spv_v borrowed);
extern spv_v spv_value(uint64_t a,uint64_t x,uint64_t z,unsigned w);
extern spv_word spv_word_at(spv_v v,unsigned i);
extern void spv_set_word(spv_v *v,unsigned i,spv_word word);
extern spv_v spv_known(uint64_t a,unsigned w);
extern spv_v spv_literal(unsigned w,const spv_word *words);
extern spv_v spv_clone(spv_v a);
extern spv_v spv_fill(unsigned w,int state);
extern spv_v spv_x(unsigned w);
extern int spv_bit(spv_v v,unsigned bit);
extern void spv_set_bit(spv_v *v,unsigned bit,int state);
extern int spv_unknown(spv_v a);
extern int spv_equal(spv_v a,spv_v b);
extern int spv_truth(spv_v a);
extern int spv_negative(spv_v a);
extern spv_v spv_cast(spv_v a,unsigned w,int sign,int two);
extern int64_t spv_index(spv_v a,int sign);
extern int spv_index_fits(spv_v a,int sign);
extern long double spv_real_unsigned(spv_v a);
extern double spv_real_number(spv_v a,int sign);
extern spv_v spv_real_integral(spv_v a,unsigned w);
extern spv_v spv_select(spv_v a,int64_t offset,unsigned w);
extern spv_v spv_replace(spv_v a,int64_t offset,unsigned w,spv_v b,int64_t lower,int64_t upper);
extern spv_v spv_join(spv_v a,spv_v b);
extern spv_v spv_repeat(spv_v a,unsigned w);
extern spv_v spv_stream_reorder(spv_v value,uint64_t slice,int unpack);
extern spv_v spv_stream_resize(spv_v value,unsigned width,int exact);
extern spv_v spv_merge(spv_v a,spv_v b,unsigned w);
extern int spv_case_match(spv_v a,spv_v b,int mode);
extern int spv_compare(spv_v a,spv_v b);
extern spv_v spv_add(spv_v a,spv_v b,unsigned w,int subtract);
extern spv_v spv_negate(spv_v a,unsigned w);
extern uint64_t spv_multiply_high(uint64_t a,uint64_t b);
extern spv_v spv_multiply(spv_v a,spv_v b,unsigned w);
extern spv_v spv_divide(spv_v a,spv_v b,unsigned w,int remainder);
enum spv_binary {SPV_Add,SPV_Subtract,SPV_Multiply,SPV_Divide,SPV_Mod,
 SPV_BinaryAnd,SPV_BinaryOr,SPV_BinaryXor,SPV_BinaryXnor,SPV_Equality,SPV_Inequality,
 SPV_CaseEquality,SPV_CaseInequality,SPV_GreaterThanEqual,SPV_GreaterThan,
 SPV_LessThanEqual,SPV_LessThan,SPV_WildcardEquality,SPV_WildcardInequality,
 SPV_LogicalAnd,SPV_LogicalOr,SPV_LogicalImplication,SPV_LogicalEquivalence,
 SPV_LogicalShiftLeft,SPV_LogicalShiftRight,SPV_ArithmeticShiftLeft,
 SPV_ArithmeticShiftRight,SPV_Power};
extern spv_v spv_zero_shift_wide(spv_v a,unsigned n,int left);
extern spv_v spv_binary_strict(int op,spv_v a,spv_v b,unsigned w,int sign,int rhs_sign);
extern spv_v spv_binary(int op,spv_v a,spv_v b,unsigned w,int sign,int rhs_sign);
extern unsigned spv_popcount64(uint64_t value);
enum spv_unary {SPV_Plus,SPV_Minus,SPV_BitwiseNot,SPV_BitwiseAnd,SPV_BitwiseOr,
 SPV_BitwiseXor,SPV_BitwiseNand,SPV_BitwiseNor,SPV_BitwiseXnor,SPV_LogicalNot};
extern spv_v spv_unary(int op,spv_v a,unsigned w);
extern uint64_t spv_countones(spv_v a);
extern unsigned spv_clog2(spv_v value);
extern void spv_values_destroy(void);
enum {SPV_UDP_HOLD=3};
typedef struct {const uint16_t *inputs;unsigned char state,next,edge;} spv_udp_row;
typedef struct {
    const spv_udp_row *rows;size_t row_count;unsigned inputs,sequential,started;
    unsigned char value,*previous;
} spv_udp_state;
extern unsigned spv_udp_input(spv_v input);
extern spv_v spv_udp_eval(spv_udp_state *udp,const spv_v *inputs);
typedef spv_v (*spv_eval)(unsigned,unsigned);
enum {SPV_NET_WIRE,SPV_NET_WAND,SPV_NET_WOR,SPV_NET_TRI0,SPV_NET_TRI1,SPV_NET_SUPPLY0,SPV_NET_SUPPLY1,SPV_NET_TRIREG};
enum {SPV_ST_STRONG,SPV_ST_HIGHZ,SPV_ST_WEAK,SPV_ST_PULL,SPV_ST_SUPPLY,SPV_ST_SMALL,SPV_ST_MEDIUM,SPV_ST_LARGE};
extern const unsigned char spv_net_strength_rank[];
enum {SPV_NET_RANGE_FULL,SPV_NET_RANGE_H,SPV_NET_RANGE_L};
typedef struct {spv_v value; unsigned two,drivers,net_kind,strengths,charge_strength,sample_slot,disjoint_drivers,direct_watchers,delay;} spv_signal;
typedef struct {spv_v value;unsigned signal,next,strength0,strength1,ambiguity,delay;} spv_net_driver;
extern spv_net_driver *spv_net_drivers;
typedef struct spv_sel {int map;int64_t index;spv_v key;struct spv_sel *next;} spv_sel;
typedef struct spv_reference spv_reference;
typedef struct {unsigned signal;int64_t offset;unsigned width;spv_v value;unsigned object,field;spv_sel *sel;unsigned element_width;int64_t lower,upper;spv_reference *destination;unsigned coverage_fsm,coverage_origin;} spv_update;
typedef struct {unsigned watch;spv_v previous;size_t instance;} spv_subscription;
typedef struct {unsigned pid;uint64_t generation;} spv_ticket;
typedef struct {unsigned pid;size_t slot;} spv_watch_instance;
typedef struct {unsigned pid;uint64_t generation,revision;} spv_notice;
typedef struct {unsigned source,signal,driver,offset,width,group;} spv_port_copy;
typedef struct {
    unsigned pc,frame,returned,parent,children,fork_group,wait_kind,waiting_group,next;
    unsigned clock_block;uint64_t clock_time;
    int transfer,group,queued,done,continuous,killed,suspended,held,free_slot,wake_pending;
    uint64_t generation;spv_v handle;
    uint64_t notice_revision;int notice_pending;
    spv_subscription *subscriptions;size_t subscription_n,subscription_cap;
    spv_ticket *launches;size_t launch_n,launch_cap;
    size_t case_reports,deferred_assert_reports[2];
    uint64_t *count;spv_update *saved;void (*run)(unsigned);
    const spv_port_copy *port_copy;
    unsigned static_watch,plain_periodic,plain_edge;
} spv_process;
typedef struct {
    unsigned pid,group,next,fallback_next[5];int edge;spv_eval eval,iff;
    spv_watch_instance *instances;size_t instance_n,instance_cap;
    unsigned cover;
    uint64_t signal_mask;
} spv_watch;
typedef struct {uint64_t time,sequence,generation;int nba;unsigned pid;spv_update update;spv_v named_event;} spv_event;
enum {SPV_EVENT_SDF_PATH=4,SPV_EVENT_HDL_DELAY};
typedef struct {uint64_t time,sequence,generation;unsigned pid;} spv_timer;
extern spv_signal *spv_signals;
extern spv_process *spv_processes;
extern size_t spv_process_n,spv_process_cap;
extern unsigned spv_process_free,spv_current_pid;
extern unsigned spv_final_pid;
extern spv_watch *spv_watches;
extern unsigned *spv_offsets,*spv_links;
typedef struct {
    const unsigned *offsets,*pids,*ordered_pids;
    const uint64_t *unions;
} spv_bit_watch_index;
extern const spv_bit_watch_index *spv_static_bit_watches;
typedef struct {const unsigned *pids;unsigned count;} spv_fixed_watch_route;
extern const spv_fixed_watch_route *spv_fixed_watch_routes;
typedef struct {const unsigned *watches;unsigned count;} spv_scalar_edge_route;
extern const spv_scalar_edge_route *spv_scalar_edge_routes;
extern unsigned spv_static_reactive;
extern unsigned spv_mixed_reactive;
extern unsigned spv_plain_notifications;
extern unsigned *spv_field_offsets,*spv_field_links;
extern unsigned *spv_group_heads,*spv_group_tails;
extern unsigned spv_fallback_heads[5];
extern spv_notice *spv_notices,*spv_notice_batch;
extern size_t spv_notice_n,spv_notice_cap,spv_notice_batch_cap;
extern int spv_notice_busy;
extern spv_ticket *spv_ready,*spv_inactive;
extern size_t spv_ready_n,spv_ready_cap,spv_inactive_n,spv_inactive_cap;
extern spv_update *spv_nbas;
extern size_t spv_nba_n,spv_nba_cap;
typedef struct {spv_v value;unsigned signal,offset;} spv_compact_nba;
extern spv_compact_nba *spv_compact_nbas;
extern size_t spv_compact_nba_n,spv_compact_nba_cap;
extern int spv_delivering_nba;
extern spv_event *spv_heap;
extern size_t spv_heap_n,spv_heap_cap;
extern unsigned *spv_sdf_delay_by_driver;
extern unsigned *spv_sdf_cond_heads;
extern void spv_sdf_delay_drive(unsigned id,spv_v value);
extern void spv_sdf_delay_heap_position(unsigned id,size_t slot);
extern void spv_sdf_capture_conditions(unsigned signal);
extern void spv_hdl_delay_drive(unsigned id,spv_v value,unsigned ambiguity);
extern void spv_hdl_delay_heap_position(unsigned id,size_t slot);
extern spv_timer *spv_timers;
extern size_t spv_timer_n,spv_timer_cap;
extern uint64_t spv_now,spv_sequence;
extern int spv_finished,spv_exit,spv_argc;
extern char **spv_argv;
enum {SPV_CASE_UNIQUE=1,SPV_CASE_UNIQUE0,SPV_CASE_PRIORITY};
typedef struct {uint64_t time,generation;size_t next;unsigned pid,scope,check,matches,is_if;} spv_case_violation;
extern spv_case_violation *spv_case_reports;
extern size_t spv_case_n,spv_case_cap;
extern void spv_format_cleanup(void);
extern spv_eval spv_monitor_callback;
extern void spv_monitor_sample(spv_eval);
extern void spv_monitor_set(spv_eval);
extern void spv_notify(void);
extern void spv_notify_field(unsigned field);
typedef struct spv_ref_binding spv_ref_binding;
extern spv_ref_binding *spv_ref_bindings;
extern unsigned spv_ref_preserving;
extern spv_ref_binding *spv_ref_before(unsigned,unsigned,unsigned,spv_v*,spv_v);
extern void spv_ref_after(spv_ref_binding*,spv_v);
extern void spv_toggle_commit(unsigned,spv_v,spv_v);
extern unsigned spv_ref_preserve_mode(unsigned);
extern void spv_clock_changed(unsigned signal);
extern void spv_assert_changed(unsigned signal);
extern void spv_timing_collect(unsigned signal);
extern void spv_assert_deferred_flush(unsigned pid);
extern int spv_assert_violation_report(unsigned scope,unsigned check);
extern void spv_clock_list_clear(unsigned pid);
extern void spv_process_finish(unsigned pid);
extern void spv_ipc_cancel(unsigned pid);
extern void spv_ipc_destroy(void);
extern void spv_ipc_rng_spawn(unsigned parent,unsigned child);
extern void spv_named_event_list_clear(unsigned pid);
extern void spv_init_watch(unsigned id,unsigned pid,unsigned group,int edge,spv_eval eval,spv_eval iff,unsigned notifications);
extern void spv_fail(const char *reason);
extern void *spv_grow(void *p,size_t *cap,size_t required,size_t size);
extern void spv_case_report(unsigned pid,unsigned scope,unsigned check,unsigned matched_items,int has_default,int is_if);
extern void spv_case_flush(unsigned pid);
extern void spv_case_observe(void);
typedef struct {char *data;size_t length,capacity,refs;unsigned next;} spv_string;
extern spv_string *spv_strings;
extern size_t spv_string_n,spv_string_cap;
extern unsigned spv_string_free;
extern size_t spv_string_length(spv_v v);
extern const char *spv_string_data(spv_v v);
extern void spv_string_hold(unsigned id);
extern void spv_string_drop(unsigned id);
extern spv_v spv_string_reserve(size_t length);
extern spv_v spv_string_literal(const char *text,size_t size);
extern spv_v spv_string_from_packed(spv_v value);
extern spv_v spv_string_to_packed(spv_v value,unsigned width);
extern int spv_string_compare(spv_v a,spv_v b,int insensitive);
extern spv_v spv_string_join(spv_v a,spv_v b);
extern spv_v spv_string_repeat(spv_v value,spv_v count,int sign);
extern spv_v spv_string_getc(spv_v value,int64_t index);
extern spv_v spv_string_putc(spv_v value,int64_t index,spv_v byte);
extern spv_v spv_string_substr(spv_v value,int64_t first,int64_t last);
extern spv_v spv_string_case(spv_v value,int upper);
extern spv_v spv_string_atoi(spv_v value,unsigned base);
extern void spv_strings_destroy(void);
typedef struct {spv_v (*initial)(size_t);uint64_t bound;unsigned kind,fixed;} spv_seq_desc;
typedef struct {uint64_t id,epoch;} spv_element_id;
extern uint64_t spv_element_serial;
extern uint64_t spv_element_token(void);
typedef struct {unsigned type,next;int marked;size_t refs,roots,n,capacity,identity_cap;spv_v *values;spv_element_id *identity;} spv_seq;
extern spv_seq_desc *spv_seq_types;
extern spv_seq *spv_seqs;
extern size_t spv_seq_n,spv_seq_cap;
extern unsigned spv_seq_free;
extern void spv_collection_warning(const char *reason);
extern spv_v spv_seq_empty(unsigned type);
extern void spv_seq_require(unsigned id);
extern size_t spv_seq_size(spv_v value);
extern void spv_seq_retain(unsigned id);
extern void spv_seq_hold(unsigned id);
extern void spv_seq_release(unsigned id);
extern void spv_seq_drop(unsigned id);
extern spv_v spv_seq_new(unsigned type,size_t n);
extern int64_t spv_seq_fixed_index(spv_v value,int sign,int64_t left,int64_t right);
extern spv_v spv_seq_get(spv_v value,int64_t index);
extern void spv_seq_put(spv_v value,size_t index,spv_v element);
extern spv_v spv_stream_pack_sequence(spv_v sequence,unsigned bits);
extern spv_v spv_stream_array_slice(spv_v value,spv_v left,int left_signed,spv_v right,int right_signed,
                                   int mode,int32_t first,int descending,unsigned bits,spv_v missing);
extern spv_v spv_stream_unpack_sequence(spv_v value,unsigned type,unsigned bits,int two,int exact);
extern spv_v spv_seq_resize(unsigned type,size_t n,spv_v source);
extern spv_v spv_seq_allocate(unsigned type,spv_v size,int sign,spv_v source);
extern spv_v spv_seq_literal(unsigned type,size_t n,const spv_v *elements);
extern spv_element_id spv_seq_identity(spv_v value,int64_t index);
extern void spv_seq_put_identified(spv_v value,size_t index,spv_v element,spv_element_id identity);
extern spv_v spv_seq_clone(spv_v value);
extern int64_t spv_seq_find_identity(spv_v value,uint64_t id,int64_t hint);
extern spv_v spv_seq_set_edit(spv_v value,int64_t index,spv_v element,int preserve_children);
extern spv_v spv_seq_set(spv_v value,int64_t index,spv_v element);
extern spv_v spv_seq_insert(spv_v value,int64_t index,spv_v element);
extern spv_v spv_seq_delete(spv_v value,int64_t index);
extern int spv_seq_equal(spv_v a,spv_v b);
extern spv_v spv_seq_equality(spv_v a,spv_v b,int negate);
extern spv_v spv_seq_string_join(spv_v value);
extern spv_v spv_seq_merge(spv_v a,spv_v b);
extern void spv_seqs_destroy(void);
typedef struct {spv_v key,value;spv_element_id identity;} spv_map_slot;
typedef struct {spv_v (*initial)(void);unsigned key_width;int kind,key_signed;} spv_map_desc;
typedef struct {unsigned type,next;int marked,has_default;spv_v initial;size_t refs,roots,n,capacity;spv_map_slot *slots;} spv_map;
typedef struct {spv_v *keys;size_t n,i;unsigned next;} spv_cursor;
extern spv_map_desc *spv_map_types;
extern spv_map *spv_maps;
extern spv_cursor *spv_cursors;
extern size_t spv_map_n,spv_map_cap,spv_cursor_n,spv_cursor_cap;
extern unsigned spv_map_free,spv_cursor_free;
extern spv_v spv_map_empty(unsigned type);
extern void spv_map_require(unsigned id);
extern size_t spv_map_size(spv_v value);
extern spv_map_slot spv_map_at(spv_v map,size_t index);
extern void spv_map_retain(unsigned id);
extern void spv_map_hold(unsigned id);
extern void spv_map_release(unsigned id);
extern void spv_map_drop(unsigned id);
extern spv_v spv_map_allocate(unsigned type,size_t n,int has_default,spv_v initial);
extern spv_v spv_map_default(unsigned type,spv_v initial);
extern spv_v spv_map_initial(spv_v map);
extern spv_v spv_map_rebuild(spv_v map,size_t n);
extern void spv_map_put(spv_v map,size_t index,spv_v key,spv_v value);
extern void spv_map_copy_slot(spv_v map,size_t index,spv_map_slot slot);
extern int spv_map_valid_key(unsigned type,spv_v key);
extern spv_v spv_map_key(unsigned type,spv_v key);
extern int spv_map_cmp(unsigned type,spv_v a,spv_v b);
extern size_t spv_map_lower(spv_v map,spv_v key);
extern int spv_map_found(spv_v map,spv_v key,size_t *at);
extern spv_v spv_map_get(spv_v map,spv_v key);
extern int spv_map_exists(spv_v map,spv_v key);
extern spv_element_id spv_map_identity(spv_v map,spv_v key);
extern spv_v spv_map_set_edit(spv_v map,spv_v key,spv_v value,int preserve_children);
extern spv_v spv_map_set(spv_v map,spv_v key,spv_v value);
extern spv_v spv_map_delete(spv_v map,spv_v key);
extern int spv_map_bound(spv_v map,int last,spv_v *out);
extern int spv_map_step(spv_v map,spv_v key,int prev,spv_v *out);
extern int spv_map_equal(spv_v a,spv_v b);
extern size_t spv_collection_size(spv_v value);
extern spv_map_slot spv_collection_at(spv_v value,size_t index);
typedef struct {spv_v *values;size_t *slots,n,capacity;} spv_collection_seen;
extern uint64_t spv_collection_hash(spv_v value);
extern void spv_collection_seen_drop(spv_collection_seen *seen);
extern int spv_collection_seen_add(spv_collection_seen *seen,spv_v value);
extern spv_v spv_map_equality(spv_v a,spv_v b,int negate);
extern void spv_map_cursor_drop(unsigned id);
extern unsigned spv_map_cursor(spv_v map);
extern int spv_map_cursor_more(unsigned id);
extern spv_v spv_map_cursor_key(unsigned id);
extern void spv_map_cursor_step(unsigned id);
extern void spv_cursors_destroy(void);
extern void spv_maps_destroy(void);
typedef struct {unsigned base,fields;void (*defaults)(spv_v),(*trace)(spv_v);const char *name;} spv_class_desc;
typedef struct {unsigned type,fields,next;int marked;size_t capacity,roots,coverage_archive;spv_v *values;struct spv_cover_sparse *coverage_crosses;struct spv_cover_observer *coverage_observer;unsigned char *coverage_stopped;spv_v coverage_name,*coverage_arguments;spv_reference *coverage_references;struct spv_cover_history *coverage_histories;} spv_object;
extern void spv_cover_forget(unsigned);
extern spv_class_desc *spv_classes;
extern spv_object *spv_objects;
extern size_t spv_object_n,spv_object_cap,spv_object_allocations;
typedef struct {unsigned id;int collection;} spv_trace_entry;
extern unsigned spv_object_free;
extern void spv_constraint_reset(unsigned id);
extern void spv_constraint_destroy(void);
extern void spv_object_rng_init(unsigned);
extern void spv_object_rng_reset(unsigned);
extern void spv_object_rng_destroy(void);
extern void spv_ipc_trace_object(unsigned);
extern void spv_ipc_forget_object(unsigned);
extern spv_trace_entry *spv_object_work;
extern size_t spv_object_work_n,spv_object_work_cap;
extern int spv_object_collecting;
typedef struct {unsigned actual,target;uint64_t time;} spv_cast_diagnostic;
extern spv_cast_diagnostic *spv_cast_diagnostics;
extern size_t spv_cast_diagnostic_n,spv_cast_diagnostic_cap;
extern void spv_object_null(unsigned code);
extern unsigned spv_object_require(spv_v value,unsigned code);
extern unsigned spv_object_type(spv_v value);
extern int spv_object_is_a(spv_v value,unsigned target);
extern void spv_object_cast_warning(spv_v value,unsigned target);
extern void spv_object_hold(unsigned id);
extern void spv_object_drop(unsigned id);
extern spv_v spv_object_get(spv_v owner,unsigned field);
extern void spv_object_field_assign(spv_v owner,unsigned field,spv_v value);
extern spv_v spv_object_new(unsigned type);
extern void spv_object_mark(spv_v value);
extern void spv_trace_value(spv_v value);
extern void spv_objects_collect(void);
extern void spv_objects_maybe_collect(void);
extern void spv_objects_destroy(void);
extern uint64_t spv_rng_state;
extern uint64_t spv_resolved_seed;
extern void spv_rng_boot(int argc,char **argv);
extern uint64_t *spv_object_rng_states;
extern size_t spv_object_rng_n,spv_object_rng_cap;
extern unsigned spv_object_rng_active;
extern uint32_t spv_rng_step(uint64_t *state);
extern uint32_t spv_urandom(void);
extern uint32_t spv_random_word(void);
extern uint64_t spv_object_rng_seed(uint32_t seed);
typedef struct {unsigned field,bits;uint64_t domain[4],seen[4];} spv_randc_history;
typedef struct {spv_randc_history *v;size_t n,capacity;} spv_randc_object;
extern spv_randc_object *spv_randc_objects;
extern size_t spv_randc_n,spv_randc_cap;
extern void spv_randc_reset(unsigned id);
extern spv_randc_object *spv_randc_require(unsigned id);
extern spv_randc_history *spv_randc_find(unsigned id,unsigned field);
extern void spv_randc_commit(unsigned id,unsigned field,unsigned bits,const uint64_t *domain,unsigned value);
extern void spv_object_rng_init(unsigned id);
extern void spv_object_rng_reset(unsigned id);
extern void spv_object_rng_destroy(void);
extern unsigned spv_object_rng_require(spv_v owner);
typedef struct {unsigned id,previous;spv_v owner;} spv_object_rng_scope;
extern spv_object_rng_scope spv_object_rng_enter(spv_v owner);
extern void spv_object_rng_leave(spv_object_rng_scope *scope);
typedef struct {unsigned previous;int active;} spv_scope_rng_scope;
extern spv_scope_rng_scope spv_scope_rng_enter(void);
extern void spv_scope_rng_leave(spv_scope_rng_scope *scope);
extern void spv_object_srandom(spv_v owner,spv_v seed);
extern spv_v spv_object_get_randstate(spv_v owner);
extern uint64_t spv_randstate_hex(const char *text,unsigned n);
extern void spv_object_set_randstate(spv_v owner,spv_v value);
extern spv_v spv_rand_bits(unsigned width);
extern uint64_t spv_rand_bound(spv_v value);
extern uint32_t spv_urandom_range(uint64_t hi,uint64_t lo);
extern spv_v spv_seq_shuffle(spv_v source);
extern unsigned spv_randcase(unsigned width,unsigned count,const spv_v *weights);
extern spv_v spv_rand_spans(unsigned width,unsigned count,const int64_t* lo,const int64_t* hi);
extern spv_v spv_rand_weighted(unsigned width,unsigned count,const int64_t *lo,const int64_t *hi,const uint64_t *weight);
extern unsigned char *spv_constraint_off;
extern size_t spv_constraint_off_n,spv_constraint_off_cap;
typedef struct {unsigned block;int on;} spv_block_mode;
typedef struct {spv_block_mode *values;size_t n,capacity;} spv_block_modes;
extern spv_block_modes *spv_block_modes_by_object;
extern size_t spv_block_modes_n,spv_block_modes_cap;
typedef struct {unsigned char *off;size_t n;} spv_rand_modes;
extern spv_rand_modes *spv_field_modes;
extern size_t spv_field_modes_n,spv_field_modes_cap;
extern void spv_constraint_reset(unsigned id);
extern void spv_constraint_destroy(void);
extern int spv_rand_field_on(spv_v owner,unsigned field);
extern void spv_rand_field_set(spv_v owner,unsigned field,spv_v on);
typedef struct {spv_v owner;unsigned char *saved;size_t n;int active;} spv_rand_selection_scope;
extern spv_rand_selection_scope spv_rand_select(spv_v owner,unsigned count,const unsigned *fields);
extern void spv_rand_selection_leave(spv_rand_selection_scope *scope);
extern void spv_constraint_ensure(unsigned id);
extern void spv_constraint_set(spv_v object,spv_v on);
extern int spv_constraints_on(spv_v object);
extern int spv_constraint_block_on(spv_v object,unsigned block);
extern void spv_constraint_block_set(spv_v object,unsigned block,spv_v on);
extern int64_t spv_rel_signed(spv_v value);
extern uint64_t spv_rel_bits(spv_v value);
extern int spv_rel(spv_v left,spv_v right,int op,int sign);
typedef struct {spv_v owner,*values;unsigned char *kind;unsigned fields;} spv_rand_node;
typedef struct {spv_rand_node *nodes;size_t n,capacity;} spv_rand_graph;
extern void spv_rand_graph_add(spv_rand_graph *graph,spv_v owner);
extern void spv_rand_graph_stage(spv_rand_graph *graph,size_t index,unsigned field,spv_v value);
extern spv_v spv_rand_graph_get(spv_rand_graph *graph,size_t index,unsigned field);
extern int spv_rand_graph_bound(spv_rand_graph *graph,size_t index,unsigned field);
extern int spv_rand_graph_bind(spv_rand_graph *graph,spv_v owner,unsigned field,spv_v value);
extern int spv_rand_in_spans(spv_v value,int sign,unsigned count,const int64_t *lo,const int64_t *hi);
extern spv_v spv_rand_graph_edge(spv_rand_graph *graph,size_t index,unsigned field);
extern void spv_rand_graph_check(spv_rand_graph *graph);
extern void spv_rand_graph_destroy(spv_rand_graph *graph);
enum {SPV_R_CONST,SPV_R_LEAF,SPV_R_BINARY,SPV_R_UNARY,SPV_R_CAST,
      SPV_R_BUILTIN,SPV_R_ITE,SPV_R_INVALID,SPV_R_CONCAT,SPV_R_SELECT,SPV_R_INDEX,SPV_R_ARRAYELEMENT,SPV_R_CALL,SPV_R_ERROR,
      SPV_R_ITEM,SPV_R_REDUCTION,SPV_R_ARRAY_LOOKUP};
enum {SPV_R_ASSERT,SPV_R_INSIDE,SPV_R_EXACT,SPV_R_DIST,SPV_R_UNIQUE};
typedef spv_v (*spv_r_function)(spv_v,spv_v *,spv_reference *);
typedef struct {spv_r_function fn;unsigned owner,n,*args;spv_v result;int evaluated,method;} spv_r_call_record;
typedef struct {
    int kind,op,sign,rhs_sign,two;
    int left,right;
    unsigned a,b,c,width;
    spv_v value,cache;
    uint64_t epoch,visit;
    int known,deferred;
    const char *error;
} spv_r_expr;
typedef struct {
    spv_v owner,key,initial,candidate,collection;
    unsigned field,expr,bits,offset,root,sample_bits;
    unsigned cycle;
    int kind,sign,two,active,size_enabled,assigned,frozen,size_guard,mask_wait,mask_input;
    const char *label;
} spv_r_leaf;
typedef struct {
    int kind,soft,enabled,sign;
    unsigned expr,guard,value,n,*lo,*hi,loop;
    int deferred,size_guard;
    const char *label;
    unsigned *weights;
    unsigned char *per_range;
    int64_t *dist_lo,*dist_hi;
    uint64_t *mass;
    int prepared;
} spv_r_clause;
typedef struct {
    unsigned expr,n,loop;
    int deferred;
    int64_t *lo,*hi;
    uint64_t *weight;
    const char *label;
} spv_r_domain_record;
typedef struct {unsigned before,after;} spv_r_edge;
typedef struct {
    spv_v owner,source,candidate;
    unsigned field,type,bits,size_leaf,first,count;
    int sign,two,active;
} spv_r_array;
typedef struct {unsigned array,guard,parent,depth;} spv_r_loop;
typedef struct {unsigned array,n;int64_t *lo,*hi;} spv_r_array_domain_record;
typedef struct {unsigned before,after,loop;} spv_r_deferred_order;
typedef struct {unsigned leaf;uint64_t domain[4];} spv_r_cycle_record;
typedef struct {
    spv_r_expr *exprs;size_t ne,ce;
    spv_r_leaf *leaves;size_t nl,cl;
    spv_r_clause *clauses;size_t nc,cc;
    spv_r_domain_record *domains;size_t nd,cd;
    spv_r_edge *edges;size_t no,co;
    spv_r_array *arrays;size_t na,ca;
    spv_r_loop *loops;size_t nt,ct;
    spv_r_array_domain_record *array_domains;size_t nad,cad;
    spv_r_deferred_order *deferred_orders;size_t ndo,cdo;
    spv_r_call_record *calls;size_t ncall,ccall;
    spv_r_cycle_record *cycles;size_t ncycle,ccycle;
    unsigned loop;
    int phase;
    uint64_t epoch,visit;
    unsigned work;
    int impossible,solved,attempt_bad,snapshot,null_error,reuse_scalar,drawn,contradiction,static_contradiction;
    const char *reason;
    char diagnostic[256];
    char generated_reason[256];
    const char *error;
} spv_rand_problem;
typedef struct {spv_v value;int known;} spv_r_result;
typedef struct {uint64_t a;int64_t high;} spv_r_int;
extern spv_r_int spv_r_u(uint64_t a);
extern spv_r_int spv_r_i(int64_t a);
extern spv_r_int spv_r_pow(unsigned n);
extern int spv_r_cmp(spv_r_int a,spv_r_int b);
extern spv_r_int spv_r_sum(spv_r_int a,spv_r_int b);
extern spv_r_int spv_r_neg(spv_r_int a);
extern spv_r_int spv_r_diff(spv_r_int a,spv_r_int b);
extern spv_r_int spv_r_inc(spv_r_int a);
extern spv_r_int spv_r_dec(spv_r_int a);
extern spv_r_int spv_r_quotient(spv_r_int a,uint64_t b);
extern spv_r_int spv_r_product(spv_r_int a,uint64_t b);
typedef struct {spv_r_int lo,hi;uint64_t weight;} spv_r_span;
typedef struct {spv_r_span *v;size_t n,capacity;} spv_r_spans;
typedef struct {unsigned leaf,expr;} spv_r_view;
typedef struct {unsigned offset,bits,expr;} spv_r_part;
extern void spv_r_destroy(spv_rand_problem *p);
extern void spv_r_impossible(spv_rand_problem *p,const char *reason);
extern void spv_r_static_contradiction(spv_rand_problem *p,const char *reason);
extern int spv_r_bad(spv_rand_problem *p,const char *reason);
extern int spv_r_unsupported(const char *reason);
extern void *spv_r_copy(const void *source,size_t n,size_t size);
extern unsigned spv_r_node(spv_rand_problem *p,spv_r_expr expr);
extern unsigned spv_r_const(spv_rand_problem *p,spv_v value);
extern unsigned spv_r_invalid(spv_rand_problem *p);
extern unsigned spv_r_error(spv_rand_problem *p,const char *message);
extern unsigned spv_r_call(spv_rand_problem *p,spv_r_function fn,unsigned owner,unsigned n,const unsigned *args,unsigned width,int method);
extern unsigned spv_r_null_expr(spv_rand_problem *p);
extern unsigned spv_r_concat(spv_rand_problem *p,unsigned high,unsigned low);
extern unsigned spv_r_select_depth(spv_rand_problem *p,unsigned expr,unsigned offset,unsigned bits,unsigned depth);
extern unsigned spv_r_select(spv_rand_problem *p,unsigned expr,unsigned offset,unsigned bits);
enum {SPV_R_SELECT_FIXED_ELEMENT=4};
extern int64_t spv_offset(spv_v index,int sign,int left,int right,unsigned stride,unsigned width,int mode,int unpacked_element);
extern unsigned spv_r_range(spv_rand_problem *p,unsigned expr,unsigned index,unsigned bits,int mode,int sign,int left,int right,unsigned stride,int two);
extern unsigned spv_r_fixed_part(const spv_rand_problem *p,unsigned id,uint64_t offset,unsigned width);
extern unsigned spv_r_scope_var(spv_rand_problem *p,unsigned index,spv_v initial,unsigned bits,int sign,int two);
extern spv_v spv_r_scope_value(spv_rand_problem *p,unsigned index);
extern unsigned spv_r_packed_var(spv_rand_problem *p,spv_v owner,unsigned field,unsigned offset,unsigned bits,int sign,int two,int active);
extern int spv_r_part_cmp(const void *a,const void *b);
extern spv_r_part *spv_r_packed_parts(spv_rand_problem *p,size_t first,size_t *count);
extern unsigned spv_r_parts_expr(spv_rand_problem *p,const spv_r_part *parts,size_t n);
extern unsigned spv_r_packed_root(spv_rand_problem *p,size_t first);
extern unsigned spv_r_var(spv_rand_problem *p,spv_v owner,unsigned field,spv_v key,
                          int kind,unsigned bits,int sign,int two,int active);
extern void spv_r_label(spv_rand_problem *p,unsigned expr,const char *name);
extern void spv_r_cycle(spv_rand_problem *p,unsigned expr);
extern unsigned spv_r_property(spv_rand_problem *p,spv_v owner,unsigned field);
extern unsigned spv_r_packed_property(spv_rand_problem *p,spv_v owner,unsigned field,unsigned offset,unsigned bits);
extern spv_v spv_r_state_field(spv_v owner,unsigned field);
extern unsigned spv_r_element(spv_rand_problem *p,spv_v owner,unsigned field,spv_v key,int kind);
extern void spv_r_size_enable(spv_rand_problem *p,unsigned expr);
extern unsigned spv_r_binary(spv_rand_problem *p,int op,unsigned left,unsigned right,unsigned width,int sign,int rhs_sign);
extern unsigned spv_r_unary(spv_rand_problem *p,int op,unsigned arg,unsigned width);
extern unsigned spv_r_cast(spv_rand_problem *p,unsigned arg,unsigned width,int sign,int two);
extern unsigned spv_r_builtin(spv_rand_problem *p,int kind,unsigned arg);
extern unsigned spv_r_ite(spv_rand_problem *p,unsigned predicate,unsigned yes,unsigned no,unsigned width);
extern void spv_r_add_clause(spv_rand_problem *p,spv_r_clause clause);
extern void spv_r_constraint(spv_rand_problem *p,unsigned expr,unsigned guard,int soft);
extern void spv_r_clause_label(spv_rand_problem *p,const char *suffix);
extern void spv_r_inside(spv_rand_problem *p,unsigned target,unsigned n,const unsigned *lo,const unsigned *hi,unsigned guard,int soft,int sign);
extern void spv_r_dist(spv_rand_problem *p,unsigned expr,unsigned n,const unsigned *lo,const unsigned *hi,const unsigned *weights,const unsigned char *per_range,unsigned guard,int soft,int sign);
extern void spv_r_exact(spv_rand_problem *p,unsigned expr,spv_v value);
extern void spv_r_add_domain(spv_rand_problem *p,unsigned expr,unsigned n,const int64_t *lo,const int64_t *hi,const uint64_t *weights);
extern void spv_r_domain(spv_rand_problem *p,unsigned expr,unsigned n,const int64_t *lo,const int64_t *hi);
extern void spv_r_domain_label(spv_rand_problem *p,const char *label);
extern void spv_r_weight(spv_rand_problem *p,unsigned expr,unsigned n,const int64_t *lo,const int64_t *hi,const uint64_t *weights);
extern int spv_r_clause_selected(spv_rand_problem *p,const spv_r_clause *c);
extern int spv_r_clause_on(spv_rand_problem *p,const spv_r_clause *c);
extern int spv_r_domain_on(spv_rand_problem *p,const spv_r_domain_record *d);
extern unsigned spv_r_array_find(spv_rand_problem *p,spv_v owner,unsigned field);
extern unsigned spv_r_unique_array(spv_rand_problem *p,spv_v owner,unsigned field);
extern void spv_r_unique(spv_rand_problem *p,unsigned n,const unsigned *items,unsigned guard,unsigned bits);
extern void spv_r_array_register(spv_rand_problem *p,spv_v owner,unsigned field,unsigned type,unsigned bits,int sign,int two,int active);
extern void spv_r_array_domain(spv_rand_problem *p,spv_v owner,unsigned field,unsigned n,const int64_t *lo,const int64_t *hi);
extern unsigned spv_r_array_element(spv_rand_problem *p,spv_v owner,unsigned field,unsigned index,int sign);
extern unsigned spv_r_array_lookup(const spv_rand_problem *p,const spv_r_expr *e,spv_v index);
extern spv_v spv_r_array_default(const spv_rand_problem *p,const spv_r_expr *e);
extern unsigned spv_r_array_item(spv_rand_problem *p,spv_v owner,unsigned field);
extern unsigned spv_r_reduction(spv_rand_problem *p,unsigned item,unsigned body,int op,unsigned bits,int sign);
extern unsigned spv_r_fold(spv_rand_problem *p,const unsigned *items,unsigned n,int op,unsigned bits,int sign);
extern unsigned spv_r_foreach_begin(spv_rand_problem *p,spv_v owner,unsigned field,unsigned guard);
extern void spv_r_foreach_end(spv_rand_problem *p);
extern int spv_r_mutable(const spv_r_leaf *v);
extern void spv_r_invalidate(spv_rand_problem *p);
extern spv_r_result spv_r_eval_depth(spv_rand_problem *p,unsigned id,unsigned depth);
extern spv_r_result spv_r_eval(spv_rand_problem *p,unsigned id);
extern void spv_r_invalidate(spv_rand_problem *p);
extern int spv_r_equal_value(spv_v a,spv_v b);
extern int spv_r_assign_expr(spv_rand_problem *p,unsigned id,spv_v value,unsigned depth);
extern int spv_r_enforce(spv_rand_problem *p,unsigned id,int truth,unsigned depth);
extern int spv_r_view_depth(spv_rand_problem *p,unsigned expr,spv_r_view *view,unsigned depth);
extern int spv_r_get_view(spv_rand_problem *p,unsigned expr,spv_r_view *view);
extern spv_v spv_r_view_value(spv_rand_problem *p,unsigned expr,spv_v raw,unsigned depth);
extern spv_r_int spv_r_number(spv_v v,int sign);
extern spv_r_int spv_r_domain_number(int64_t bits,unsigned width,int sign);
extern int spv_r_span_add(spv_rand_problem *p,spv_r_spans *s,spv_r_int lo,spv_r_int hi,uint64_t weight);
extern int spv_r_int_cmp(const void *a,const void *b);
extern int spv_r_normalize(spv_rand_problem *p,spv_r_spans *s,int weighted);
extern int spv_r_intersect(spv_rand_problem *p,spv_r_spans *domain,const spv_r_spans *with);
extern int spv_r_view_range(spv_rand_problem *p,spv_r_view view,int sign,spv_r_int lo,spv_r_int hi,uint64_t weight,spv_r_spans *out);
extern int spv_r_depends_depth(spv_rand_problem *p,unsigned expr,unsigned leaf,unsigned depth);
extern int spv_r_depends(spv_rand_problem *p,unsigned expr,unsigned leaf);
extern int spv_r_range_target(spv_rand_problem *p,unsigned id,unsigned leaf,unsigned depth);
extern int spv_r_numeric_range(spv_rand_problem *p,unsigned width,int sign,spv_r_int lo,spv_r_int hi,spv_r_spans *out);
extern int spv_r_ring_span(spv_rand_problem *p,spv_r_int lo,spv_r_int hi,spv_r_int mod,spv_r_spans *out);
extern int spv_r_small_domain(const spv_r_spans *domain);
extern int spv_r_raw_preimage(spv_rand_problem *p,unsigned id,unsigned leaf,const spv_r_spans *allowed,spv_r_spans *out,int *wait,unsigned depth);
extern void spv_r_edge_add(spv_rand_problem *p,unsigned before,unsigned after);
extern void spv_r_order(spv_rand_problem *p,unsigned before,unsigned after);
extern int spv_r_guard(spv_rand_problem *p,unsigned guard);
extern int spv_r_inside_check(spv_rand_problem *p,spv_r_clause *c,int final);
extern int spv_r_domain_check(spv_rand_problem *p,spv_r_domain_record *d,int final);
extern int spv_r_dist_error(spv_rand_problem *p,const char *message);
extern spv_r_result spv_r_state_eval_mode(spv_rand_problem *p,unsigned expr,int mode);
extern spv_r_result spv_r_state_eval(spv_rand_problem *p,unsigned expr);
extern int spv_r_dist_guard(spv_rand_problem *p,spv_r_clause *c);
extern uint64_t spv_r_gcd(uint64_t a,uint64_t b);
extern int spv_r_dist_prepare(spv_rand_problem *p,spv_r_clause *c);
extern int spv_r_dist_check(spv_rand_problem *p,spv_r_clause *c,int final);
extern int spv_r_clause_reads(spv_rand_problem *p,const spv_r_clause *c,unsigned leaf);
extern int spv_r_cycle_choose(spv_rand_problem *p,spv_r_cycle_record *cycle);
extern void spv_r_cycle_commit(spv_rand_problem *p);
extern int spv_r_propagate(spv_rand_problem *p,int final,int *changed);
extern int spv_r_boolean_domain(spv_rand_problem *p,unsigned expr,unsigned leaf,int truth,spv_r_spans *domain,int *wait,unsigned depth);
extern int spv_r_shift_mask(spv_rand_problem *p,unsigned id,unsigned leaf,unsigned *bits,int *wait,unsigned depth);
extern int spv_r_leaf_domain(spv_rand_problem *p,unsigned leaf,spv_r_spans *domain,int *wait);
extern int spv_r_assignment_target(spv_rand_problem *p,unsigned expr,unsigned leaf,unsigned depth);
extern int spv_r_derived_depth(spv_rand_problem *p,unsigned expr,unsigned leaf,const spv_r_spans *domain,unsigned depth);
extern int spv_r_derived(spv_rand_problem *p,unsigned leaf,const spv_r_spans *domain);
extern int spv_r_order_ready(spv_rand_problem *p,unsigned leaf);
extern int spv_r_full_domain(const spv_r_spans *domain,unsigned bits);
extern int spv_r_sample(spv_rand_problem *p,unsigned leaf,const spv_r_spans *domain);
extern void spv_r_clear_cache(spv_rand_problem *p);
extern spv_v spv_r_snapshot(spv_rand_problem *p,unsigned expr);
extern unsigned spv_r_fixed_element(spv_rand_problem *p,unsigned source,unsigned index,int left,int right,unsigned bits,int sign,int two,int candidate);
extern int spv_r_attempt(spv_rand_problem *p,int first_trial);
extern int spv_r_feasible(spv_rand_problem *p);
extern int spv_r_failed(spv_rand_problem *p);
extern int spv_r_null_error(spv_rand_problem *p);
extern int spv_r_diagnostic(spv_rand_problem *p);
extern int spv_r_solve_core(spv_rand_problem *p);
typedef struct {unsigned *map,loop,index;size_t n;unsigned item,value;} spv_r_clone;
extern unsigned spv_r_loop_extent(const spv_rand_problem *p,unsigned loop);
extern unsigned spv_r_loop_count(const spv_rand_problem *p,unsigned loop);
extern spv_r_clone spv_r_clone_begin(size_t n,unsigned loop,unsigned index);
extern unsigned spv_r_clone_expr(spv_rand_problem *p,spv_r_clone *ctx,unsigned id,unsigned depth);
extern void spv_r_clone_clause(spv_rand_problem *p,spv_r_clone *ctx,const spv_r_clause *old);
extern unsigned spv_r_loop_child(const spv_rand_problem *p,unsigned loop,unsigned ancestor);
extern void spv_r_expand_clauses(spv_rand_problem *p,const spv_r_clause *old,size_t first,size_t end,
                                 size_t base_ne,unsigned loop,unsigned index);
extern int spv_r_size_target(spv_rand_problem *p,unsigned expr);
extern void spv_r_check_size_dependency(spv_rand_problem *p,unsigned id,unsigned depth,int conditional);
extern void spv_r_check_deferred_soft(spv_rand_problem *p,const spv_r_clause *c);
extern void spv_r_array_leaves(spv_rand_problem *p);
extern void spv_r_array_orders(spv_rand_problem *p,size_t original);
extern int spv_r_size_prerequisite(spv_rand_problem *p,unsigned array,unsigned leaf);
extern void spv_r_size_guards(spv_rand_problem *p);
extern void spv_r_array_expand(spv_rand_problem *p);
extern int spv_r_independent_size(spv_rand_problem *p,unsigned size);
extern int spv_r_reduction_sizes(spv_rand_problem *p);
extern int spv_r_solve(spv_rand_problem *p);
extern const char *spv_r_failure(spv_rand_problem *p);
extern spv_v spv_r_packed_candidate(spv_rand_problem *p,size_t first,int *changed);
extern spv_v spv_r_value(spv_rand_problem *p,spv_v owner,unsigned field);
extern size_t spv_r_graph_index(spv_rand_graph *graph,spv_v owner);
extern void spv_r_stage(spv_rand_problem *p,spv_rand_graph *graph);
extern void spv_randomize_null(void);
typedef struct {uint64_t value,care,x,z;unsigned symbol;} spv_cover_alphabet;
typedef struct {unsigned field,states;const unsigned *edges;const unsigned char *accept,*pending;} spv_cover_transition;
typedef struct spv_cover_history {unsigned *states,n,sampled;} spv_cover_history;
extern size_t spv_cover_history_states;
typedef struct {unsigned first,members;const unsigned *slots;unsigned n;const unsigned char *unbounded;double real_interval;} spv_cover_partition;
typedef struct {const unsigned *slots;unsigned n,crossed,width,prepopulated,role;const unsigned char *real;double interval;} spv_cover_open;
typedef struct {unsigned first,bins,eligible;uint64_t weight,at_least,type_weight;const spv_cover_alphabet *alphabet;unsigned alphabet_n,symbols,unknown_symbol;const spv_cover_transition *transitions;unsigned transition_n,goal,type_goal,archive_exclusions,signed_bounds,local_threshold;const spv_cover_partition *partitions;unsigned partition_n;const spv_cover_open *open;unsigned open_first,open_n,indexed_first,indexed_n;} spv_cover_point;
typedef struct {const unsigned *bins;unsigned n;} spv_cover_set;
typedef struct {spv_cover_set dimensions[8];} spv_cover_box;
typedef struct {const char *low,*high;} spv_cover_cross_interval;
enum {SPV_SELECTOR_EMPTY,SPV_SELECTOR_ALL,SPV_SELECTOR_NAMES,SPV_SELECTOR_VALUES,
    SPV_SELECTOR_NOT,SPV_SELECTOR_AND,SPV_SELECTOR_OR,SPV_SELECTOR_TUPLE_SET,SPV_SELECTOR_ARCHIVE_TUPLE_SET};
typedef struct {const spv_cover_cross_interval *spans;unsigned n;} spv_cover_tuple_domain;
typedef struct {unsigned op,axis;spv_cover_set candidates;const spv_cover_cross_interval *intervals;unsigned nintervals;
    const char *const *tuples;unsigned ntuples,matches,queue_slot;} spv_cover_selector;
typedef struct {const char *values[8];} spv_cover_cross_witness;
typedef struct {spv_cover_cross_witness *rows;char *digits;unsigned n,present;} spv_cover_cross_queue;
extern size_t spv_cover_cross_queue_rows,spv_cover_cross_queue_bytes;
typedef struct {unsigned field,role;const char *name;const spv_cover_box *boxes;unsigned nboxes;const spv_cover_selector *program;unsigned program_n;} spv_cover_cross_bin;
enum {SPV_CROSS_FIXED=1,SPV_CROSS_PRUNED=2,SPV_CROSS_OPEN=3,SPV_CROSS_INTERSECT=4,SPV_CROSS_OPEN_INTERSECT=5,
    SPV_CROSS_BOOLEAN=6,SPV_CROSS_OPEN_BOOLEAN=7};
typedef struct {spv_cover_box *boxes;size_t n,cap,members;} spv_cover_cross_region;
typedef struct {spv_cover_cross_region claimed,*effective;} spv_cover_cross_boolean;
typedef struct {unsigned dimensions,points[8];uint64_t eligible;const spv_cover_cross_bin *selected;unsigned nselected;const spv_cover_box *claimed;unsigned nclaimed;uint64_t weight,at_least,type_weight;unsigned suppress_auto,goal,type_goal,local_threshold,archive_fixed;const spv_cover_cross_interval *filter;unsigned filter_axis,filter_n,filter_negated;const spv_cover_tuple_domain *tuple_axes[8];} spv_cover_cross;
typedef struct {spv_eval target,iff;unsigned kind,owned;} spv_cover_event;
typedef struct {const unsigned *slots;unsigned n,role,pruned,partitioned;} spv_cover_realized_bin;
enum {SPV_COVER_OPTION_WEIGHT,SPV_COVER_OPTION_GOAL,SPV_COVER_OPTION_AT_LEAST,
    SPV_COVER_OPTION_MERGE_INSTANCES=2,SPV_COVER_OPTION_DISTRIBUTE_FIRST};
typedef struct {uint32_t values[3];unsigned mask;} spv_cover_options;
typedef struct {spv_v value;unsigned present;} spv_cover_comment;
typedef struct {const spv_cover_point *points;unsigned npoints,bins,owner,per_instance;const spv_cover_cross *crosses;unsigned ncrosses,event_group;spv_v (*sample)(spv_v,spv_v*,spv_reference*);const unsigned char *eligible;unsigned strobe;const spv_cover_event *named_events;unsigned named_event_n,point_bins;uint64_t weight;unsigned merge_instances,get_inst_coverage,policy,arguments;const unsigned char *argument_refs;uint64_t type_weight;unsigned constructed_n;spv_v (*construct)(spv_v,spv_v*,spv_reference*);const spv_cover_realized_bin *realized_bins;unsigned goal,type_goal;spv_cover_options *type_options;uint64_t at_least;unsigned strict_scores,open_n;
    unsigned base,has_derived;const unsigned *base_items;const char *initial_name;size_t initial_name_len;
    unsigned distribute_first;
    spv_cover_comment *comments;
    unsigned indexed_n,cross_queue_n;
} spv_cover_desc;
typedef struct {unsigned cross;uint64_t tuple,hits;unsigned char overflow;} spv_cover_tuple;
typedef struct spv_cover_sparse {spv_cover_tuple *rows;size_t n,cap;size_t *index,index_cap;} spv_cover_sparse;
extern spv_cover_desc *spv_cover_types;
typedef struct {spv_v low,high;unsigned empty;} spv_cover_bound;
typedef struct {spv_cover_bound *bounds;size_t n,cap;} spv_cover_interval_set;
typedef struct {spv_v value;uint64_t hits,high,prefix_high;unsigned overflow,eligible,cross_name;unsigned char edge;spv_cover_interval_set effective;} spv_cover_open_member;
typedef struct {spv_cover_open_member *members;size_t n,cap;unsigned role,real;} spv_cover_open_set;
typedef struct {size_t end;uint64_t hits;unsigned overflow;} spv_cover_indexed_member;
typedef struct {spv_cover_indexed_member *members;size_t n;spv_v *values;size_t nvalues;} spv_cover_indexed_set;
typedef struct {unsigned type;uint64_t *hits;unsigned char *overflow;spv_cover_sparse crosses;spv_v name;unsigned name_origin;spv_cover_bound *constructed;spv_cover_options *options;spv_cover_interval_set *effective,*partitioned;spv_cover_open_set *open;spv_cover_set *filtered;spv_cover_comment *comments;spv_cover_cross_boolean *boolean_crosses;spv_cover_indexed_set *indexed;spv_cover_cross_queue *cross_queues;} spv_cover_archive;
extern spv_cover_archive *spv_cover_archives;
extern size_t spv_cover_archive_n,spv_cover_archive_cap;
extern size_t spv_cover_name_bytes,spv_cover_query_work;
extern size_t spv_cover_comment_slots,spv_cover_comment_bytes;
extern int spv_coverage_enabled;
extern int spv_cover_effective_options;
extern int spv_cover_effective_type_options;
extern size_t spv_cover_option_slots,spv_cover_type_option_slots;
extern void spv_cover_options_enable(void);
extern void spv_cover_type_options_enable(void);
extern uint64_t *spv_statement_hits;
extern unsigned char *spv_statement_overflow;
extern unsigned spv_statement_n;
typedef struct {const char *path,*definition;unsigned parent,available;} spv_cov_access_module;
typedef struct {unsigned module,kind;} spv_cov_access_site;
typedef struct {unsigned kind,first,second,mode;} spv_cov_access_unit;
extern const spv_cov_access_module *spv_cov_access_modules;
extern const spv_cov_access_site *spv_cov_access_sites;
extern const spv_cov_access_unit *spv_cov_access_units;
extern unsigned spv_cov_access_module_n,spv_cov_access_site_n,spv_cov_access_unit_n;
extern unsigned char *spv_cov_access_selected,*spv_cov_access_stopped,*spv_cov_access_toggle_seen;
extern unsigned char *spv_cov_access_imported;
extern const unsigned *spv_coverage_metrics;
extern const unsigned **spv_toggle_sites;
extern void spv_statement_hit(unsigned);
extern void spv_coverage_metrics_setup(const unsigned *metrics);
extern void spv_toggle_register(unsigned signal,const unsigned *sites);
extern void spv_toggle_commit(unsigned signal,spv_v old,spv_v value);
extern size_t spv_coverage_archived_bins;
extern size_t spv_coverage_archived_bounds;
extern size_t spv_coverage_bound_digits;
extern size_t spv_coverage_effective_bounds;
extern size_t spv_coverage_wide_effective_digits;
extern size_t spv_coverage_filter_slots;
extern size_t spv_coverage_boolean_boxes,spv_coverage_boolean_members,spv_coverage_boolean_slots;
extern size_t spv_cover_live_rows,spv_cover_archived_rows;
enum {SPV_ANALYTICS_SERIES=1024,SPV_ANALYTICS_INDEX=2048,SPV_ANALYTICS_VALUES=8192,
      SPV_ANALYTICS_VALUE_INDEX=16384,SPV_ANALYTICS_HITS=4096,SPV_ANALYTICS_CHECKPOINTS=128};
typedef struct {
    size_t archive;
    unsigned item,width,sign,is_bin;
    uint64_t counts[17];
    unsigned char overflow[17];
} spv_histogram;
typedef struct {
    size_t archive;
    uint64_t value,hits;
    unsigned item,width,sign,is_bin,unknown,overflow;
} spv_analytics_value;
typedef struct {size_t archive;unsigned item,kind;uint64_t tick,tuple;} spv_analytics_hit;
typedef struct {uint64_t covered,eligible,hits;int overflow;} spv_analytics_metric;
typedef struct {uint64_t tick;spv_analytics_metric metrics[10];} spv_analytics_checkpoint;
extern int spv_analytics_enabled,spv_analytics_exact,spv_analytics_hist_cut,spv_analytics_hit_cut,spv_analytics_precision;
extern size_t spv_analytics_n,spv_analytics_value_n,spv_analytics_hit_n,spv_analytics_checkpoint_n;
extern spv_histogram *spv_analytics_hist;
extern unsigned spv_analytics_index[SPV_ANALYTICS_INDEX];
extern unsigned spv_analytics_value_index[SPV_ANALYTICS_VALUE_INDEX];
extern spv_analytics_value *spv_analytics_values;
extern spv_analytics_hit *spv_analytics_hits;
extern spv_analytics_checkpoint *spv_analytics_checkpoints;
extern const char ***spv_analytics_point_ids;
extern const char **spv_analytics_expression_ids;
extern const char *const spv_analytics_names[];
extern void spv_coverage_analytics_setup(const char ***points,int precision);
extern void spv_coverage_expression_values_setup(const char **expressions);
extern uint64_t spv_analytics_mix(uint64_t x);
extern void spv_analytics_exact_observe(size_t archive,unsigned item,unsigned is_bin,spv_v value,unsigned sign);
extern void spv_coverage_expression_value(unsigned item,spv_v value,unsigned sign);
extern void spv_cover_value_observe(spv_v group,unsigned item,unsigned is_bin,spv_v value,unsigned sign);
extern void spv_analytics_record_hit(size_t archive,unsigned item,unsigned kind,uint64_t tuple);
extern void spv_analytics_destroy(void);
enum { SPV_MCDC_ROWS=100000, SPV_MCDC_INDEX=262144 };
typedef struct {unsigned decision,pattern,outcome,overflow;uint64_t hits;} spv_mcdc_vector;
extern spv_mcdc_vector *spv_mcdc_vectors;
extern size_t spv_mcdc_n,spv_mcdc_cap;
extern unsigned *spv_mcdc_index;
extern const char **spv_mcdc_ids;
extern const unsigned char *spv_mcdc_arities;
extern unsigned spv_mcdc_decisions;
extern void spv_mcdc_setup(const char **ids,const unsigned char *arities,unsigned decisions);
extern unsigned spv_mcdc_digit(spv_v value);
extern void spv_mcdc_atom(unsigned *pattern,unsigned ordinal,spv_v value);
extern void spv_mcdc_observe(unsigned decision,unsigned pattern,spv_v value);
extern void spv_mcdc_destroy(void);
extern unsigned spv_cover_require(spv_v,unsigned);
extern unsigned spv_cover_instance_target(spv_v,unsigned*,unsigned*);
extern void spv_cover_hit(spv_v,unsigned);
extern void spv_cover_illegal(const char *);
typedef struct spv_cover_observer {uint64_t generation;spv_subscription *subscriptions;size_t n,cap;int pending,sampled;uint64_t sampled_time;} spv_cover_observer;
typedef struct {unsigned object,watch;uint64_t generation;spv_eval iff;} spv_cover_observation;
typedef struct {spv_cover_observation *rows;size_t n,cap;} spv_cover_batch;
typedef struct {unsigned object;uint64_t generation;spv_v event;spv_eval iff;unsigned kind,owner;} spv_cover_named;
extern spv_cover_named *spv_cover_named_events;
extern size_t spv_cover_named_n,spv_cover_named_cap;
extern spv_cover_batch spv_cover_postponed;
extern int spv_cover_in_postponed;
extern uint64_t spv_cover_observer_sequence;
extern size_t spv_cover_subscription_n;
extern unsigned spv_cover_callback_depth;
extern size_t spv_cover_callback_work;
extern int spv_edge(spv_v,spv_v,int);
extern void spv_cover_forget(unsigned id);
extern void spv_cover_subscribe(spv_v group,unsigned type);
extern void spv_cover_capture(spv_cover_batch *batch,unsigned id);
extern void spv_cover_dispatch(spv_cover_batch *batch);
extern void spv_cover_capture_named(spv_cover_batch *batch,spv_v event);
extern void spv_cover_capture_clock(spv_cover_batch *batch,unsigned clock);
extern void spv_finish_notification(spv_cover_batch *);
extern void spv_cover_block_event(unsigned block,unsigned begin,spv_v owner);
extern void spv_cover_postponed_sample(void);
extern void spv_cover_observers_destroy(void);
extern int spv_cover_active(spv_v group,unsigned item);
extern void spv_cover_control(spv_v group,unsigned type,unsigned item,int enabled);
extern void spv_cover_set_name(spv_v group,unsigned type,spv_v name,unsigned origin);
extern spv_v spv_cover_get_name(spv_v group,unsigned type);
extern int spv_cover_local_threshold(const spv_cover_desc *desc,unsigned item);
extern uint64_t spv_cover_option(const spv_cover_desc *desc,const spv_cover_archive *archive,unsigned item,unsigned option);
extern spv_cover_archive *spv_cover_option_owner(spv_v group,unsigned type,unsigned item,unsigned option);
extern spv_v spv_cover_option_get(spv_v group,unsigned type,unsigned item,unsigned option);
extern spv_v spv_cover_option_set(spv_v group,unsigned type,unsigned item,unsigned option,spv_v value);
extern uint64_t spv_cover_type_option(const spv_cover_desc *desc,unsigned item,unsigned option);
extern spv_cover_desc *spv_cover_type_option_owner(unsigned type,unsigned item,unsigned option);
extern spv_v spv_cover_type_option_get(unsigned type,unsigned item,unsigned option);
extern unsigned spv_cover_distribute_first(unsigned type);
extern spv_v spv_cover_receiver_type_option_get(spv_v group,unsigned type,unsigned item,unsigned option);
extern spv_v spv_cover_type_option_set(unsigned type,unsigned item,unsigned option,spv_v value);
extern spv_v spv_cover_receiver_type_option_set(spv_v group,unsigned type,unsigned item,unsigned option,spv_v value);
extern spv_cover_comment **spv_cover_comment_owner(spv_v group,unsigned *type,unsigned *item,int type_scope);
extern unsigned spv_cover_comment_slot(unsigned type,unsigned item);
extern spv_v spv_cover_comment_get(spv_v group,unsigned type,unsigned item,int type_scope);
extern spv_v spv_cover_comment_set(spv_v group,unsigned type,unsigned item,int type_scope,spv_v value);
extern void spv_cover_comment_drop(spv_cover_comment *rows,unsigned type);
extern int spv_cover_merged_type(const spv_cover_desc *desc);
extern size_t spv_cover_tuple_hash(unsigned cross,uint64_t tuple);
typedef struct {uint64_t *keys;size_t n,cap;unsigned *index;size_t index_cap;} spv_cover_id_table;
typedef struct {unsigned type,family;spv_v value;size_t hash;} spv_cover_open_name;
extern struct {spv_cover_open_name *names;size_t n,cap;unsigned *index;size_t index_cap;} spv_cover_open_names;
extern spv_cover_id_table spv_cover_open_tuples;
extern unsigned spv_cover_open_name_intern(unsigned type,unsigned family,spv_v value);
extern unsigned spv_cover_bin_rank(const spv_cover_desc *desc,spv_cover_point point,unsigned bin);
extern unsigned spv_cover_bin_at(const spv_cover_desc *desc,spv_cover_point point,unsigned rank);
extern void spv_cover_sparse_hit(spv_cover_sparse *s,unsigned cross,uint64_t tuple,size_t *budget);
extern int spv_cover_box_match(const spv_cover_box *box,const spv_cover_cross *cross,unsigned resolved_axis,const unsigned char *matched,
        const unsigned *open_matched,uint64_t *work);
extern int spv_cover_boolean_tuple(const spv_cover_cross_region *region,const unsigned *names,unsigned dims,uint64_t *work);
extern int spv_cover_box_contains(const spv_cover_box *box,const spv_cover_cross *cross,const spv_cover_desc *desc,const unsigned *cursor,uint64_t *work);
extern void spv_cover_cross_sample(spv_v group,unsigned type,const unsigned char *matched,const unsigned char *enabled,
        const unsigned char *selected_enabled,const unsigned *open_matched);
extern void spv_statement_hit(unsigned site);
extern void spv_cov_access_setup(const spv_cov_access_module *modules,unsigned module_n,
        const spv_cov_access_site *sites,unsigned site_n,const spv_cov_access_unit *units,unsigned unit_n);
extern int spv_cov_access_selected_site(unsigned site,unsigned kind);
extern spv_v spv_cov_access(unsigned query,spv_v operation,spv_v kind_value,spv_v scope_value,unsigned target,
        const char *path,spv_v name);
extern void spv_coverage_value_hit(spv_v value,unsigned zero,unsigned one,unsigned unknown);
typedef struct {uint64_t encoding;unsigned counter;} spv_fsm_state;
typedef struct {uint64_t source,target;unsigned counter;} spv_fsm_arc;
typedef struct {unsigned signal,width,states,arcs;const spv_fsm_state *state;const spv_fsm_arc *arc;unsigned diagnostics[7],next_signal;} spv_fsm_model;
extern const spv_fsm_model *spv_fsm_models;
extern unsigned spv_fsm_n;
extern unsigned char *spv_fsm_next_origin;
extern void spv_coverage_fsm_setup(const spv_fsm_model *models,unsigned n);
extern spv_update spv_fsm_update(spv_update update,unsigned model,unsigned origin);
extern int spv_fsm_endpoint(const spv_fsm_model *model,spv_v value,unsigned unknown,unsigned outside);
extern void spv_fsm_observe(unsigned f,spv_v source,spv_v destination,unsigned origin);
extern void spv_fsm_commit(spv_update update,spv_v before,spv_v after);
extern unsigned spv_cover_require(spv_v group,unsigned type);
extern unsigned spv_cover_instance_target(spv_v group,unsigned *type,unsigned *item);
extern spv_v spv_cover_sample_dispatch(spv_v group,unsigned type,spv_v *arguments,spv_reference *references);
extern unsigned spv_cover_construct_dispatch(unsigned type,spv_v owner);
extern void spv_cover_defaults(spv_v group);
extern void spv_cover_arguments_trace(spv_v);
extern void spv_cover_arguments_new(spv_v,spv_v*,spv_reference*);
extern spv_v spv_cover_argument(spv_v,unsigned);
extern void spv_cover_constructed_finalize(unsigned type,size_t archive);
extern void spv_cover_boolean_build(unsigned type,size_t archive);
extern void spv_cover_trace(spv_v group);
extern spv_v spv_cover_new(unsigned type,spv_v owner,spv_v *arguments,spv_reference *references);
extern uint64_t spv_cover_real_key(double value);
extern uint32_t spv_cover_shortreal_key(double value);
extern int spv_cover_match(spv_v value,spv_v low,spv_v high,int range,int sign);
extern spv_cover_bound *spv_cover_constructed_bound(spv_v group,unsigned index);
extern void spv_cover_charge_bound_digits(unsigned width,size_t n);
extern void spv_cover_constructed_set(spv_v group,unsigned index,spv_v low,spv_v high,int range,int sign,int allow_empty);
extern int spv_cover_constructed_match(spv_v group,unsigned index,spv_v value,int range,int sign);
extern void spv_cover_effective_append(spv_cover_interval_set *out,spv_cover_bound bound);
extern void spv_cover_cut(spv_cover_interval_set *input,spv_cover_bound cut,int sign,size_t *work);
extern size_t spv_cover_declared_n(const spv_cover_archive *a,const spv_cover_realized_bin *shape,unsigned bin);
extern spv_cover_bound spv_cover_declared_bound(const spv_cover_archive *a,const spv_cover_realized_bin *shape,unsigned bin,size_t ordinal);
extern size_t spv_cover_partition_size(spv_cover_bound span,uint64_t bias,size_t remaining);
extern size_t spv_cover_open_candidate_count(size_t *used,size_t *group_used,size_t amount);
extern size_t spv_cover_open_range_candidates(spv_cover_bound b,int sign,size_t *used,size_t *group_used);
extern spv_v spv_cover_open_range_value(spv_cover_bound b,size_t offset,int sign);
extern void spv_cover_open_insert(spv_v group,unsigned family,spv_v value,int real);
typedef struct {spv_v value;size_t ordinal;} spv_cover_materialized_item;
typedef struct {spv_cover_materialized_item *items;size_t n,cap;} spv_cover_materialized_items;
extern void spv_cover_materialized_push(spv_cover_materialized_items *items,spv_v value,size_t ordinal);
extern void spv_cover_materialized_store(spv_v group,unsigned first,unsigned members,
        size_t examined,int distribute_first,spv_cover_materialized_items *items);
extern unsigned spv_cover_indexed_size(spv_v value,int sign);
extern void spv_cover_indexed_store(spv_v group,unsigned family,unsigned members,size_t examined,
        int distribute_first,spv_cover_materialized_items *items);
extern int spv_cover_indexed_observe(spv_v group,unsigned family,spv_v value,int count);
extern int spv_cover_open_order(const void *left,const void *right);
extern double spv_cover_real_from_key(spv_v);
extern void spv_cover_open_real_add(spv_cover_open_set *set,spv_v low,uint64_t high,unsigned char edge,size_t *work);
extern void spv_cover_open_build(spv_cover_archive *a,const spv_cover_open *shape,unsigned index,int sign,size_t *work);
extern int spv_cover_open_find(const spv_cover_open_set *set,spv_v value,size_t *cursor);
extern int spv_cover_open_next(const spv_cover_open_set *set,spv_v value,size_t *cursor,size_t *work,size_t *found);
extern int spv_cover_open_set_contains(const spv_cover_open_set *set,spv_v value,size_t *work);
extern int spv_cover_open_contains(spv_v group,unsigned family,spv_v value,size_t *work);
extern int spv_cover_cut_role(unsigned role,unsigned cut);
extern unsigned spv_cover_open_observe(spv_v group,unsigned pi,unsigned family,spv_v value,size_t *work,const char *illegal);
extern double spv_cover_real_from_key(spv_v value);
extern void spv_cover_partition_real(spv_cover_archive *a,const spv_cover_partition *part);
extern void spv_cover_partition_build(spv_cover_archive *a,const spv_cover_partition *part,int sign);
extern void spv_cover_constructed_finalize(unsigned type,size_t archive);
extern int spv_cover_effective_match(spv_v group,unsigned bin,spv_v value,int sign);
extern int spv_cover_materialized_contains(spv_v group,unsigned first,unsigned members,spv_v value);
extern int spv_cover_domain_match(spv_v sample,uint64_t value,uint64_t care,uint64_t x,uint64_t z);
extern int spv_cover_transition_sample(spv_v group,unsigned point,spv_v value,unsigned char *hits,unsigned fallback);
extern void spv_cover_hit(spv_v group,unsigned field);
extern void spv_cover_illegal(const char *name);
extern uint64_t spv_cover_add(uint64_t a,uint64_t b);
extern void spv_cover_query_charge(size_t work);
extern uint64_t spv_cover_threshold(unsigned type,size_t instance,unsigned item);
extern uint64_t spv_cover_archive_hits(unsigned type,size_t instance,unsigned bin);
extern int spv_cover_archive_eligible(unsigned type,size_t instance,unsigned bin);
extern int spv_cover_cross_queue_order(const void *left,const void *right);
extern void spv_cover_cross_queue_freeze(spv_v group,unsigned slot,spv_v source,unsigned dims,
        const unsigned *widths,unsigned four_states);
extern void spv_cover_cross_region_drop(spv_cover_cross_region *region,unsigned dims);
extern spv_cover_set spv_cover_copy_axis(spv_cover_set axis);
extern spv_cover_box spv_cover_copy_box(const spv_cover_box *box,unsigned dims);
extern int spv_cover_box_nonempty(const spv_cover_box *box,unsigned dims);
extern void spv_cover_boolean_union(spv_cover_cross_region *dest,spv_cover_cross_region *source,unsigned dims);
extern spv_cover_cross_region spv_cover_boolean_intersect(const spv_cover_cross_region *lhs,
        const spv_cover_cross_region *rhs,unsigned dims);
extern spv_cover_box spv_cover_boolean_universe(unsigned type,size_t archive,const spv_cover_cross *cross);
extern int spv_cover_boolean_member(const spv_cover_desc *desc,const spv_cover_archive *a,const spv_cover_point *point,
        const spv_cover_selector *op,unsigned name,size_t *work);
extern void spv_cover_tuple_bits(spv_v value,char *bits);
extern int spv_cover_tuple_order(const char *a,const char *b,unsigned sign);
extern int spv_cover_tuple_text_order(const void *a,const void *b);
extern int spv_cover_tuple_span(const char *low,const char *high,unsigned sign,
        const char *value,const char *const *projection,unsigned n);
extern int spv_cover_tuple_member(const spv_cover_desc *desc,const spv_cover_archive *a,
        const spv_cover_cross *cross,unsigned d,unsigned name,
        const char *value,const char *const *projection,unsigned n);
extern void spv_cover_boolean_tuple_set(spv_cover_cross_region *result,const spv_cover_desc *desc,
        const spv_cover_archive *a,const spv_cover_cross *cross,const spv_cover_selector *op,const spv_cover_box *world);
extern spv_cover_cross_region spv_cover_boolean_program(const spv_cover_desc *desc,const spv_cover_archive *a,
        const spv_cover_cross *cross,const spv_cover_cross_bin *bin,const spv_cover_box *world,size_t *work);
extern void spv_cover_boolean_charge(const spv_cover_cross_region *r);
extern void spv_cover_boolean_build(unsigned type,size_t archive);
extern int spv_cover_open_domain_order(const void *left,const void *right);
extern void spv_cover_open_measure(unsigned type,size_t instance,unsigned family,uint64_t threshold,int raw,
        uint64_t *covered,uint64_t *eligible,uint64_t *hits,int *overflow);
extern void spv_cover_sparse_accumulate(spv_cover_sparse *s,spv_cover_tuple row,size_t *budget);
extern void spv_cover_indexed_measure(unsigned type,size_t instance,unsigned family,uint64_t threshold,
        uint64_t *covered,uint64_t *eligible);
extern spv_v spv_cover_measure(unsigned type,size_t instance,unsigned point,uint64_t *covered,uint64_t *total,int type_score);
extern spv_v spv_cover_type_measure(unsigned type,unsigned point,uint64_t *covered,uint64_t *total,size_t *population);
extern spv_v spv_cover_query_result(spv_v result,uint32_t *covered,uint32_t *total,uint64_t c,uint64_t n);
extern spv_v spv_cover_type_query(unsigned type,unsigned point,uint32_t *covered,uint32_t *total);
extern spv_v spv_cover_receiver_type_query(spv_v group,unsigned type,unsigned point,uint32_t *covered,uint32_t *total);
extern spv_v spv_cover_query(spv_v group,unsigned type,unsigned point,uint32_t *covered,uint32_t *total);
extern spv_v spv_cover_global_query(void);
extern void spv_cover_counters_destroy(void);
extern void spv_queue(unsigned pid);
extern void spv_unsubscribe(unsigned pid);
extern int spv_edge(spv_v before,spv_v after,int edge);
extern void spv_notice_process(unsigned pid);
extern void spv_notice_watch(unsigned id,spv_cover_batch *batch);
extern void spv_notice_fallback(unsigned kind,spv_cover_batch *batch);
extern int spv_notice_order(const void *a,const void *b);
extern int spv_notice_live(spv_notice notice);
extern void spv_evaluate_notice(spv_notice notice);
extern void spv_dispatch_notices(void);
extern void spv_finish_notification(spv_cover_batch *batch);
extern void spv_notify(void);
extern void spv_notify_local(void);
extern void spv_notify_field(unsigned field);
extern void spv_notify_time(void);
extern void spv_changed(unsigned signal,uint64_t changed_bits);
extern void spv_changed_from(unsigned signal,spv_v old,spv_v value);
extern void spv_subscribe(unsigned pid,unsigned group);
extern void spv_subscribe_pure(unsigned pid,unsigned group);
extern int64_t spv_offset(spv_v index,int sign,int left,int right,unsigned stride,unsigned width,int mode,int unpacked_element);
extern int64_t spv_min(int64_t a,int64_t b);
extern int64_t spv_max(int64_t a,int64_t b);
extern spv_v spv_bounded_select(spv_v value,int64_t offset,unsigned width,int64_t lower,int64_t upper);
extern void spv_local_store_impl(spv_v *target,int64_t offset,unsigned width,spv_v value,int64_t lower,int64_t upper,int notify);
extern void spv_local_store(spv_v *target,int64_t offset,unsigned width,spv_v value,int64_t lower,int64_t upper);
extern void spv_local_store_private(spv_v *target,int64_t offset,unsigned width,spv_v value,int64_t lower,int64_t upper);
extern spv_update spv_clip_update(unsigned signal,int64_t offset,unsigned width,spv_v value,int64_t lower,int64_t upper);
extern spv_update spv_object_update(spv_v owner,unsigned field,int64_t offset,unsigned width,spv_v value,int64_t lower,int64_t upper);
extern spv_sel *spv_sel_new(int map,int64_t index,spv_v key,spv_sel *next);
extern spv_sel *spv_sel_seq(spv_sel *next,int64_t index);
extern spv_sel *spv_sel_map(spv_sel *next,spv_v key);
extern void spv_sel_drop(spv_sel *sel);
extern void spv_update_destination_drop(spv_reference *destination);
extern void spv_update_destination_commit(spv_update update);
extern void spv_update_drop(spv_update *update);
extern spv_v spv_coll_apply(spv_v collection,spv_sel *sel,spv_update update);
extern spv_update spv_collection_update(unsigned signal,spv_v owner,unsigned field,spv_sel *sel,unsigned element_width,int64_t offset,unsigned width,spv_v value,int64_t lower,int64_t upper);
extern void spv_commit(spv_update update);
extern void spv_store(spv_update update,int nba);
extern void spv_store_packed(unsigned signal,int64_t offset,unsigned width,spv_v value,int nba);
extern void spv_store_whole(unsigned signal,unsigned width,spv_v value);
extern void spv_store_fixed_limb(unsigned signal,int64_t offset,unsigned width,spv_v value);
extern void spv_store_fixed_limb_bits(unsigned signal,int64_t offset,unsigned width,uint64_t bits);
extern spv_v spv_net_primitive_value(spv_v input,unsigned strength0,unsigned strength1);
extern spv_v spv_net_gate(spv_v input,spv_v control,unsigned invert,unsigned active,unsigned strength0,unsigned strength1,unsigned *ambiguity);
typedef struct {unsigned signal,bit;} spv_switch_node;
typedef struct {unsigned source,target,directed,resistive,enable,ready;} spv_switch_link;
typedef struct {int low,high;unsigned queued;} spv_switch_range;
typedef struct {unsigned char low0,low1,high0,high1;} spv_switch_masks;
extern spv_switch_node *spv_switch_nodes;
extern spv_switch_link *spv_switch_links;
extern spv_switch_range *spv_switch_ranges;
extern spv_switch_masks *spv_switch_masks_at;
extern unsigned *spv_switch_members,*spv_switch_queue;
extern unsigned spv_switch_head,spv_switch_tail,spv_switch_count;
extern void spv_net_resolve(unsigned);
extern unsigned spv_switch_control(spv_v control,unsigned active);
extern unsigned spv_switch_cmos(spv_v ncontrol,spv_v pcontrol);
extern spv_v spv_net_mos_value(spv_v input,unsigned enable,unsigned *ambiguity);
extern unsigned spv_switch_rank(int endpoint);
extern int spv_switch_reduce(int endpoint,unsigned resistive);
extern void spv_switch_push(unsigned node);
extern void spv_switch_origin(unsigned source,int low,int high);
extern void spv_switch_resolve(unsigned signal);
extern void spv_switch_set(unsigned id,unsigned enable);
extern void spv_switch_strength(const spv_signal *signal,unsigned word,uint64_t *low0,uint64_t *low1,uint64_t *high0,uint64_t *high1);
extern spv_word spv_net_strength_word(const spv_signal *signal,unsigned word);
extern void spv_net_resolve(unsigned id);
extern void spv_net_store(unsigned id,spv_update update);
typedef struct {size_t refs;spv_v value;} spv_cell;
extern spv_cell *spv_cell_new(spv_v value);
extern void spv_cell_hold(spv_cell *cell);
extern void spv_cell_drop(spv_cell *cell);
typedef struct spv_ref_binding spv_ref_binding;
typedef struct spv_reference {unsigned signal,object,field,width;int64_t offset,lower,upper;spv_v *local;spv_ref_binding *binding;spv_cell *cell;} spv_reference;
struct spv_ref_binding {
    size_t refs;int live,preserve;spv_reference root;spv_ref_binding *parent,*next;
    spv_sel selector;spv_element_id identity;spv_v value;
};
extern unsigned spv_ref_preserve_mode(unsigned preserve);
extern spv_v spv_ref_root_get(spv_reference ref);
extern int spv_ref_same_root(spv_reference ref,unsigned signal,unsigned object,unsigned field,spv_v *local);
extern void spv_ref_binding_hold(spv_ref_binding *binding);
extern void spv_ref_binding_drop(spv_ref_binding *binding);
extern spv_ref_binding *spv_ref_binding_new(spv_v value);
extern spv_ref_binding *spv_ref_root_binding(spv_reference ref);
extern void spv_ref_binding_update(spv_ref_binding *node,spv_v value,int preserve);
extern spv_ref_binding *spv_ref_before(unsigned signal,unsigned object,unsigned field,spv_v *local,spv_v old);
extern void spv_ref_after(spv_ref_binding *node,spv_v value);
extern void spv_net_store_fixed(unsigned driver,unsigned signal,unsigned offset,unsigned width,spv_v value);
extern void spv_run_port_copy(unsigned pid);
extern void spv_ref_mutate_local(spv_v *target,int64_t offset,unsigned width,spv_v value,int64_t lower,int64_t upper);
extern void spv_ref_mutate_store(spv_update update,int nba);
extern void spv_seq_owner_store(spv_v *owner,unsigned signal,int64_t index,unsigned width,spv_v rhs);
extern void spv_queue_owner_push(spv_v *owner,unsigned signal,spv_v item);
extern spv_v spv_queue_owner_pop(spv_v *owner,unsigned signal,int front);
extern void spv_ref_mutate_store(spv_update update,int nba);
extern void spv_ref_binding_write(spv_ref_binding *node,spv_v value,int preserve);
extern spv_ref_binding *spv_ref_child_binding(spv_ref_binding *parent,const spv_sel *selector);
extern spv_reference spv_ref_hold(spv_reference ref);
extern void spv_ref_drop(spv_reference *ref);
extern spv_v spv_ref_get(spv_reference ref);
extern spv_reference spv_ref_select(spv_reference ref,int64_t offset,unsigned width,int64_t lower,int64_t upper);
extern spv_reference spv_ref_bind(spv_reference base,spv_sel *sel,int64_t offset,unsigned width,int64_t lower,int64_t upper);
extern void spv_ref_set(spv_reference ref,int64_t offset,unsigned width,spv_v value,int64_t lower,int64_t upper);
extern void spv_ref_mutate_set(spv_reference ref,int64_t offset,unsigned width,spv_v value,int64_t lower,int64_t upper);
typedef struct {size_t count;spv_reference *refs;} spv_call_refs;
extern void spv_refs_drop(spv_call_refs *call);
typedef struct {size_t count;spv_v *values;} spv_call_values;
extern void spv_call_drop(spv_call_values *call);
extern void spv_update_destination_drop(spv_reference *destination);
extern void spv_update_destination_commit(spv_update update);
extern spv_update spv_bound_update(spv_reference ref,spv_v value);
extern spv_update spv_ref_update(spv_reference base,int64_t offset,unsigned width,spv_v value,int64_t lower,int64_t upper);
extern void spv_cover_arguments_trace(spv_v group);
extern void spv_cover_arguments_new(spv_v group,spv_v *arguments,spv_reference *references);
extern spv_v spv_cover_argument(spv_v group,unsigned argument);
typedef struct {unsigned locals,args,count,entry;void (*run)(unsigned,unsigned);void (*initial)(unsigned);void (*cleanup)(unsigned);} spv_task_desc;
typedef struct {size_t users;unsigned count;spv_v self,*args;spv_reference *refs;} spv_task_env;
typedef struct {
    unsigned type,parent,next,pc;spv_v self,*args;spv_reference *refs;spv_cell **locals;spv_task_env *env;
    uint64_t *count;spv_update *saved;
    size_t local_cap,count_cap,saved_cap;
} spv_task_frame;
extern spv_task_desc *spv_task_types;
extern spv_task_frame *spv_tasks;
extern size_t spv_task_n,spv_task_cap;
extern unsigned spv_task_free;
extern spv_task_frame *spv_task_require(unsigned id);
extern spv_v *spv_task_local(unsigned id,unsigned index);
extern spv_cell *spv_task_cell(unsigned id,unsigned index);
extern void spv_task_rebind(unsigned id,unsigned index,spv_v value);
extern void spv_task_release(unsigned id);
extern void spv_task_prepare(unsigned id,unsigned type);
extern void spv_task_scope_drop(unsigned *id);
extern unsigned spv_task_allocate(unsigned type);
extern unsigned spv_task_create(unsigned type,spv_v self,const spv_v *args,const spv_reference *refs,unsigned parent);
extern void spv_task_start(unsigned pid,unsigned type,spv_v self,const spv_v *args,const spv_reference *refs);
extern unsigned spv_task_clone(unsigned source,unsigned entry);
extern void spv_task_redirect(unsigned pid,unsigned id,unsigned type);
extern void spv_task_finish(unsigned pid,unsigned id);
extern spv_v *spv_task_returned_arguments(unsigned pid);
extern void spv_task_release_returned(unsigned pid);
extern void spv_task_save(unsigned id,unsigned slot,spv_update update);
extern void spv_task_commit_saved(unsigned id,unsigned slot);
extern void spv_execute(unsigned pid);
extern void spv_tasks_destroy(void);
typedef struct {unsigned parent,remaining,mode,name,next;int active;} spv_fork;
extern spv_fork *spv_forks;
extern size_t spv_fork_n,spv_fork_cap;
extern unsigned spv_fork_free;
extern unsigned spv_process_allocate(void);
extern void spv_init_process(unsigned id,unsigned pc,int continuous,void (*run)(unsigned));
extern void spv_process_recycle(unsigned pid);
extern void spv_launch_children(unsigned pid);
extern unsigned spv_fork_begin(unsigned parent,unsigned name);
extern void spv_fork_drop(unsigned id);
extern void spv_fork_spawn(unsigned parent,unsigned group,unsigned entry,unsigned frame);
extern int spv_fork_wait(unsigned pid,unsigned group,unsigned mode);
extern int spv_wait_fork(unsigned pid);
extern void spv_process_finish(unsigned pid);
extern void spv_process_kill(unsigned pid);
extern void spv_disable_fork(unsigned pid);
extern void spv_disable_named(unsigned name);
extern void spv_process_suspend(unsigned pid);
extern void spv_process_resume(unsigned pid);
extern int spv_process_await(unsigned waiter,unsigned target);
extern void spv_processes_destroy(void);
extern void spv_watches_destroy(void);
enum {SPV_IPC_MAILBOX=1,SPV_IPC_SEMAPHORE=2,SPV_IPC_PROCESS=3};
enum {SPV_IPC_PUT=1,SPV_IPC_GET=2,SPV_IPC_PEEK=3,SPV_IPC_KEYS=4,SPV_IPC_EVENT=5};
typedef struct {spv_v value;unsigned type;} spv_ipc_message;
typedef struct spv_named_event_link {spv_v owner;spv_eval iff;struct spv_named_event_link *next;} spv_named_event_link;
typedef struct {
    unsigned kind,head,tail,pid;uint64_t generation,keys;
    size_t bound,n,cap;spv_ipc_message *messages;
} spv_ipc_object;
typedef struct {
    unsigned kind,object,next,pid,type;uint64_t generation,keys;
    spv_v owner,value;spv_reference output;spv_named_event_link *events;
} spv_ipc_wait;
typedef struct {size_t refs;unsigned next;uint64_t revision,time;int triggered;} spv_named_event;
extern spv_ipc_object *spv_ipc_objects;
extern size_t spv_ipc_object_n,spv_ipc_object_cap;
extern spv_ipc_wait *spv_ipc_waits;
extern size_t spv_ipc_wait_n,spv_ipc_wait_cap;
extern unsigned *spv_event_waiters;
extern size_t spv_event_waiter_n,spv_event_waiter_cap;
extern size_t spv_simple_event_waiter_n;
extern spv_named_event *spv_named_events;
extern size_t spv_named_event_n,spv_named_event_cap;
extern unsigned spv_named_event_free;
extern spv_v *spv_event_nbas;
extern size_t spv_event_nba_n,spv_event_nba_cap;
extern int spv_ipc_destroying;
typedef struct {uint64_t generation,state;} spv_process_random;
extern spv_process_random *spv_process_randoms;
extern size_t spv_process_random_n,spv_process_random_cap;
extern unsigned spv_random_pid;
extern spv_process_random *spv_ipc_random_slot(unsigned pid);
extern void spv_ipc_rng_enter(unsigned pid);
extern void spv_ipc_rng_leave(unsigned pid);
extern void spv_ipc_rng_spawn(unsigned parent,unsigned child);
extern spv_ipc_object *spv_ipc_object_slot(unsigned id);
extern spv_ipc_object *spv_ipc_require(spv_v owner,unsigned kind);
extern uint64_t spv_ipc_count(spv_v value);
extern void spv_ipc_construct(spv_v owner,unsigned kind,spv_v count);
extern void spv_ipc_trace_object(unsigned id);
extern void spv_ipc_forget_object(unsigned id);
extern size_t spv_event_waiter_position(unsigned pid);
extern void spv_ipc_wait_drop(unsigned pid);
extern spv_ipc_wait *spv_ipc_wait_slot(unsigned pid);
extern int spv_ipc_live(spv_ipc_wait *wait);
extern void spv_ipc_block(unsigned pid,spv_v owner,unsigned kind,uint64_t keys,spv_v value,unsigned type,const spv_reference *output);
extern void spv_ipc_message_put(spv_ipc_object *object,spv_v value,unsigned type);
extern int spv_ipc_message_take(spv_ipc_object *object,const spv_reference *output,unsigned type,int peek);
extern void spv_ipc_pump(unsigned id);
extern int spv_mailbox_put(unsigned pid,spv_v owner,spv_v value,unsigned type,int blocking);
extern int spv_mailbox_take(unsigned pid,spv_v owner,spv_reference output,unsigned type,int peek,int blocking);
extern spv_v spv_mailbox_num(spv_v owner);
extern int spv_semaphore_get(unsigned pid,spv_v owner,spv_v count,int blocking);
extern void spv_semaphore_put(spv_v owner,spv_v count);
extern void spv_named_event_hold(unsigned id);
extern void spv_named_event_drop(unsigned id);
extern spv_v spv_named_event_new(void);
extern spv_named_event *spv_named_event_require(spv_v value);
extern spv_v spv_named_event_triggered(spv_v value);
extern spv_v spv_named_event_revision(spv_v value);
extern int spv_named_event_wait(unsigned pid,spv_v value,int persistent);
extern void spv_named_event_list_begin(unsigned pid);
extern void spv_named_event_list_add(unsigned pid,spv_v value,spv_eval iff);
extern void spv_named_event_list_clear(unsigned pid);
extern int spv_named_event_matches(unsigned pid,spv_v value);
extern void spv_named_event_trigger(spv_v value);
extern void spv_named_event_schedule(spv_v value);
extern int spv_ipc_nba(void);
extern spv_v spv_process_self(unsigned type);
extern spv_ipc_object *spv_process_identity(spv_v owner);
extern int spv_process_identity_live(spv_ipc_object *object);
extern spv_v spv_process_handle_status(spv_v owner);
extern void spv_process_handle_kill(spv_v owner);
extern void spv_process_handle_suspend(spv_v owner);
extern void spv_process_handle_resume(spv_v owner);
extern int spv_process_handle_await(unsigned pid,spv_v owner);
extern uint64_t spv_process_handle_random(spv_v owner);
extern void spv_process_handle_random_set(spv_v owner,uint64_t state);
extern void spv_process_handle_srandom(spv_v owner,spv_v seed);
extern spv_v spv_process_handle_get_randstate(spv_v owner);
extern void spv_process_handle_set_randstate(spv_v owner,spv_v value);
extern void spv_ipc_cancel(unsigned pid);
extern void spv_ipc_destroy(void);
extern void spv_named_events_destroy(void);
extern FILE *spv_file_mcd[31];
extern FILE **spv_file_fds;
extern size_t spv_file_fd_n,spv_file_fd_cap;
extern FILE *spv_file_fd(uint32_t descriptor);
extern spv_v spv_file_open(spv_v path,spv_v mode,int fd);
extern void spv_file_text(FILE *file,spv_v text,int newline);
extern void spv_file_write(spv_v descriptor,spv_v text,int newline);
extern void spv_file_close(spv_v descriptor);
extern FILE *spv_mem_open(spv_v path);
extern void spv_mem_address(FILE *file,uint64_t address);
extern void spv_mem_word(FILE *file,spv_v value,int binary);
extern void spv_mem_close(FILE *file,uint64_t entries);
extern void spv_io_destroy(void);
extern int spv_scan_digit(unsigned c);
extern int spv_scan_integer(const char *text,size_t n,unsigned base,unsigned width,spv_v *out,size_t *consumed);
typedef struct {
    FILE *file;char *token;size_t n,cap;int look,binary,sign,step,empty,ended;
    unsigned bits;uint64_t cursor,finish,low,high,subwords,subcursor,word_index;
} spv_mem_reader;
extern void spv_mem_read_close(spv_mem_reader *r);
extern void spv_mem_read_error(spv_mem_reader *r,const char *reason);
extern int spv_mem_compare(uint64_t a,uint64_t b,int sign);
extern uint64_t spv_mem_bound(spv_v value,int source_sign,int target_sign);
extern spv_mem_reader spv_mem_read_open(spv_v path,unsigned bits,int binary,uint64_t first,uint64_t last,uint64_t low,uint64_t high,int sign,int empty);
extern int spv_mem_read_char(spv_mem_reader *r);
extern int spv_mem_read_token(spv_mem_reader *r);
extern uint64_t spv_mem_read_address(spv_mem_reader *r);
extern int spv_mem_read_next(spv_mem_reader *r,uint64_t *address,spv_v *value);
typedef struct {unsigned width;int kind;spv_v value;int assigned;} spv_scan_target;
extern int spv_sscan(spv_v input,spv_v format,spv_scan_target *targets,size_t count);
extern void spv_stop(unsigned level,const char *scope);
extern void spv_clock_fire(unsigned block);
extern unsigned spv_clock_sync_block(unsigned pid);
extern unsigned spv_vif_require(spv_v value,unsigned count,unsigned code);
extern void spv_clock_error(const char *reason);
typedef struct {uint64_t time;spv_v value;} spv_clock_sample;
typedef struct {unsigned signal;uint64_t age;spv_clock_sample *values;size_t n,cap;} spv_clock_history;
typedef struct {spv_reference source;spv_v previous;spv_eval iff;unsigned edge,pending,fired,pending_edges,fired_edges;} spv_clock_block;
typedef struct {unsigned signal,block,input,output,mode,edge,history;uint64_t input_skew,output_skew;spv_reference source;spv_v pre;} spv_clock_variable;
enum {SPV_CLOCK_CYCLES,SPV_CLOCK_SLOT,SPV_CLOCK_EDGE,SPV_CLOCK_DUE,SPV_CLOCK_UNUSED};
typedef struct {spv_update update;unsigned variable,state;uint64_t remaining,issued,order,due;} spv_clock_pending;
extern spv_clock_block *spv_clock_blocks;
extern size_t spv_clock_block_n,spv_clock_block_cap;
extern spv_clock_variable *spv_clock_variables;
extern size_t spv_clock_variable_n,spv_clock_variable_cap;
extern unsigned *spv_clock_by_signal;
extern spv_v *spv_clock_merged;
extern unsigned char *spv_clock_changed_bits;
extern spv_clock_history *spv_clock_histories;
extern size_t spv_clock_history_n,spv_clock_history_cap;
extern spv_clock_pending *spv_clock_pending_drives;
extern size_t spv_clock_pending_n,spv_clock_pending_cap;
extern uint64_t spv_clock_order;
extern unsigned spv_clock_observed,spv_clock_drives_done,spv_clock_event_fired;
typedef struct spv_clock_wait_link {unsigned block;spv_eval iff;struct spv_clock_wait_link *next;} spv_clock_wait_link;
typedef struct {uint64_t generation,remaining;unsigned block;spv_eval iff;spv_clock_wait_link *links;} spv_clock_waiter;
extern spv_clock_waiter *spv_clock_waiters;
extern size_t spv_clock_waiter_n,spv_clock_waiter_cap;
extern unsigned *spv_clock_active;
extern size_t spv_clock_active_n,spv_clock_active_cap;
extern uint64_t spv_clock_cycle_count(spv_v value,int sign);
extern void spv_clock_add(unsigned id,spv_reference source,unsigned edge,spv_eval iff);
extern void spv_clock_history_record(spv_clock_history *history);
extern unsigned spv_clock_history_add(unsigned signal,uint64_t age);
extern void spv_clock_var(unsigned signal,unsigned block,spv_reference source,unsigned input,unsigned output,unsigned mode,uint64_t input_skew,uint64_t output_skew,unsigned edge);
extern void spv_clock_compact(void);
extern void spv_clock_begin_slot(void);
extern spv_v spv_clock_sample_input(spv_clock_variable *v);
extern void spv_clock_publish(unsigned block,int zero);
extern void spv_clock_deliver(spv_clock_pending *drive);
extern void spv_clock_qualify(spv_clock_pending *drive,unsigned edges);
extern void spv_clock_changed(unsigned signal);
extern int spv_clock_observe(void);
extern void spv_clock_append(spv_clock_pending drive);
extern spv_clock_pending spv_clock_piece(spv_clock_pending drive,int64_t first,int64_t last);
extern void spv_clock_replace(spv_clock_pending drive);
extern void spv_clock_drive(spv_update captured,spv_v cycles,int explicit_cycles,int sign,unsigned pid);
extern int spv_clock_order_before(const void *a,const void *b);
extern int spv_clock_apply(void);
extern uint64_t spv_clock_next_time(void);
extern void spv_clock_destroy(void);
extern spv_clock_waiter *spv_clock_wait_slot(unsigned pid);
extern size_t spv_clock_active_find(unsigned pid);
extern void spv_clock_active_add(unsigned pid);
extern void spv_clock_list_clear(unsigned pid);
extern void spv_clock_list_begin(unsigned pid);
extern void spv_clock_list_add(unsigned pid,unsigned block,spv_eval iff);
extern void spv_clock_arm(unsigned pid,unsigned block,uint64_t count,spv_eval iff);
extern void spv_clock_wait(unsigned pid,unsigned block);
extern void spv_clock_wait_iff(unsigned pid,unsigned block,spv_eval iff);
extern int spv_clock_wait_repeat(unsigned pid,unsigned block,uint64_t count,spv_eval iff);
extern int spv_clock_wait_cycles(unsigned pid,unsigned block,spv_v value,int sign);
extern void spv_clock_fire(unsigned block);
extern unsigned spv_clock_sync_block(unsigned pid);
extern void spv_save(unsigned pid,unsigned slot,spv_update update);
extern void spv_commit_saved(unsigned pid,unsigned slot);
extern int spv_before(spv_event a,spv_event b);
extern void spv_push_event(spv_event event);
extern spv_event spv_pop_event(void);
extern uint64_t spv_delay_ticks(long double value,uint64_t scale,uint64_t quantum);
extern void spv_delay(unsigned pid,uint64_t ticks);
extern void spv_delayed_nba(spv_update update,uint64_t ticks);
extern void spv_delayed_event(spv_v value,uint64_t ticks);
typedef struct {
    unsigned parent,depth;int kind;const char *name,*component;
    const int32_t *bounds;unsigned dimensions;
} spv_wave_scope;
typedef struct {
    unsigned scope;const char *name;int kind,direction;unsigned bits,signal,offset;
    spv_v (*read)(void);unsigned handle;int selected,alias,seen;spv_v last;
} spv_wave_var;
extern int spv_wave_precision;
extern void *spv_wave_sink;
extern void *spv_wave_context;
extern const spv_wave_scope *spv_wave_scopes;
extern spv_wave_var *spv_wave_vars;
extern unsigned spv_wave_scope_n,spv_wave_var_n,spv_wave_depth;
extern int spv_wave_requested,spv_wave_enabled,spv_wave_force,spv_wave_off,spv_wave_on,spv_wave_flush;
extern uint64_t spv_wave_time;
extern int spv_wave_has_time;
extern const char *spv_wave_cli_path;
extern char *spv_wave_path,*spv_wave_buffer;
extern size_t spv_wave_buffer_cap;
extern uint64_t spv_wave_limit;
extern unsigned spv_wave_unsigned(const char *text);
extern void spv_waveform_boot(int argc,char **argv);
extern void spv_wave_select_var(unsigned index);
extern void spv_waveform_select(unsigned scope,unsigned depth);
extern void spv_waveform_setup(const spv_wave_scope *scopes,unsigned ns,spv_wave_var *vars,unsigned nv,int precision);
extern unsigned spv_waveform_depth(spv_v value,int sign);
extern void spv_waveform_file(spv_v path);
extern void spv_waveform_control(int operation);
extern void spv_waveform_limit(spv_v value,int sign);
extern int spv_wave_scope_selected(unsigned scope);
extern void spv_wave_header(unsigned scope);
extern void spv_wave_open(void);
extern void spv_wave_emit(spv_wave_var *v,spv_v value,int unknown);
extern void spv_waveform_sample(void);
extern void spv_waveform_close(void);
extern void *spv_waveform_database(const char *path);
extern const char *spv_coverage_path,*spv_coverage_run_id,*spv_coverage_test;
extern const char *spv_coverage_build_id;
extern const char *spv_coverage_arguments;
extern const char *spv_coverage_model;
extern const char **spv_coverage_site_ids;
extern const char ***spv_coverage_bin_ids;
extern const char ***spv_coverage_open_ids;
extern const char ***spv_coverage_indexed_ids;
extern const char ***spv_coverage_cross_ids;
extern const char **spv_coverage_group_ids;
extern int spv_coverage_instances,spv_coverage_group_scores;
extern void *spv_coverage_writer;
extern int spv_coverage_owned,spv_coverage_failed;
extern uint64_t spv_coverage_interval,spv_coverage_slots;
extern void spv_coverage_json_string(FILE *file,const char *text);
extern uint64_t spv_coverage_add(uint64_t left,uint64_t right,int *overflow);
extern void spv_coverage_boot(int argc,char **argv);
extern void spv_coverage_setup(const char *model,unsigned statements,const char **sites,const char ***bins,const char ***crosses,const char **groups,int instances,int scores);
extern void spv_coverage_instance_id(FILE *file,size_t archive);
extern uint64_t spv_coverage_percent_bits(spv_v score);
extern const char *spv_coverage_score_definition(unsigned type,unsigned item);
extern void spv_coverage_group_score_row(FILE *file,unsigned type,unsigned item,size_t archive,const char *basis,
                                         spv_v score,uint64_t covered,uint64_t eligible);
extern unsigned spv_coverage_score_items(unsigned type);
extern void spv_coverage_write_score_rows(FILE *file,int items);
extern void spv_coverage_write_score_options(FILE *file);
extern void spv_coverage_write_type_score_options(FILE *file);
extern void spv_coverage_write_comment_rows(FILE *file,const spv_cover_comment *rows,unsigned type,size_t archive,int *comma);
extern void spv_coverage_write_comments(FILE *file);
extern void spv_coverage_write_group_scores(FILE *file);
extern void spv_coverage_write_mcdc(FILE *file);
extern void spv_coverage_endpoint_bits(FILE *file,spv_v value);
extern void spv_coverage_endpoint(FILE *file,spv_v value);
extern void spv_coverage_write_open(FILE *file);
extern void spv_coverage_write_indexed(FILE *file);
extern void spv_coverage_write_cross_queues(FILE *file);
extern void spv_coverage_write_realized(FILE *file);
typedef struct {const spv_cover_archive *archive;const spv_cover_realized_bin *shape;unsigned bin;} spv_cover_variant;
extern size_t spv_coverage_variant_size(const spv_cover_variant *v);
extern spv_cover_bound spv_coverage_variant_bound(const spv_cover_variant *v,unsigned i);
extern int spv_coverage_endpoint_order(spv_v a,spv_v b);
extern int spv_coverage_variant_order(const void *left,const void *right);
extern void spv_coverage_score_realized(spv_cover_variant *rows,size_t n,unsigned bin,uint64_t threshold,
                                        uint64_t *covered,uint64_t *eligible);
extern void spv_coverage_error(void);
extern void spv_analytics_head(FILE *file,int *comma,const char *kind,const char *id,size_t archive,size_t ordinal);
extern void spv_analytics_cross_key(FILE *file,unsigned type,unsigned c,uint64_t tuple);
extern int spv_analytics_archive_order(const void *a,const void *b);
extern void spv_analytics_write(FILE *file,const spv_analytics_checkpoint *point);
extern int spv_coverage_serialize(int final,int analytics,char **json,size_t *length);
extern void spv_coverage_save(int final);
extern spv_v spv_coverage_builtin_error(int merge,const char *reason);
extern spv_v spv_coverage_builtin(int merge,spv_v kind,spv_v name);
extern void spv_coverage_checkpoint(void);
extern void spv_coverage_destroy(void);
extern void spv_boot(int argc,char **argv);
typedef struct spv_pattern_type spv_pattern_type;
typedef struct {const char *name;const spv_pattern_type *type;unsigned offset;} spv_pattern_field;
typedef struct {const char *name;spv_v value;} spv_pattern_enum;
enum {SPV_PATTERN_INTEGER,SPV_PATTERN_STRING,SPV_PATTERN_REAL,SPV_PATTERN_HANDLE,SPV_PATTERN_ENUM,SPV_PATTERN_ARRAY,SPV_PATTERN_MAP,SPV_PATTERN_RECORD,SPV_PATTERN_UNION};
struct spv_pattern_type {
    unsigned kind,width;int sign,native;size_t count;
    const spv_pattern_type *element,*key;
    const spv_pattern_field *fields;const spv_pattern_enum *enums;
};
typedef struct {spv_v value;const char *text;int sign,is_time,is_handle;const spv_pattern_type *pattern;} spv_arg;
extern char *spv_format_buffer;
extern size_t spv_format_capacity;
extern char *spv_output_buffer;
extern size_t spv_output_n,spv_output_cap;
extern int spv_output_string;
extern spv_v *spv_monitor_values;
extern size_t spv_monitor_count,spv_monitor_capacity;
extern int spv_monitor_initialized,spv_monitor_pending,spv_monitor_sampling;
extern int spv_monitor_enabled;
extern void spv_monitor_control(int enabled);
extern void spv_monitor_reset(void);
extern void spv_format_cleanup(void);
extern void spv_output(const char *text,size_t n);
extern void spv_character(int c);
extern void spv_text(const unsigned char *text,size_t size,int newline);
extern int spv_all_state(spv_v value,int state);
extern size_t spv_decimal(char *buffer,spv_v value,int negative);
extern void spv_format_value(spv_arg,char,int,int,int,int,int,uint64_t);
extern void spv_format_pattern(spv_v value,const spv_pattern_type *type,int compact,int sign);
extern void spv_format_value(spv_arg arg,char code,int field,int specified,int zero,int precision,int left,uint64_t time_scale);
extern void spv_display(const char *format,const spv_arg *args,unsigned count,int newline,uint64_t time_scale,const char *scope);
extern void spv_monitor_display(const char *format,const spv_arg *args,unsigned count,uint64_t time_scale,const char *scope);
extern void spv_monitor_sample(spv_eval evaluate);
extern spv_v spv_sformat(const char *format,const spv_arg *args,unsigned count,uint64_t time_scale,const char *scope);
extern spv_v spv_string_itoa(spv_v value,unsigned base);
enum { SPV_ASSERT_STARTED, SPV_ASSERT_PASS, SPV_ASSERT_FAIL, SPV_ASSERT_VACUOUS,
       SPV_ASSERT_DISABLED, SPV_ASSERT_ABORTED, SPV_ASSERT_MATCH, SPV_ASSERT_OUTCOMES };
enum { SPV_ASSERT_LOCK=1, SPV_ASSERT_UNLOCK, SPV_ASSERT_ON, SPV_ASSERT_OFF, SPV_ASSERT_KILL,
       SPV_ASSERT_PASS_ON, SPV_ASSERT_PASS_OFF, SPV_ASSERT_FAIL_ON, SPV_ASSERT_FAIL_OFF,
       SPV_ASSERT_NONVACUOUS_ON, SPV_ASSERT_VACUOUS_OFF };
enum { SPV_ASSERT_CONCURRENT, SPV_ASSERT_IMMEDIATE, SPV_ASSERT_OBSERVED, SPV_ASSERT_FINAL, SPV_ASSERT_EXPECT,
       SPV_ASSERT_UNIQUE, SPV_ASSERT_UNIQUE0, SPV_ASSERT_PRIORITY, SPV_ASSERT_CATEGORIES };
enum { SPV_ASSERT_NO_ACTION, SPV_ASSERT_DEFAULT_ERROR, SPV_ASSERT_DISPLAY, SPV_ASSERT_WRITE, SPV_ASSERT_ERROR };
typedef struct {unsigned launch,pass,fail,vacuous,locked;} spv_assert_policy;
extern spv_assert_policy *spv_assert_policies;
extern const unsigned *spv_assert_scope_parents;
extern const unsigned char *spv_assert_scope_labels;
extern unsigned spv_assert_scope_n;
typedef struct {
    uint64_t generation,unit;
    size_t next;
    unsigned pid,scope,directive,site,match,n,action,active;
    const char *format,*path;
    spv_arg *args;
} spv_assert_report;
typedef struct {spv_assert_report *reports;size_t n,cap;} spv_assert_queue;
extern spv_assert_queue spv_assert_deferred[2];
extern size_t spv_assert_deferred_args;
enum {SPV_ASSERT_REPEAT_NONE,SPV_ASSERT_REPEAT_CONSECUTIVE,SPV_ASSERT_REPEAT_GOTO,SPV_ASSERT_REPEAT_NONCONSECUTIVE};
typedef struct {unsigned min,max,predicate,repeat_min,repeat_max,repeat_kind,effect;} spv_assert_step;
typedef struct spv_assert_plan {
    const spv_assert_step *steps;unsigned n,strong;
    const struct spv_assert_plan *alternatives;unsigned alternative_n;
} spv_assert_plan;
enum {SPV_ASSERT_EVENTUALLY=1,SPV_ASSERT_UNTIL,SPV_ASSERT_UNTIL_WITH};
typedef struct {unsigned kind,min,max,goal,hold,strong;} spv_assert_liveness_plan;
typedef struct {uint64_t epoch,n;} spv_assert_liveness_bucket;
typedef struct {
    uint64_t ready,waiting,wait_epoch,deadline_epoch;
    spv_assert_liveness_bucket *wait,*deadline;
} spv_assert_liveness_state;
typedef struct {unsigned refs,n;spv_v values[];} spv_assert_capture;
typedef struct {spv_assert_capture *capture;uint64_t n;unsigned char outcome;} spv_assert_completion;
typedef struct {uint64_t due,last_due;unsigned index,repeats,continuing,alternative;} spv_assert_path;
typedef struct spv_assert_attempt {
    uint64_t due,last_due;unsigned index,consequent,matched;
    uint64_t handoff_time;unsigned branch;
    spv_assert_capture *capture;
    spv_v *locals;uint64_t assigned;unsigned local_n;
    spv_assert_path *paths;size_t path_n,path_cap;
    struct spv_assert_attempt *obligations;
    size_t obligation_n,obligation_cap;
} spv_assert_attempt;
typedef struct spv_assertion spv_assertion;
typedef struct {spv_v *values;unsigned next,used;} spv_assert_samples;
struct spv_assertion {
    unsigned clock,edge,next,pending,ticks,nonoverlap,cover,cancelled,directive,scope,windowed,strong,ranged_antecedent,first_left,first_right,followed_by;
    unsigned split_clock,second_edge,second_next,second_pending,second_ticks;
    unsigned multiclock_concat;
    unsigned proc_owner,proc_next,proc_pending,proc_matured;
    uint64_t proc_generation;
    unsigned capture_n,local_n;
    spv_assert_capture **proc_captures;size_t proc_capacity;
    spv_assert_attempt *running;
    void (*init_locals)(spv_assertion *);
    uint64_t second_cycle;
    spv_v second_previous;
    spv_v clock_previous,*samples;
    spv_assert_samples history[2];
    unsigned depth,history_clock;
    unsigned *sources;size_t n;
    const spv_assert_step *antecedent,*consequent;
    unsigned antecedent_n,consequent_n,sites[SPV_ASSERT_OUTCOMES];
    int (*eval)(spv_assertion *,unsigned);
    unsigned (*select)(spv_assertion *);
    const spv_assert_plan *branches;unsigned branch_n;
    const spv_assert_plan *left_alternatives,*right_alternatives;
    unsigned left_alternative_n,right_alternative_n;
    const spv_assert_liveness_plan *liveness;unsigned liveness_n;
    spv_assert_liveness_state *liveness_states;
    uint64_t liveness_handoff;
    void (*action)(int,const spv_v *);
    int (*disabled)(void),(*clock_iff)(void),(*second_iff)(void);
    uint64_t cycle;
    spv_assert_attempt *attempts;size_t attempt_n,attempt_cap;
    spv_assert_completion *results;size_t result_n,result_cap;
};
extern spv_assertion *spv_assertions;
extern size_t spv_assertion_n,spv_assertion_cap;
extern size_t spv_assert_live,spv_assert_live_paths,spv_assert_live_obligations,spv_assert_history_slots;
extern size_t spv_assert_path_work;
extern unsigned *spv_assertion_heads;
extern unsigned *spv_assert_proc_heads;
extern size_t spv_assert_proc_waiting,spv_assert_capture_values,spv_assert_local_values;
extern size_t spv_assert_liveness_slots;
typedef struct {unsigned source;spv_v value,initial;} spv_sample_slot;
extern spv_sample_slot *spv_sample_slots;
extern size_t spv_sample_n,spv_sample_cap;
typedef struct {unsigned source,assertion;} spv_assert_disable_link;
extern spv_assert_disable_link *spv_assert_disable_links;
extern size_t spv_assert_disable_n,spv_assert_disable_cap;
extern void spv_sample_add(unsigned source,spv_v initial);
extern spv_v spv_sample_value(unsigned source);
extern spv_v spv_sample_initial(unsigned source);
extern void spv_sample_initialized(unsigned source);
extern void spv_assert_error(const char *message);
extern void spv_assert_add(unsigned clock,unsigned edge,size_t n,const unsigned *sources,
                           const spv_assert_step *antecedent,unsigned antecedent_n,
                           const spv_assert_step *consequent,unsigned consequent_n,unsigned nonoverlap,unsigned cover,unsigned depth,
                           int (*eval)(spv_assertion *,unsigned),void (*action)(int,const spv_v *),int (*disabled)(void),
                           int (*clock_iff)(void),unsigned scope,unsigned directive,unsigned strong,
                           unsigned first_left,unsigned first_right,unsigned followed_by,const unsigned *sites,
                           unsigned second_clock,unsigned second_edge,int (*second_iff)(void),
                           unsigned (*select)(spv_assertion *),const spv_assert_plan *branches,unsigned branch_n,
                           const spv_assert_plan *left_alternatives,unsigned left_alternative_n,
                           const spv_assert_plan *right_alternatives,unsigned right_alternative_n,
                           unsigned proc_owner,unsigned capture_n,unsigned local_n,
                           void (*init_locals)(spv_assertion *),
                           const spv_assert_liveness_plan *liveness,unsigned liveness_n,unsigned multiclock_concat);
extern spv_v spv_assert_history(const spv_assertion *a,unsigned source,unsigned depth);
extern void spv_assert_history_push(spv_assertion *a,unsigned clock);
extern void spv_assert_count(spv_assertion *a,unsigned outcome);
extern spv_v spv_assert_captured(const spv_assertion *a,unsigned slot);
extern spv_v spv_assert_local(const spv_assertion *a,unsigned slot);
extern void spv_assert_local_store(spv_assertion *a,unsigned slot,spv_v value);
extern void spv_assert_attempt_release(spv_assert_attempt *attempt);
extern void spv_assert_cancel(spv_assertion *a,int cancel_clock);
extern void spv_assert_control_setup(unsigned scopes,const unsigned *parents,const unsigned char *labels);
extern int spv_assert_launch(unsigned scope,unsigned category,unsigned directive);
extern int spv_assert_violation_report(unsigned scope,unsigned check);
extern int spv_assert_action_enabled(unsigned scope,unsigned category,unsigned directive,unsigned result);
extern int spv_assert_proc_enabled(unsigned id);
extern void spv_assert_proc_enqueue(unsigned id,const spv_v *values);
extern void spv_assert_proc_disable(unsigned id);
extern void spv_assert_proc_flush(unsigned pid);
extern void spv_assert_report_clear(spv_assert_report *r);
extern void spv_assert_defer(unsigned phase,unsigned scope,unsigned directive,unsigned site,unsigned match,
                             unsigned action,const char *format,const spv_arg *args,unsigned n,uint64_t unit,const char *path);
extern void spv_assert_deferred_flush(unsigned pid);
extern void spv_assert_deferred_drain(unsigned phase);
extern int spv_assert_scope_selected(unsigned scope,unsigned levels,const unsigned *targets,unsigned n);
extern void spv_assert_control(unsigned mode,unsigned types,unsigned directives,unsigned levels,const unsigned *targets,unsigned n);
extern unsigned spv_assert_control_arg(spv_v value,int sign,unsigned maximum);
extern void spv_assert_disable_source(unsigned source);
extern void spv_assert_begin_slot(void);
extern void spv_assert_changed(unsigned signal);
extern void spv_assert_result(spv_assertion *a,unsigned result);
extern void spv_assert_due(spv_assert_attempt *attempt,uint64_t cycle,spv_assert_step step,unsigned offset);
extern void spv_assert_path_queue(spv_assert_attempt *attempt,size_t *queued,spv_assert_path path);
extern void spv_assert_path_add(spv_assert_attempt *attempt,size_t *queued,
                                 unsigned alternative,unsigned index,spv_assert_step step,unsigned offset,uint64_t cycle);
extern int spv_assert_frontier(spv_assertion *a,spv_assert_attempt *attempt,
                                const spv_assert_step *steps,unsigned count,unsigned offset,
                                int launch,int first,unsigned *matched,uint64_t cycle,
                                const spv_assert_plan *alternatives,unsigned alternative_n);
extern int spv_assert_windowed(spv_assertion *a,spv_assert_attempt *attempt,unsigned offset);
extern int spv_assert_antecedent(spv_assertion *a,spv_assert_attempt *attempt,int launch);
extern int spv_assert_advance(spv_assertion *a,spv_assert_attempt *attempt);
extern int spv_assert_observe(void);
extern void spv_assert_destroy(void);
extern void spv_assert_end_of_run(void);
typedef struct {
    unsigned signal, bit, edge_mask;
    spv_eval condition;
    unsigned condition_unknown, indexed;
    int64_t index;
    const char *name;
} spv_timing_endpoint;
enum {SPV_TIMING_SETUP=1,SPV_TIMING_HOLD,SPV_TIMING_RECREM,SPV_TIMING_SETUPHOLD,
    SPV_TIMING_RECOVERY,SPV_TIMING_REMOVAL,SPV_TIMING_WIDTH,SPV_TIMING_PERIOD};
typedef struct {const char *name;int64_t index;unsigned indexed;} spv_timing_scope_part;
typedef struct {unsigned signal,bit,driver;} spv_timing_copy;
typedef struct {spv_eval eval;unsigned allow_unknown;} spv_timing_condition;
typedef struct {
    unsigned kind, notifier;
    int64_t limits[2];
    const char *scope, *celltype;
    const spv_timing_scope_part *scope_parts;
    unsigned scope_part_n,scope_id;
    int precision;
    spv_timing_condition timestamp,timecheck;
    spv_timing_copy copies[2];
} spv_timing_check;
typedef struct {unsigned next,route,copy_next;} spv_timing_link;
typedef struct {
    unsigned signal,bit,scope,endpoints,copies,next;
    unsigned char raw,delivered,observed;
    uint64_t delay;
} spv_timing_route;
typedef struct {unsigned signal,bit,scope,endpoint;} spv_timing_route_row;
typedef struct {uint64_t tick;unsigned endpoint,timestamp,timecheck;} spv_timing_event;
typedef struct {int64_t effective[2];unsigned dropped,clamped;} spv_timing_plan;
typedef struct {
    uint64_t stamp;
    unsigned seen,coincident_checks;
} spv_timing_history;
typedef struct {
    uint64_t data,previous_data,reference,coincident_tick;
    unsigned data_seen,previous_data_seen,reference_seen,coincident_n;
    int64_t limits[2];
    spv_timing_plan plan;
    spv_timing_history pair[2];
    uint64_t pair_tick;
    unsigned pair_reported;
} spv_timing_state;
extern const spv_timing_endpoint *spv_timing_endpoints;
extern const spv_timing_check *spv_timing_checks;
extern spv_timing_state *spv_timing_states;
extern unsigned spv_timing_check_n;
extern unsigned *spv_timing_heads;
extern spv_timing_link *spv_timing_links;
extern spv_timing_route *spv_timing_routes;
extern unsigned spv_timing_route_n;
extern spv_timing_event *spv_timing_events;
extern size_t spv_timing_event_n,spv_timing_event_cap;
extern size_t spv_timing_delayed_n;
extern unsigned spv_timing_negative_enabled;
typedef struct {unsigned from,to,next,check,phase;} spv_timing_constraint;
typedef struct {
    spv_timing_plan *checks;
    uint64_t *routes;
} spv_timing_solution;
typedef struct {
    spv_timing_constraint *edges;
    unsigned *heads,*queue,*depth,*parent,*size;
    unsigned char *queued;
} spv_timing_solver;
extern void spv_timing_observers_install(const spv_timing_endpoint *endpoints,unsigned n);
extern void spv_timing_append(unsigned endpoint);
extern void spv_timing_seed(void);
extern void spv_timing_deliver(unsigned event);
extern void spv_timing_collect(unsigned signal);
extern void spv_timing_install(const spv_timing_endpoint *endpoints,const spv_timing_check *checks,unsigned n);
extern void spv_timing_violation(unsigned id,uint64_t tick);
extern void spv_timing_window(spv_timing_event event);
extern int spv_timing_drain(void);
extern void spv_timing_observers_destroy(void);
enum {
    SPV_SDF_MAX_DEPTH = 32, SPV_SDF_MAX_PATH_PARTS = 256,
    SPV_SDF_MAX_IDENTIFIER = 1024, SPV_SDF_MAX_STRING = 4096,
    SPV_SDF_MAX_PATH = 4096, SPV_SDF_MAX_NUMBER = 256, SPV_SDF_MAX_EXPONENT = 4096
};
typedef enum {
    SPV_SDF_OK, SPV_SDF_SYNTAX, SPV_SDF_UNSUPPORTED, SPV_SDF_LIMIT, SPV_SDF_OOM,
    SPV_SDF_BAD_ARGUMENT
} spv_sdf_status;
typedef struct { uint32_t offset, line, column; } spv_sdf_loc;
typedef struct {
    spv_sdf_status code;
    spv_sdf_loc loc;
    const char *message;
    char construct[40];
} spv_sdf_error;
typedef enum { SPV_SDF_MIN, SPV_SDF_TYP, SPV_SDF_MAX } spv_sdf_corner;
typedef struct {
    uint64_t magnitude;
    int32_t exponent10;
    bool negative;
} spv_sdf_decimal;
typedef struct {
    uint64_t magnitude[3];
    int32_t exponent10[3];
    uint8_t present, negative;
    bool is_triplet;
} spv_sdf_value;
typedef enum { SPV_SDF_NO_SELECT, SPV_SDF_INDEX, SPV_SDF_RANGE } spv_sdf_select;
typedef struct {
    uint32_t text;
    uint32_t left, right;
    spv_sdf_select select;
} spv_sdf_part;
typedef struct { uint32_t first, count; } spv_sdf_name;
typedef enum {
    SPV_SDF_NO_EDGE, SPV_SDF_POSEDGE, SPV_SDF_NEGEDGE, SPV_SDF_EDGE_01,
    SPV_SDF_EDGE_10, SPV_SDF_EDGE_0Z, SPV_SDF_EDGE_Z1, SPV_SDF_EDGE_1Z,
    SPV_SDF_EDGE_Z0
} spv_sdf_edge;
typedef struct { spv_sdf_name name; spv_sdf_edge edge; } spv_sdf_port;
typedef enum { SPV_SDF_SCOPE, SPV_SDF_PATH, SPV_SDF_WILDCARD } spv_sdf_instance;
typedef enum {
    SPV_SDF_IOPATH, SPV_SDF_INTERCONNECT, SPV_SDF_PORT,
    SPV_SDF_SETUP, SPV_SDF_HOLD, SPV_SDF_RECREM, SPV_SDF_SETUPHOLD,
    SPV_SDF_RECOVERY, SPV_SDF_REMOVAL, SPV_SDF_WIDTH, SPV_SDF_PERIOD,
    SPV_SDF_PATHPULSE, SPV_SDF_PATHPULSEPERCENT
} spv_sdf_kind;
typedef enum { SPV_SDF_REPLACE, SPV_SDF_INCREMENT } spv_sdf_mode;
typedef enum {
    SPV_SDF_ALWAYS, SPV_SDF_ELSE, SPV_SDF_IF, SPV_SDF_IF_NOT,
    SPV_SDF_IF_EQ0, SPV_SDF_IF_EQ1, SPV_SDF_IF_CASE_EQ0, SPV_SDF_IF_CASE_EQ1
} spv_sdf_condition;
typedef struct {
    spv_sdf_loc loc;
    uint32_t celltype;
    spv_sdf_instance instance_kind;
    spv_sdf_name instance;
    uint32_t first_record, record_count;
} spv_sdf_cell;
typedef struct {
    spv_sdf_loc loc;
    spv_sdf_kind kind;
    spv_sdf_mode mode;

    spv_sdf_port ports[2];
    spv_sdf_condition condition;
    uint32_t condition_name;

    uint32_t first_value, value_count;
    bool inline_pulse;
} spv_sdf_record;
typedef struct {
    char divider;
    int32_t timescale_exp10;
    uint32_t version;
    spv_sdf_cell *cells;
    spv_sdf_record *records;
    spv_sdf_value *values;
    spv_sdf_part *parts;
    char *strings;
    uint32_t cell_count, record_count, value_count, part_count, string_bytes;
} spv_sdf_document;
typedef struct {
    const char *text;
    size_t len;
    spv_sdf_loc loc;
    spv_sdf_error error;
    unsigned depth;
    spv_sdf_document doc;
    uint32_t cell_cap, record_cap, value_cap, part_cap, string_cap;
    size_t allocated;
} spv_sdf_parser;
typedef struct { spv_sdf_loc loc; uint32_t len; } spv_sdf_word;
enum { SPV_SDF_DELAY_MAX_PATHS=100000, SPV_SDF_DELAY_MAX_PROBES=4000000 };
enum { SPV_SDF_PULSE_UNIT=100000000, SPV_SDF_DELAY_MAX_PENDING=1048576,
    SPV_SDF_DELAY_MAX_REORDER=4096,
    SPV_SDF_SPECIFY_BOTH=SPV_SDF_EDGE_Z0+1 };
typedef struct {int64_t amount[12];unsigned fraction[12],mask;} spv_sdf_pulse_rule;
typedef struct {spv_sdf_pulse_rule reject,error;} spv_sdf_pulse;
typedef struct {
    const char *celltype, *input, *output, *condition_name;
    unsigned scope_id, driver, value_count;
    int64_t ticks[12];
    unsigned input_signal, condition_signal, alternate_count;
    spv_sdf_condition condition;
    int64_t alternate_ticks[12];
    unsigned edge,trigger_signal,clocked,on_detect,show_cancelled,has_pulse;
    int64_t reject,error;
} spv_sdf_delay_path;
typedef struct {
    int64_t ticks[12];
    spv_sdf_pulse pulse;
    unsigned head,tail,raw;
} spv_sdf_delay_state;
typedef struct {
    int64_t ticks[12];
    spv_sdf_pulse pulse;
    uint64_t edge_tick;
    unsigned next,selected,previous,active;
} spv_sdf_cond_state;
typedef struct {uint64_t time;size_t heap_slot;unsigned path,prev,next,value;} spv_sdf_delay_event;
extern spv_sdf_delay_event *spv_sdf_delay_events;
extern size_t spv_sdf_delay_event_n,spv_sdf_delay_event_cap;
extern unsigned spv_sdf_delay_event_free;
typedef struct {
    const char *load, *source;
    unsigned load_scope, source_scope, driver;
} spv_sdf_delay_link;
extern const spv_sdf_delay_path *spv_sdf_delay_paths;
extern spv_sdf_delay_state *spv_sdf_delay_states;
extern unsigned spv_sdf_delay_path_count;
extern spv_sdf_cond_state *spv_sdf_cond_states;
extern const spv_sdf_delay_link *spv_sdf_delay_links;
extern spv_sdf_delay_state *spv_sdf_delay_link_states;
extern unsigned spv_sdf_delay_link_count,spv_sdf_delay_link_limited;
extern void spv_sdf_delay_install_links(const spv_sdf_delay_link *links,unsigned count,unsigned limited);
extern void spv_sdf_capture_conditions(unsigned signal);
extern void spv_sdf_delay_install(const spv_sdf_delay_path *paths,unsigned count);
extern void spv_sdf_delay_drive(unsigned id,spv_v value);
extern void spv_sdf_delay_heap_position(unsigned token,size_t slot);
typedef struct {
    unsigned path_id, written;
    bool alternate;
    int64_t ticks[12];
    spv_sdf_pulse pulse;
    spv_sdf_loc last;
} spv_sdf_delay_update;
typedef struct {
    spv_sdf_delay_update *updates;
    unsigned update_count, delay_records, unchanged_records;
    spv_sdf_delay_state *new_link_states;
    unsigned *new_driver_routes;
} spv_sdf_delay_plan;
typedef struct {
    int64_t values[3][12];
    unsigned masks[3];
} spv_sdf_delay_fields;
typedef int (*spv_sdf_delay_scope_match_fn)(void *,const spv_sdf_document *,
    const spv_sdf_cell *,unsigned scope_id);
typedef const char *(*spv_sdf_delay_link_scopes_fn)(void *,const spv_sdf_document *,
    const spv_sdf_cell *,const spv_sdf_record *,unsigned scopes[2]);
typedef struct {
    uint64_t rise,fall,off;
    unsigned driver,signal,ambiguity;
    size_t heap_slot;
    spv_v pending;
} spv_hdl_delay;
extern spv_hdl_delay *spv_hdl_delays;
extern size_t spv_hdl_delay_n,spv_hdl_delay_cap;
extern void spv_hdl_delay_add(unsigned driver,unsigned signal,uint64_t rise,uint64_t fall,uint64_t off);
extern void spv_hdl_delay_drive(unsigned id,spv_v value,unsigned ambiguity);
extern void spv_hdl_gate_drive(unsigned driver,spv_v value,unsigned ambiguity);
extern void spv_hdl_delay_heap_position(unsigned id,size_t slot);
enum {
    SPV_SDF_TIMING_MAX_CHECKS = 100000,
    SPV_SDF_TIMING_MAX_PROBES = 4000000
};
typedef enum {
    SPV_SDF_TIMING_OK, SPV_SDF_TIMING_BAD_ARGUMENT, SPV_SDF_TIMING_UNSUPPORTED,
    SPV_SDF_TIMING_UNMATCHED, SPV_SDF_TIMING_AMBIGUOUS, SPV_SDF_TIMING_OVERFLOW,
    SPV_SDF_TIMING_LIMIT, SPV_SDF_TIMING_OOM
} spv_sdf_timing_status;
typedef struct {
    spv_sdf_timing_status code;
    spv_sdf_loc loc;
    spv_sdf_kind kind;
    bool has_record;
    const char *message;
    unsigned missing_values;
} spv_sdf_timing_error;
enum {
    SPV_SDF_SCOPE_NO_MATCH = 0, SPV_SDF_SCOPE_MATCH = 1,
    SPV_SDF_SCOPE_AMBIGUOUS = -1, SPV_SDF_SCOPE_UNSUPPORTED = -2
};
typedef int (*spv_sdf_timing_scope_match_fn)(void *, const spv_sdf_document *,
    const spv_sdf_cell *, const spv_timing_check *);
typedef const char *(*spv_sdf_timing_scope_key_fn)(void *, const spv_sdf_document *,
    const spv_sdf_cell *);
typedef struct {
    const spv_timing_check *checks;
    const spv_timing_endpoint *endpoints;
    const spv_timing_state *current;
    unsigned count;
    void *scope_ctx;
    spv_sdf_timing_scope_match_fn scope_match;
    spv_sdf_timing_scope_key_fn scope_key;
} spv_sdf_timing_inventory;
typedef struct {
    unsigned check_id, written;
    int64_t limits[2];
    spv_sdf_loc source[2];
} spv_sdf_timing_update;
typedef struct {
    spv_sdf_timing_update *updates;
    unsigned update_count, check_records, unchanged_records, delay_records;
} spv_sdf_timing_plan;
enum {
    SPV_SDF_TF_UNKNOWN, SPV_SDF_TF_SETUP, SPV_SDF_TF_RECOVERY, SPV_SDF_TF_WIDTH,
    SPV_SDF_TF_PERIOD
};
typedef struct { unsigned family, phases; } spv_sdf_timing_shape;
typedef struct {
    const char *name;
    int64_t index;
    bool indexed;
} spv_sdf_timing_terminal;
typedef struct {
    unsigned family;
    spv_sdf_timing_terminal terminals[2];
    const char *type, *scope;
} spv_sdf_timing_key;
typedef struct {
    spv_sdf_timing_key key;
    unsigned id, phases;
} spv_sdf_timing_entry;
typedef struct {
    const char *name;
    const spv_timing_scope_part *parts;
    unsigned n;
} spv_sdf_scope;
extern const spv_sdf_scope *spv_sdf_scopes;
extern unsigned spv_sdf_scope_n;
extern int spv_sdf_tick_exp10;
extern spv_sdf_corner spv_sdf_default_corner;
typedef struct {unsigned scope;const char *celltype;} spv_sdf_link_scope;
extern const spv_sdf_link_scope *spv_sdf_link_scopes;
extern unsigned spv_sdf_link_scope_n;
extern void spv_sdf_link_scopes_install(const spv_sdf_link_scope *scopes,unsigned count);
extern int spv_sdf_match_scope(void *ctx,const spv_sdf_document *doc,const spv_sdf_cell *cell,
                               const spv_timing_check *check);
extern int spv_sdf_match_path_scope(void *ctx,const spv_sdf_document *doc,const spv_sdf_cell *cell,
                                    unsigned id);
extern const char *spv_sdf_resolve_link_scopes(void *ctx,const spv_sdf_document *doc,
    const spv_sdf_cell *cell,const spv_sdf_record *rec,unsigned scopes[2]);
extern int spv_sdf_apply_file(const char *path,unsigned scope,spv_sdf_corner corner);
extern void spv_sdf_task(spv_v file,unsigned scope,spv_v mtm);
extern void spv_sdf_startup(const spv_sdf_scope *scopes,unsigned n,int tick_exp10);
extern int spv_run(void);
extern void spv_monitor_set(spv_eval callback);
int spv_runtime_init_v1(const spv_runtime_config *);
static const spv_port_copy spv_port_copy_6={0,17,0,0,1,6};
static const spv_port_copy spv_port_copy_7={1,18,1,0,1,7};
static const spv_runtime_config spv_design_config={.abi_version=SPV_RUNTIME_ABI_VERSION,.struct_size=sizeof(spv_runtime_config),.abi_hash=SPV_RUNTIME_ABI_HASH,.nswitch_node=SPV_NSWITCH_NODE,.nswitch_link=SPV_NSWITCH_LINK,.nfield=SPV_NFIELD,.nfieldlink=SPV_NFIELDLINK,.ncover=SPV_NCOVER,.cover_class_base=SPV_COVER_CLASS_BASE,.nsig=SPV_NSIG,.ndriver=SPV_NDRIVER,.nproc=SPV_NPROC,.nwatch=SPV_NWATCH,.ngroup=SPV_NGROUP,.nfunc=SPV_NFUNC,.nseq=SPV_NSEQ,.nmap=SPV_NMAP,.nclass=SPV_NCLASS,.nlink=SPV_NLINK,.ntemp=SPV_NTEMP,.delta_limit=SPV_DELTA_LIMIT,.relaxed=SPV_RELAXED};
static spv_v spv_read_0(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[0].value;}
static spv_v spv_read_1(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[1].value;}
static spv_v spv_read_2(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[2].value;}
static spv_v spv_read_3(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[3].value;}
static spv_v spv_read_4(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[4].value;}
static spv_v spv_read_5(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[5].value;}
static spv_v spv_read_6(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[6].value;}
static spv_v spv_read_7(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[7].value;}
static spv_v spv_read_8(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[8].value;}
static spv_v spv_read_9(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[9].value;}
static spv_v spv_read_10(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[10].value;}
static spv_v spv_read_11(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[11].value;}
static spv_v spv_read_12(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[12].value;}
static spv_v spv_read_13(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[13].value;}
static spv_v spv_read_14(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[14].value;}
static spv_v spv_read_15(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[15].value;}
static spv_v spv_read_16(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[16].value;}
static spv_v spv_read_17(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[17].value;}
static spv_v spv_read_18(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[18].value;}
static spv_v spv_read_19(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[19].value;}
static spv_v spv_read_20(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[20].value;}
static spv_v spv_read_21(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[21].value;}
static spv_v spv_read_22(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[22].value;}
static spv_v spv_read_23(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[23].value;}
static spv_v spv_read_24(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[24].value;}
static spv_v spv_read_25(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[25].value;}
static spv_v spv_read_26(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[26].value;}
static spv_v spv_read_27(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[27].value;}
static spv_v spv_read_28(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[28].value;}
static spv_v spv_read_29(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[29].value;}
static spv_v spv_read_30(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[30].value;}
static spv_v spv_read_31(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[31].value;}
static spv_v spv_read_32(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[32].value;}
static spv_v spv_read_33(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[33].value;}
static spv_v spv_read_34(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[34].value;}
static spv_v spv_read_35(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[35].value;}
static spv_v spv_read_36(unsigned pid,unsigned frame_id){(void)pid;(void)frame_id;return spv_signals[36].value;}
static spv_v spv_fn_0(spv_v,spv_v *,spv_reference *);
static spv_v spv_fn_1(spv_v,spv_v *,spv_reference *);
static void spv_task_run_2(unsigned,unsigned);
static void spv_task_initial_2(unsigned);
static void spv_task_cleanup_2(unsigned);
static void spv_task_run_3(unsigned,unsigned);
static void spv_task_initial_3(unsigned);
static void spv_task_cleanup_3(unsigned);
static void spv_task_run_4(unsigned,unsigned);
static void spv_task_initial_4(unsigned);
static void spv_task_cleanup_4(unsigned);
static spv_v spv_fn_5(spv_v,spv_v *,spv_reference *);
static void spv_task_run_6(unsigned,unsigned);
static void spv_task_initial_6(unsigned);
static void spv_task_cleanup_6(unsigned);
static spv_v spv_seq_default_1(size_t index){(void)index;return ((spv_v){UINT64_C(0),UINT64_C(16777215),UINT64_C(0),24,0});}
#define SPV_COVER_BLOCK_8_0(self) ((void)0)
#define SPV_COVER_BLOCK_8_1(self) ((void)0)
#define SPV_COVER_BLOCK_15_0(self) ((void)0)
#define SPV_COVER_BLOCK_15_1(self) ((void)0)
#define SPV_COVER_BLOCK_14_0(self) ((void)0)
#define SPV_COVER_BLOCK_14_1(self) ((void)0)
#define SPV_COVER_BLOCK_13_0(self) ((void)0)
#define SPV_COVER_BLOCK_13_1(self) ((void)0)
#define SPV_COVER_BLOCK_11_0(self) ((void)0)
#define SPV_COVER_BLOCK_11_1(self) ((void)0)
#define SPV_COVER_BLOCK_9_0(self) ((void)0)
#define SPV_COVER_BLOCK_9_1(self) ((void)0)
#define SPV_COVER_BLOCK_19_0(self) ((void)0)
#define SPV_COVER_BLOCK_19_1(self) ((void)0)
#define SPV_COVER_BLOCK_18_0(self) ((void)0)
#define SPV_COVER_BLOCK_18_1(self) ((void)0)
#define SPV_COVER_BLOCK_16_0(self) ((void)0)
#define SPV_COVER_BLOCK_16_1(self) ((void)0)
#define SPV_COVER_BLOCK_23_0(self) ((void)0)
#define SPV_COVER_BLOCK_23_1(self) ((void)0)
#define SPV_COVER_BLOCK_22_0(self) ((void)0)
#define SPV_COVER_BLOCK_22_1(self) ((void)0)
#define SPV_COVER_BLOCK_21_0(self) ((void)0)
#define SPV_COVER_BLOCK_21_1(self) ((void)0)
#define SPV_COVER_BLOCK_20_0(self) ((void)0)
#define SPV_COVER_BLOCK_20_1(self) ((void)0)
#define SPV_COVER_BLOCK_17_0(self) ((void)0)
#define SPV_COVER_BLOCK_17_1(self) ((void)0)
#define SPV_COVER_BLOCK_12_0(self) ((void)0)
#define SPV_COVER_BLOCK_12_1(self) ((void)0)
#define SPV_COVER_BLOCK_10_0(self) ((void)0)
#define SPV_COVER_BLOCK_10_1(self) ((void)0)
#define SPV_COVER_BLOCK_1_0(self) ((void)0)
#define SPV_COVER_BLOCK_1_1(self) ((void)0)
#define SPV_COVER_BLOCK_2_0(self) ((void)0)
#define SPV_COVER_BLOCK_2_1(self) ((void)0)
#define SPV_COVER_BLOCK_3_0(self) ((void)0)
#define SPV_COVER_BLOCK_3_1(self) ((void)0)
#define SPV_COVER_BLOCK_4_0(self) ((void)0)
#define SPV_COVER_BLOCK_4_1(self) ((void)0)
#define SPV_COVER_BLOCK_5_0(self) ((void)0)
#define SPV_COVER_BLOCK_5_1(self) ((void)0)
#define SPV_COVER_BLOCK_6_0(self) ((void)0)
#define SPV_COVER_BLOCK_6_1(self) ((void)0)
#define SPV_COVER_BLOCK_7_0(self) ((void)0)
#define SPV_COVER_BLOCK_7_1(self) ((void)0)
static spv_v spv_fn_0(spv_v self,spv_v *arguments,spv_reference *references){
spv_v self_value SPV_TEMP=spv_hold(self);
struct {uint64_t count[1];} frame={0},*p=&frame;
spv_v local_1=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_v local_0 SPV_TEMP=spv_hold(spv_string_literal("",0));
spv_assign(&local_0,arguments[0]);
SPV_COVER_BLOCK_9_1(((spv_v){0}));
goto L7;
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
SPV_COVER_BLOCK_9_0(((spv_v){0}));
return spv_return(spv_known(0,0));
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v166 SPV_TEMP=spv_hold(local_0);
spv_v v167=spv_signals[9].value;
spv_v v168=local_1;
spv_v v169=spv_signals[15].value;
spv_v v170=spv_cast(v169,32,0,0);
spv_v v171=(v168.x|v168.z|v170.x|v170.z)?spv_binary(SPV_GreaterThanEqual,v168,v170,1,0,0):((spv_v){(v168.a^UINT64_C(0))>=(v170.a^UINT64_C(0)),0,0,1,0});
spv_v v172 SPV_TEMP=spv_hold(spv_sformat("\045\163\072\040\141\154\155\157\163\164\137\146\165\154\154\040\045\060\144\040\145\170\160\145\143\164\145\144\040\045\060\144",(spv_arg[]){{v166,NULL,0,0,0,NULL},{v167,NULL,0,0,0,NULL},{v171,NULL,0,0,0,NULL},},3,UINT64_C(1000),"\164\142\137\146\151\146\157\056\143\150\145\143\153\137\146\154\141\147\163"));
spv_v v173=spv_signals[9].value;
spv_v v174=local_1;
spv_v v175=spv_signals[15].value;
spv_v v176=spv_cast(v175,32,0,0);
spv_v v177=(v174.x|v174.z|v176.x|v176.z)?spv_binary(SPV_GreaterThanEqual,v174,v176,1,0,0):((spv_v){(v174.a^UINT64_C(0))>=(v176.a^UINT64_C(0)),0,0,1,0});
spv_v v178={.a=((v173.a^v177.a)|(v173.x^v177.x)|(v173.z^v177.z))==0,.w=1};
spv_v arguments_179[]={spv_hold(v172),spv_hold(v178),};
spv_call_values call_179 SPV_CALL_TEMP={2,arguments_179};
spv_reference references_179[]={{0},{0},};
spv_v v180 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_179,references_179));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return spv_known(0,0);
}
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v181 SPV_TEMP=spv_hold(local_0);
spv_v v182=spv_signals[11].value;
spv_v v183=local_1;
spv_v v184=spv_signals[16].value;
spv_v v185=spv_cast(v184,32,0,0);
spv_v v186=(v183.x|v183.z|v185.x|v185.z)?spv_binary(SPV_LessThanEqual,v183,v185,1,0,0):((spv_v){(v183.a^UINT64_C(0))<=(v185.a^UINT64_C(0)),0,0,1,0});
spv_v v187 SPV_TEMP=spv_hold(spv_sformat("\045\163\072\040\141\154\155\157\163\164\137\145\155\160\164\171\040\045\060\144\040\145\170\160\145\143\164\145\144\040\045\060\144",(spv_arg[]){{v181,NULL,0,0,0,NULL},{v182,NULL,0,0,0,NULL},{v186,NULL,0,0,0,NULL},},3,UINT64_C(1000),"\164\142\137\146\151\146\157\056\143\150\145\143\153\137\146\154\141\147\163"));
spv_v v188=spv_signals[11].value;
spv_v v189=local_1;
spv_v v190=spv_signals[16].value;
spv_v v191=spv_cast(v190,32,0,0);
spv_v v192=(v189.x|v189.z|v191.x|v191.z)?spv_binary(SPV_LessThanEqual,v189,v191,1,0,0):((spv_v){(v189.a^UINT64_C(0))<=(v191.a^UINT64_C(0)),0,0,1,0});
spv_v v193={.a=((v188.a^v192.a)|(v188.x^v192.x)|(v188.z^v192.z))==0,.w=1};
spv_v arguments_194[]={spv_hold(v187),spv_hold(v193),};
spv_call_values call_194 SPV_CALL_TEMP={2,arguments_194};
spv_reference references_194[]={{0},{0},};
spv_v v195 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_194,references_194));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return spv_known(0,0);
}
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v196 SPV_TEMP=spv_hold(local_0);
spv_v v197=spv_signals[10].value;
spv_v v198=local_1;
spv_v v199=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v200=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v201=(v199.x|v199.z|v200.x|v200.z)?spv_binary(SPV_Subtract,v199,v200,32,1,1):((spv_v){(v199.a-v200.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v202=(v198.x|v198.z|v201.x|v201.z)?spv_binary(SPV_Equality,v198,v201,1,1,1):((spv_v){(v198.a^UINT64_C(2147483648))==(v201.a^UINT64_C(2147483648)),0,0,1,0});
spv_v v203 SPV_TEMP=spv_hold(spv_sformat("\045\163\072\040\146\165\154\154\040\045\060\144\040\145\170\160\145\143\164\145\144\040\045\060\144",(spv_arg[]){{v196,NULL,0,0,0,NULL},{v197,NULL,0,0,0,NULL},{v202,NULL,0,0,0,NULL},},3,UINT64_C(1000),"\164\142\137\146\151\146\157\056\143\150\145\143\153\137\146\154\141\147\163"));
spv_v v204=spv_signals[10].value;
spv_v v205=local_1;
spv_v v206=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v207=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v208=(v206.x|v206.z|v207.x|v207.z)?spv_binary(SPV_Subtract,v206,v207,32,1,1):((spv_v){(v206.a-v207.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v209={.a=((v205.a^v208.a)|(v205.x^v208.x)|(v205.z^v208.z))==0,.w=1};
spv_v v210={.a=((v204.a^v209.a)|(v204.x^v209.x)|(v204.z^v209.z))==0,.w=1};
spv_v arguments_211[]={spv_hold(v203),spv_hold(v210),};
spv_call_values call_211 SPV_CALL_TEMP={2,arguments_211};
spv_reference references_211[]={{0},{0},};
spv_v v212 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_211,references_211));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return spv_known(0,0);
}
goto L2;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v213 SPV_TEMP=spv_hold(local_0);
spv_v v214=spv_signals[12].value;
spv_v v215=local_1;
spv_v v216=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_v v217=(v215.x|v215.z|v216.x|v216.z)?spv_binary(SPV_Equality,v215,v216,1,1,1):((spv_v){(v215.a^UINT64_C(2147483648))==(v216.a^UINT64_C(2147483648)),0,0,1,0});
spv_v v218 SPV_TEMP=spv_hold(spv_sformat("\045\163\072\040\145\155\160\164\171\040\045\060\144\040\145\170\160\145\143\164\145\144\040\045\060\144",(spv_arg[]){{v213,NULL,0,0,0,NULL},{v214,NULL,0,0,0,NULL},{v217,NULL,0,0,0,NULL},},3,UINT64_C(1000),"\164\142\137\146\151\146\157\056\143\150\145\143\153\137\146\154\141\147\163"));
spv_v v219=spv_signals[12].value;
spv_v v220=local_1;
spv_v v221=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_v v222=(v220.x|v220.z|v221.x|v221.z)?spv_binary(SPV_Equality,v220,v221,1,1,1):((spv_v){(v220.a^UINT64_C(2147483648))==(v221.a^UINT64_C(2147483648)),0,0,1,0});
spv_v v223={.a=((v219.a^v222.a)|(v219.x^v222.x)|(v219.z^v222.z))==0,.w=1};
spv_v arguments_224[]={spv_hold(v218),spv_hold(v223),};
spv_call_values call_224 SPV_CALL_TEMP={2,arguments_224};
spv_reference references_224[]={{0},{0},};
spv_v v225 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_224,references_224));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return spv_known(0,0);
}
goto L3;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v226 SPV_TEMP=spv_hold(local_0);
spv_v v227=spv_signals[8].value;
spv_v v228=local_1;
spv_v v229 SPV_TEMP=spv_hold(spv_sformat("\045\163\072\040\154\145\166\145\154\040\045\060\144\040\145\170\160\145\143\164\145\144\040\045\060\144",(spv_arg[]){{v226,NULL,0,0,0,NULL},{v227,NULL,0,0,0,NULL},{v228,NULL,1,0,0,NULL},},3,UINT64_C(1000),"\164\142\137\146\151\146\157\056\143\150\145\143\153\137\146\154\141\147\163"));
spv_v v230=spv_signals[8].value;
spv_v v231=spv_cast(v230,32,0,0);
spv_v v232=local_1;
spv_v v233={.a=((v231.a^v232.a)|(v231.x^v232.x)|(v231.z^v232.z))==0,.w=1};
spv_v arguments_234[]={spv_hold(v229),spv_hold(v233),};
spv_call_values call_234 SPV_CALL_TEMP={2,arguments_234};
spv_reference references_234[]={{0},{0},};
spv_v v235 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_234,references_234));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return spv_known(0,0);
}
goto L4;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v236=((spv_v){.a=(uint32_t)spv_seq_size(spv_signals[28].value),.w=32});
spv_v v237={.a=v236.a,.w=32};
spv_local_store(&local_1,0,32,v237,0,32);
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_assign(&local_1,spv_cast(((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}),32,0,1));
goto L6;
}
}
static spv_v spv_fn_1(spv_v self,spv_v *arguments,spv_reference *references){
spv_v self_value SPV_TEMP=spv_hold(self);
struct {uint64_t count[1];} frame={0},*p=&frame;
spv_v local_1=((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0});
spv_v local_0 SPV_TEMP=spv_hold(spv_string_literal("",0));
spv_assign(&local_0,arguments[0]);
local_1=spv_cast(arguments[1],1,0,0);
SPV_COVER_BLOCK_8_1(((spv_v){0}));
goto L3;
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
SPV_COVER_BLOCK_8_0(((spv_v){0}));
return spv_return(spv_known(0,0));
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v161=spv_bounded_select(spv_signals[27].value,0,32,0,32);
spv_v v162=spv_binary(SPV_Add,v161,spv_known(1,32),32,0,0);
spv_store_whole(27,32,spv_cast(v162,32,0,1));
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v163 SPV_TEMP=spv_hold(local_0);
spv_display("\040\040\106\101\111\114\040\040\045\163",(spv_arg[]){{v163,NULL,0,0,0,NULL},},1,1,UINT64_C(1000),"\164\142\137\146\151\146\157\056\143\150\145\143\153");
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v164=local_1;
spv_v v165=spv_unary(SPV_LogicalNot,v164,1);
if(v165.a)goto L2;
goto L0;
}
}
static void spv_task_initial_2(unsigned frame_id){
spv_assign(spv_task_local(frame_id,0),((spv_v){UINT64_C(0),UINT64_C(16777215),UINT64_C(0),24,0}));
}
static void spv_task_cleanup_2(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
}
static void spv_task_run_2(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=12)spv_fail("\151\156\166\141\154\151\144\040\164\141\163\153\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,&&L8,&&L9,&&L10,&&L11,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
SPV_COVER_BLOCK_11_0(((spv_v){0}));
spv_task_finish(pid,frame_id);return;
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v251={.a=UINT64_C(0),.w=1};
spv_store_whole(7,1,v251);
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=2;
spv_subscribe(pid,11);
return;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v252={.a=UINT64_C(1),.w=1};
spv_store_whole(7,1,v252);
goto L3;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v253=spv_signals[5].value;
spv_v v254=(*spv_task_local(frame_id,0));
spv_v v255 SPV_TEMP=spv_hold(spv_sformat("\160\157\160\072\040\147\157\164\040\045\150\040\145\170\160\145\143\164\145\144\040\045\150",(spv_arg[]){{v253,NULL,0,0,0,NULL},{v254,NULL,0,0,0,NULL},},2,UINT64_C(1000),"\164\142\137\146\151\146\157\056\160\157\160\137\143\150\145\143\153"));
spv_v v256=spv_signals[5].value;
spv_v v257=(*spv_task_local(frame_id,0));
spv_v v258={.a=((v256.a^v257.a)|(v256.x^v257.x)|(v256.z^v257.z))==0,.w=1};
spv_v arguments_259[]={spv_hold(v255),spv_hold(v258),};
spv_call_values call_259 SPV_CALL_TEMP={2,arguments_259};
spv_reference references_259[]={{0},{0},};
spv_v v260 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_259,references_259));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L4;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v261=spv_queue_owner_pop(&spv_signals[28].value,28,1);
spv_local_store(&(*spv_task_local(frame_id,0)),0,24,v261,0,24);
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v262=spv_signals[12].value;
spv_v v263=spv_unary(SPV_LogicalNot,v262,1);
if(v263.a)goto L6;
goto L4;
}
L8:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L7;
}
L9:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=8;
spv_subscribe(pid,12);
return;
}
L10:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_task_rebind(frame_id,0,spv_cast(((spv_v){UINT64_C(0),UINT64_C(16777215),UINT64_C(0),24,0}),24,0,0));
goto L9;
}
L11:{
SPV_COVER_BLOCK_11_1(((spv_v){0}));
goto L10;
}
}
static void spv_task_initial_3(unsigned frame_id){
spv_assign(spv_task_local(frame_id,0),((spv_v){UINT64_C(0),UINT64_C(4294967295),UINT64_C(0),32,0}));
spv_assign(spv_task_local(frame_id,1),((spv_v){UINT64_C(0),UINT64_C(4294967295),UINT64_C(0),32,0}));
spv_assign(spv_task_local(frame_id,2),((spv_v){UINT64_C(0),UINT64_C(4294967295),UINT64_C(0),32,0}));
spv_assign(spv_task_local(frame_id,3),((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
}
static void spv_task_cleanup_3(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
spv_update_drop(&p->saved[0]);
}
static void spv_task_run_3(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=23)spv_fail("\151\156\166\141\154\151\144\040\164\141\163\153\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,&&L8,&&L9,&&L10,&&L11,&&L12,&&L13,&&L14,&&L15,&&L16,&&L17,&&L18,&&L19,&&L20,&&L21,&&L22,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
SPV_COVER_BLOCK_14_0(((spv_v){0}));
spv_task_finish(pid,frame_id);return;
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[0]){p->count[0]--;goto L3;
}goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=2;
spv_subscribe(pid,13);
return;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v276=((spv_v){UINT64_C(4),UINT64_C(0),UINT64_C(0),32,0});
spv_v v277=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v278=(v276.x|v276.z|v277.x|v277.z)?spv_binary(SPV_Subtract,v276,v277,32,1,1):((spv_v){(v276.a-v277.a)&UINT64_C(4294967295),0,0,32,0});
p->count[0]=spv_unknown(v278)||spv_negative(v278)?0:v278.a;
goto L1;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v279={.a=UINT64_C(0),.w=1};
spv_store_whole(6,1,v279);
goto L4;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=6;
spv_subscribe(pid,14);
return;
}
L8:{
SPV_COVER_BLOCK_13_0(((spv_v){0}));
goto L7;
}
L9:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v308=(*spv_task_local(frame_id,3));
spv_v v309=((spv_v){UINT64_C(4),UINT64_C(0),UINT64_C(0),32,0});
spv_v v310=(v308.x|v308.z|v309.x|v309.z)?spv_binary(SPV_LessThan,v308,v309,1,1,1):((spv_v){(v308.a^UINT64_C(2147483648))<(v309.a^UINT64_C(2147483648)),0,0,1,0});
if(!(v310).a)goto L8;
goto L11;
}
L10:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v280=(*spv_task_local(frame_id,3));
spv_v v281=((spv_v){(v280.a+UINT64_C(1))&UINT64_C(4294967295),0,0,32,0});
spv_local_store(&(*spv_task_local(frame_id,3)),0,32,v281,0,32);
goto L9;
}
L11:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v282=(*spv_task_local(frame_id,0));
spv_v v283={.a=UINT64_C(31),.w=32};
spv_v v284=(*spv_task_local(frame_id,3));
spv_v v285=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v286=(v284.x|v284.z|v285.x|v285.z)?spv_binary(SPV_Multiply,v284,v285,32,1,1):((spv_v){(v284.a*v285.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v287=(v283.x|v283.z|v286.x|v286.z)?spv_binary(SPV_Subtract,v283,v286,32,1,1):((spv_v){(v283.a-v286.a)&UINT64_C(4294967295),0,0,32,0});
int64_t o288=spv_offset(v287,1,31,0,1,8,2,0);
spv_v v289=spv_cast((o288==INT64_MIN?spv_x(8):spv_select(v282,o288,8)),8,0,0);
spv_v v290=(*spv_task_local(frame_id,1));
spv_v v291={.a=UINT64_C(31),.w=32};
spv_v v292=(*spv_task_local(frame_id,3));
spv_v v293=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v294=(v292.x|v292.z|v293.x|v293.z)?spv_binary(SPV_Multiply,v292,v293,32,1,1):((spv_v){(v292.a*v293.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v295=(v291.x|v291.z|v294.x|v294.z)?spv_binary(SPV_Subtract,v291,v294,32,1,1):((spv_v){(v291.a-v294.a)&UINT64_C(4294967295),0,0,32,0});
int64_t o296=spv_offset(v295,1,31,0,1,8,2,0);
spv_v v297=spv_cast((o296==INT64_MIN?spv_x(8):spv_select(v290,o296,8)),8,0,0);
spv_v v298=((spv_v){((v289.a<<8)|v297.a)&~(((v289.x<<8)|v297.x)|(((v289.z<<8)|v297.z)&~((v289.x<<8)|v297.x))),((v289.x<<8)|v297.x),(((v289.z<<8)|v297.z)&~((v289.x<<8)|v297.x)),16,0});
spv_v v299=(*spv_task_local(frame_id,2));
spv_v v300={.a=UINT64_C(31),.w=32};
spv_v v301=(*spv_task_local(frame_id,3));
spv_v v302=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v303=(v301.x|v301.z|v302.x|v302.z)?spv_binary(SPV_Multiply,v301,v302,32,1,1):((spv_v){(v301.a*v302.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v304=(v300.x|v300.z|v303.x|v303.z)?spv_binary(SPV_Subtract,v300,v303,32,1,1):((spv_v){(v300.a-v303.a)&UINT64_C(4294967295),0,0,32,0});
int64_t o305=spv_offset(v304,1,31,0,1,8,2,0);
spv_v v306=spv_cast((o305==INT64_MIN?spv_x(8):spv_select(v299,o305,8)),8,0,0);
spv_v v307=((spv_v){((v298.a<<8)|v306.a)&~(((v298.x<<8)|v306.x)|(((v298.z<<8)|v306.z)&~((v298.x<<8)|v306.x))),((v298.x<<8)|v306.x),(((v298.z<<8)|v306.z)&~((v298.x<<8)|v306.x)),24,0});
spv_queue_owner_push(&spv_signals[28].value,28,v307);
goto L10;
}
L12:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v311=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_task_rebind(frame_id,3,spv_cast(v311,32,1,1));
goto L9;
}
L13:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v312=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_task_rebind(frame_id,3,spv_cast(v312,32,1,1));
goto L12;
}
L14:{
SPV_COVER_BLOCK_13_1(((spv_v){0}));
goto L13;
}
L15:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v313=spv_signals[10].value;
spv_v v314=spv_unary(SPV_LogicalNot,v313,1);
if(v314.a)goto L14;
goto L7;
}
L16:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v315={.a=UINT64_C(1),.w=1};
spv_store_whole(6,1,v315);
goto L15;
}
L17:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v316=(*spv_task_local(frame_id,2));
spv_store_whole(4,32,v316);
goto L16;
}
L18:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v317=(*spv_task_local(frame_id,1));
spv_store_whole(3,32,v317);
goto L17;
}
L19:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v318=(*spv_task_local(frame_id,0));
spv_store_whole(2,32,v318);
goto L18;
}
L20:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L19;
}
L21:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=20;
spv_subscribe(pid,15);
return;
}
L22:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_assign(&(*spv_task_local(frame_id,0)),spv_cast(arguments[0],32,0,0));
spv_assign(&(*spv_task_local(frame_id,1)),spv_cast(arguments[1],32,0,0));
spv_assign(&(*spv_task_local(frame_id,2)),spv_cast(arguments[2],32,0,0));
SPV_COVER_BLOCK_14_1(((spv_v){0}));
goto L21;
}
}
static void spv_task_initial_4(unsigned frame_id){
}
static void spv_task_cleanup_4(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
spv_update_drop(&p->saved[0]);
}
static void spv_task_run_4(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=12)spv_fail("\151\156\166\141\154\151\144\040\164\141\163\153\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,&&L8,&&L9,&&L10,&&L11,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
SPV_COVER_BLOCK_16_0(((spv_v){0}));
spv_task_finish(pid,frame_id);return;
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v345={.a=UINT64_C(1),.w=1};
spv_store_whole(1,1,v345);
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[0]){p->count[0]--;goto L4;
}goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L2;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=3;
spv_subscribe(pid,16);
return;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v346=((spv_v){UINT64_C(3),UINT64_C(0),UINT64_C(0),32,0});
p->count[0]=spv_unknown(v346)||spv_negative(v346)?0:v346.a;
goto L2;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v347 SPV_TEMP=spv_hold(spv_signals[28].value);
spv_v v348 SPV_TEMP=spv_hold(spv_seq_empty(1));
spv_ref_mutate_store(spv_clip_update(28,0,0,v348,0,0),0);
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v356 SPV_TEMP=spv_hold(spv_fn_5(spv_known(0,0),NULL,NULL));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L6;
}
L8:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v357={.a=UINT64_C(0),.w=1};
spv_store_whole(1,1,v357);
goto L7;
}
L9:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L8;
}
L10:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=9;
spv_subscribe(pid,17);
return;
}
L11:{
SPV_COVER_BLOCK_16_1(((spv_v){0}));
goto L10;
}
}
static spv_v spv_fn_5(spv_v self,spv_v *arguments,spv_reference *references){
spv_v self_value SPV_TEMP=spv_hold(self);
struct {uint64_t count[1];} frame={0},*p=&frame;
SPV_COVER_BLOCK_15_1(((spv_v){0}));
goto L7;
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
SPV_COVER_BLOCK_15_0(((spv_v){0}));
return spv_return(spv_known(0,0));
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v349=((spv_v){UINT64_C(2),UINT64_C(0),UINT64_C(0),3,0});
spv_store_whole(16,3,v349);
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v350=((spv_v){UINT64_C(6),UINT64_C(0),UINT64_C(0),3,0});
spv_store_whole(15,3,v350);
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v351=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_store_whole(4,32,v351);
goto L2;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v352=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_store_whole(3,32,v352);
goto L3;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v353=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_store_whole(2,32,v353);
goto L4;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v354={.a=UINT64_C(0),.w=1};
spv_store_whole(7,1,v354);
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v355={.a=UINT64_C(0),.w=1};
spv_store_whole(6,1,v355);
goto L6;
}
}
static void spv_task_initial_6(unsigned frame_id){
spv_assign(spv_task_local(frame_id,0),((spv_v){UINT64_C(0),UINT64_C(4294967295),UINT64_C(0),32,0}));
spv_assign(spv_task_local(frame_id,1),((spv_v){UINT64_C(0),UINT64_C(4294967295),UINT64_C(0),32,0}));
spv_assign(spv_task_local(frame_id,2),((spv_v){UINT64_C(0),UINT64_C(4294967295),UINT64_C(0),32,0}));
spv_assign(spv_task_local(frame_id,3),((spv_v){UINT64_C(0),UINT64_C(16777215),UINT64_C(0),24,0}));
spv_assign(spv_task_local(frame_id,4),((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_assign(spv_task_local(frame_id,5),((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
}
static void spv_task_cleanup_6(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
spv_update_drop(&p->saved[0]);
}
static void spv_task_run_6(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=31)spv_fail("\151\156\166\141\154\151\144\040\164\141\163\153\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,&&L8,&&L9,&&L10,&&L11,&&L12,&&L13,&&L14,&&L15,&&L16,&&L17,&&L18,&&L19,&&L20,&&L21,&&L22,&&L23,&&L24,&&L25,&&L26,&&L27,&&L28,&&L29,&&L30,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
SPV_COVER_BLOCK_19_0(((spv_v){0}));
spv_task_finish(pid,frame_id);return;
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[0]){p->count[0]--;goto L3;
}goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=2;
spv_subscribe(pid,19);
return;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v414=((spv_v){UINT64_C(4),UINT64_C(0),UINT64_C(0),32,0});
spv_v v415=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v416=(v414.x|v414.z|v415.x|v415.z)?spv_binary(SPV_Subtract,v414,v415,32,1,1):((spv_v){(v414.a-v415.a)&UINT64_C(4294967295),0,0,32,0});
p->count[0]=spv_unknown(v416)||spv_negative(v416)?0:v416.a;
goto L1;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v417={.a=UINT64_C(0),.w=1};
spv_store_whole(7,1,v417);
goto L4;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v418={.a=UINT64_C(0),.w=1};
spv_store_whole(6,1,v418);
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L6;
}
L8:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=7;
spv_subscribe(pid,20);
return;
}
L9:{
SPV_COVER_BLOCK_18_0(((spv_v){0}));
goto L8;
}
L10:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v447=(*spv_task_local(frame_id,5));
spv_v v448=((spv_v){UINT64_C(4),UINT64_C(0),UINT64_C(0),32,0});
spv_v v449=(v447.x|v447.z|v448.x|v448.z)?spv_binary(SPV_LessThan,v447,v448,1,1,1):((spv_v){(v447.a^UINT64_C(2147483648))<(v448.a^UINT64_C(2147483648)),0,0,1,0});
if(!(v449).a)goto L9;
goto L12;
}
L11:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v419=(*spv_task_local(frame_id,5));
spv_v v420=((spv_v){(v419.a+UINT64_C(1))&UINT64_C(4294967295),0,0,32,0});
spv_local_store(&(*spv_task_local(frame_id,5)),0,32,v420,0,32);
goto L10;
}
L12:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v421=(*spv_task_local(frame_id,0));
spv_v v422={.a=UINT64_C(31),.w=32};
spv_v v423=(*spv_task_local(frame_id,5));
spv_v v424=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v425=(v423.x|v423.z|v424.x|v424.z)?spv_binary(SPV_Multiply,v423,v424,32,1,1):((spv_v){(v423.a*v424.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v426=(v422.x|v422.z|v425.x|v425.z)?spv_binary(SPV_Subtract,v422,v425,32,1,1):((spv_v){(v422.a-v425.a)&UINT64_C(4294967295),0,0,32,0});
int64_t o427=spv_offset(v426,1,31,0,1,8,2,0);
spv_v v428=spv_cast((o427==INT64_MIN?spv_x(8):spv_select(v421,o427,8)),8,0,0);
spv_v v429=(*spv_task_local(frame_id,1));
spv_v v430={.a=UINT64_C(31),.w=32};
spv_v v431=(*spv_task_local(frame_id,5));
spv_v v432=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v433=(v431.x|v431.z|v432.x|v432.z)?spv_binary(SPV_Multiply,v431,v432,32,1,1):((spv_v){(v431.a*v432.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v434=(v430.x|v430.z|v433.x|v433.z)?spv_binary(SPV_Subtract,v430,v433,32,1,1):((spv_v){(v430.a-v433.a)&UINT64_C(4294967295),0,0,32,0});
int64_t o435=spv_offset(v434,1,31,0,1,8,2,0);
spv_v v436=spv_cast((o435==INT64_MIN?spv_x(8):spv_select(v429,o435,8)),8,0,0);
spv_v v437=((spv_v){((v428.a<<8)|v436.a)&~(((v428.x<<8)|v436.x)|(((v428.z<<8)|v436.z)&~((v428.x<<8)|v436.x))),((v428.x<<8)|v436.x),(((v428.z<<8)|v436.z)&~((v428.x<<8)|v436.x)),16,0});
spv_v v438=(*spv_task_local(frame_id,2));
spv_v v439={.a=UINT64_C(31),.w=32};
spv_v v440=(*spv_task_local(frame_id,5));
spv_v v441=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v442=(v440.x|v440.z|v441.x|v441.z)?spv_binary(SPV_Multiply,v440,v441,32,1,1):((spv_v){(v440.a*v441.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v443=(v439.x|v439.z|v442.x|v442.z)?spv_binary(SPV_Subtract,v439,v442,32,1,1):((spv_v){(v439.a-v442.a)&UINT64_C(4294967295),0,0,32,0});
int64_t o444=spv_offset(v443,1,31,0,1,8,2,0);
spv_v v445=spv_cast((o444==INT64_MIN?spv_x(8):spv_select(v438,o444,8)),8,0,0);
spv_v v446=((spv_v){((v437.a<<8)|v445.a)&~(((v437.x<<8)|v445.x)|(((v437.z<<8)|v445.z)&~((v437.x<<8)|v445.x))),((v437.x<<8)|v445.x),(((v437.z<<8)|v445.z)&~((v437.x<<8)|v445.x)),24,0});
spv_queue_owner_push(&spv_signals[28].value,28,v446);
goto L11;
}
L13:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v450=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_task_rebind(frame_id,5,spv_cast(v450,32,1,1));
goto L10;
}
L14:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v451=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_task_rebind(frame_id,5,spv_cast(v451,32,1,1));
goto L13;
}
L15:{
SPV_COVER_BLOCK_18_1(((spv_v){0}));
goto L14;
}
L16:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v452=(*spv_task_local(frame_id,4));
if(v452.a)goto L15;
goto L8;
}
L17:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v453={.a=UINT64_C(1),.w=1};
spv_store_whole(7,1,v453);
goto L16;
}
L18:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v454={.a=UINT64_C(1),.w=1};
spv_store_whole(6,1,v454);
goto L17;
}
L19:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v455=(*spv_task_local(frame_id,2));
spv_store_whole(4,32,v455);
goto L18;
}
L20:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v456=(*spv_task_local(frame_id,1));
spv_store_whole(3,32,v456);
goto L19;
}
L21:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v457=(*spv_task_local(frame_id,0));
spv_store_whole(2,32,v457);
goto L20;
}
L22:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v458=spv_signals[5].value;
spv_v v459=(*spv_task_local(frame_id,3));
spv_v v460 SPV_TEMP=spv_hold(spv_sformat("\160\165\163\150\053\160\157\160\072\040\147\157\164\040\045\150\040\145\170\160\145\143\164\145\144\040\045\150",(spv_arg[]){{v458,NULL,0,0,0,NULL},{v459,NULL,0,0,0,NULL},},2,UINT64_C(1000),"\164\142\137\146\151\146\157\056\160\165\163\150\137\141\156\144\137\160\157\160"));
spv_v v461=spv_signals[5].value;
spv_v v462=(*spv_task_local(frame_id,3));
spv_v v463={.a=((v461.a^v462.a)|(v461.x^v462.x)|(v461.z^v462.z))==0,.w=1};
spv_v arguments_464[]={spv_hold(v460),spv_hold(v463),};
spv_call_values call_464 SPV_CALL_TEMP={2,arguments_464};
spv_reference references_464[]={{0},{0},};
spv_v v465 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_464,references_464));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L21;
}
L23:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v466=spv_queue_owner_pop(&spv_signals[28].value,28,1);
spv_local_store(&(*spv_task_local(frame_id,3)),0,24,v466,0,24);
goto L22;
}
L24:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v467=spv_signals[12].value;
spv_v v468=spv_unary(SPV_LogicalNot,v467,1);
if(v468.a)goto L23;
goto L21;
}
L25:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v469=spv_signals[10].value;
spv_v v470=spv_unary(SPV_LogicalNot,v469,1);
spv_v v471=spv_known(0,1);
if(spv_truth(v470)==1){spv_assign(&v471,spv_known(1,1));
}else{
spv_v v472=spv_signals[12].value;
spv_v v473=spv_unary(SPV_LogicalNot,v472,1);
spv_assign(&v471,spv_binary(SPV_LogicalOr,v470,v473,1,0,0));}
spv_local_store(&(*spv_task_local(frame_id,4)),0,1,v471,0,1);
goto L24;
}
L26:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L25;
}
L27:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=26;
spv_subscribe(pid,21);
return;
}
L28:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_task_rebind(frame_id,4,spv_cast(((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}),1,0,0));
goto L27;
}
L29:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_task_rebind(frame_id,3,spv_cast(((spv_v){UINT64_C(0),UINT64_C(16777215),UINT64_C(0),24,0}),24,0,0));
goto L28;
}
L30:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_assign(&(*spv_task_local(frame_id,0)),spv_cast(arguments[0],32,0,0));
spv_assign(&(*spv_task_local(frame_id,1)),spv_cast(arguments[1],32,0,0));
spv_assign(&(*spv_task_local(frame_id,2)),spv_cast(arguments[2],32,0,0));
SPV_COVER_BLOCK_19_1(((spv_v){0}));
goto L29;
}
}
static void spv_proc_initial_0(unsigned frame_id){
spv_assign(spv_task_local(frame_id,0),((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
}
static void spv_proc_cleanup_0(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
}
static void spv_proc_0(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=11)spv_fail("\151\156\166\141\154\151\144\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,&&L8,&&L9,&&L10,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=10;return;
}
L1:{
SPV_COVER_BLOCK_1_0(((spv_v){0}));
goto L0;
}
L2:{
SPV_COVER_BLOCK_2_0(((spv_v){0}));
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v32=(*spv_task_local(frame_id,0));
spv_v v33=((spv_v){UINT64_C(4),UINT64_C(0),UINT64_C(0),32,0});
spv_v v34=(v32.x|v32.z|v33.x|v33.z)?spv_binary(SPV_LessThan,v32,v33,1,1,1):((spv_v){(v32.a^UINT64_C(2147483648))<(v33.a^UINT64_C(2147483648)),0,0,1,0});
if(!(v34).a)goto L2;
goto L5;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v0=(*spv_task_local(frame_id,0));
spv_v v1=((spv_v){(v0.a+UINT64_C(1))&UINT64_C(4294967295),0,0,32,0});
spv_local_store(&(*spv_task_local(frame_id,0)),0,32,v1,0,32);
goto L3;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v2=(*spv_task_local(frame_id,0));
spv_v v3=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v4=(v2.x|v2.z|v3.x|v3.z)?spv_binary(SPV_Subtract,v2,v3,32,1,1):((spv_v){(v2.a-v3.a)&UINT64_C(4294967295),0,0,32,0});
int64_t o5=spv_offset(v4,1,0,2,24,24,0,0);
spv_v v6=spv_signals[2].value;
spv_v v7={.a=UINT64_C(31),.w=32};
spv_v v8=(*spv_task_local(frame_id,0));
spv_v v9=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v10=(v8.x|v8.z|v9.x|v9.z)?spv_binary(SPV_Multiply,v8,v9,32,1,1):((spv_v){(v8.a*v9.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v11=(v7.x|v7.z|v10.x|v10.z)?spv_binary(SPV_Subtract,v7,v10,32,1,1):((spv_v){(v7.a-v10.a)&UINT64_C(4294967295),0,0,32,0});
int64_t o12=spv_offset(v11,1,31,0,1,8,2,0);
spv_v v13=spv_cast((o12==INT64_MIN?spv_x(8):spv_select(v6,o12,8)),8,0,0);
spv_v v14=spv_signals[3].value;
spv_v v15={.a=UINT64_C(31),.w=32};
spv_v v16=(*spv_task_local(frame_id,0));
spv_v v17=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v18=(v16.x|v16.z|v17.x|v17.z)?spv_binary(SPV_Multiply,v16,v17,32,1,1):((spv_v){(v16.a*v17.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v19=(v15.x|v15.z|v18.x|v18.z)?spv_binary(SPV_Subtract,v15,v18,32,1,1):((spv_v){(v15.a-v18.a)&UINT64_C(4294967295),0,0,32,0});
int64_t o20=spv_offset(v19,1,31,0,1,8,2,0);
spv_v v21=spv_cast((o20==INT64_MIN?spv_x(8):spv_select(v14,o20,8)),8,0,0);
spv_v v22=((spv_v){((v13.a<<8)|v21.a)&~(((v13.x<<8)|v21.x)|(((v13.z<<8)|v21.z)&~((v13.x<<8)|v21.x))),((v13.x<<8)|v21.x),(((v13.z<<8)|v21.z)&~((v13.x<<8)|v21.x)),16,0});
spv_v v23=spv_signals[4].value;
spv_v v24={.a=UINT64_C(31),.w=32};
spv_v v25=(*spv_task_local(frame_id,0));
spv_v v26=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v27=(v25.x|v25.z|v26.x|v26.z)?spv_binary(SPV_Multiply,v25,v26,32,1,1):((spv_v){(v25.a*v26.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v28=(v24.x|v24.z|v27.x|v27.z)?spv_binary(SPV_Subtract,v24,v27,32,1,1):((spv_v){(v24.a-v27.a)&UINT64_C(4294967295),0,0,32,0});
int64_t o29=spv_offset(v28,1,31,0,1,8,2,0);
spv_v v30=spv_cast((o29==INT64_MIN?spv_x(8):spv_select(v23,o29,8)),8,0,0);
spv_v v31=((spv_v){((v22.a<<8)|v30.a)&~(((v22.x<<8)|v30.x)|(((v22.z<<8)|v30.z)&~((v22.x<<8)|v30.x))),((v22.x<<8)|v30.x),(((v22.z<<8)|v30.z)&~((v22.x<<8)|v30.x)),24,0});
spv_store_packed(19,o5,24,v31,0);
goto L4;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v35=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_task_rebind(frame_id,0,spv_cast(v35,32,1,1));
goto L3;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v36=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_task_rebind(frame_id,0,spv_cast(v36,32,1,1));
goto L6;
}
L8:{
SPV_COVER_BLOCK_2_1(((spv_v){0}));
goto L7;
}
L9:{
SPV_COVER_BLOCK_1_1(((spv_v){0}));
goto L8;
}
L10:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_case_flush(pid);if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
spv_subscribe(pid,0);goto L9;
}
}
static void spv_proc_initial_1(unsigned frame_id){
}
static void spv_proc_cleanup_1(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
}
static void spv_proc_1(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=9)spv_fail("\151\156\166\141\154\151\144\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,&&L8,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
goto L8;
}
L1:{
SPV_COVER_BLOCK_3_0(((spv_v){0}));
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v37 SPV_TEMP=spv_hold(spv_literal(72,(const spv_word[]){{UINT64_C(0),UINT64_C(0),UINT64_C(0)},{UINT64_C(0),UINT64_C(0),UINT64_C(0)},}));
spv_v v38 SPV_TEMP=spv_hold(spv_cast(v37,72,0,0));
spv_store(spv_clip_update(20,0,72,v38,0,72),1);
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v39 SPV_TEMP=spv_hold(spv_signals[19].value);
spv_v v40 SPV_TEMP=spv_hold(spv_cast(v39,72,0,0));
spv_store(spv_clip_update(20,0,72,v40,0,72),1);
goto L1;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v41=spv_signals[6].value;
if(v41.a)goto L3;
goto L1;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v42=spv_signals[18].value;
spv_v v43=spv_unary(SPV_LogicalNot,v42,1);
if(v43.a)goto L2;
goto L4;
}
L6:{
SPV_COVER_BLOCK_3_1(((spv_v){0}));
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L6;
}
L8:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=7;
spv_subscribe(pid,1);
return;
}
}
static void spv_proc_initial_2(unsigned frame_id){
}
static void spv_proc_cleanup_2(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
}
static void spv_proc_2(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=21)spv_fail("\151\156\166\141\154\151\144\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,&&L8,&&L9,&&L10,&&L11,&&L12,&&L13,&&L14,&&L15,&&L16,&&L17,&&L18,&&L19,&&L20,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
goto L20;
}
L1:{
SPV_COVER_BLOCK_4_0(((spv_v){0}));
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v44=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),1,0});
spv_store_packed(22,0,1,v44,1);
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v45=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),2,0});
spv_store_packed(21,0,2,v45,1);
goto L2;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v46=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),3,0});
spv_store_packed(24,0,3,v46,1);
goto L3;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v47=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),1,0});
spv_store_packed(22,0,1,v47,1);
goto L1;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v48=spv_signals[24].value;
spv_v v49=spv_cast(v48,32,0,0);
spv_v v50={.a=UINT64_C(1),.w=32};
spv_v v51=(v49.x|v49.z|v50.x|v50.z)?spv_binary(SPV_Add,v49,v50,32,0,0):((spv_v){(v49.a+v50.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v52=spv_cast(v51,3,0,0);
spv_store_packed(24,0,3,v52,1);
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v53=spv_signals[24].value;
int64_t o54_index=(int64_t)(v53.a^UINT64_C(0))-(int64_t)UINT64_C(0);
int64_t o54=(v53.x|v53.z)||o54_index<0||o54_index>7?INT64_MIN:(7-o54_index)*24;
spv_v v55=spv_signals[2].value;
spv_v v56={.a=(v55.a>>24)&UINT64_C(255),.x=(v55.x>>24)&UINT64_C(255),.z=(v55.z>>24)&UINT64_C(255),.w=8};
spv_v v57=spv_signals[3].value;
spv_v v58={.a=(v57.a>>24)&UINT64_C(255),.x=(v57.x>>24)&UINT64_C(255),.z=(v57.z>>24)&UINT64_C(255),.w=8};
spv_v v59=((spv_v){((v56.a<<8)|v58.a)&~(((v56.x<<8)|v58.x)|(((v56.z<<8)|v58.z)&~((v56.x<<8)|v58.x))),((v56.x<<8)|v58.x),(((v56.z<<8)|v58.z)&~((v56.x<<8)|v58.x)),16,0});
spv_v v60=spv_signals[4].value;
spv_v v61={.a=(v60.a>>24)&UINT64_C(255),.x=(v60.x>>24)&UINT64_C(255),.z=(v60.z>>24)&UINT64_C(255),.w=8};
spv_v v62=((spv_v){((v59.a<<8)|v61.a)&~(((v59.x<<8)|v61.x)|(((v59.z<<8)|v61.z)&~((v59.x<<8)|v61.x))),((v59.x<<8)|v61.x),(((v59.z<<8)|v61.z)&~((v59.x<<8)|v61.x)),24,0});
spv_store_packed(23,o54,24,v62,1);
goto L6;
}
L8:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v63=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),1,0});
spv_store_packed(22,0,1,v63,1);
goto L1;
}
L9:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v64=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),2,0});
spv_store_packed(21,0,2,v64,1);
goto L8;
}
L10:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v65=spv_signals[21].value;
spv_v v66=spv_cast(v65,32,0,0);
spv_v v67={.a=UINT64_C(1),.w=32};
spv_v v68=(v66.x|v66.z|v67.x|v67.z)?spv_binary(SPV_Add,v66,v67,32,0,0):((spv_v){(v66.a+v67.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v69=spv_cast(v68,2,0,0);
spv_store_packed(21,0,2,v69,1);
goto L1;
}
L11:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v70=spv_signals[21].value;
spv_v v71=spv_cast(v70,32,0,0);
spv_v v72={.a=UINT64_C(4),.w=32};
spv_v v73={.a=UINT64_C(2),.w=32};
spv_v v74={.a=(v72.a-v73.a)&UINT64_C(4294967295),.w=32};
spv_v v75=(v71.x|v71.z|v74.x|v74.z)?spv_binary(SPV_Equality,v71,v74,1,0,0):((spv_v){(v71.a^UINT64_C(0))==(v74.a^UINT64_C(0)),0,0,1,0});
if(v75.a)goto L9;
goto L10;
}
L12:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v76=spv_signals[24].value;
spv_v v77=spv_cast(v76,32,0,0);
spv_v v78={.a=UINT64_C(1),.w=32};
spv_v v79=(v77.x|v77.z|v78.x|v78.z)?spv_binary(SPV_Add,v77,v78,32,0,0):((spv_v){(v77.a+v78.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v80=spv_cast(v79,3,0,0);
spv_store_packed(24,0,3,v80,1);
goto L11;
}
L13:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v81=spv_signals[24].value;
int64_t o82_index=(int64_t)(v81.a^UINT64_C(0))-(int64_t)UINT64_C(0);
int64_t o82=(v81.x|v81.z)||o82_index<0||o82_index>7?INT64_MIN:(7-o82_index)*24;
spv_v v83 SPV_TEMP=spv_hold(spv_signals[20].value);
spv_v v84=spv_signals[21].value;
int64_t o85=spv_offset(v84,0,0,2,24,24,0,0);
spv_v v86=(o85==INT64_MIN?spv_x(24):spv_select(v83,o85,24));
spv_store_packed(23,o82,24,v86,1);
goto L12;
}
L14:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v87=spv_signals[22].value;
if(v87.a)goto L13;
goto L1;
}
L15:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v88=spv_signals[6].value;
if(v88.a)goto L7;
goto L14;
}
L16:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v89=spv_signals[10].value;
spv_v v90=spv_unary(SPV_LogicalNot,v89,1);
if(v90.a)goto L15;
goto L1;
}
L17:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v91=spv_signals[18].value;
spv_v v92=spv_unary(SPV_LogicalNot,v91,1);
if(v92.a)goto L4;
goto L16;
}
L18:{
SPV_COVER_BLOCK_4_1(((spv_v){0}));
goto L17;
}
L19:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L18;
}
L20:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=19;
spv_subscribe(pid,2);
return;
}
}
static void spv_proc_initial_3(unsigned frame_id){
}
static void spv_proc_cleanup_3(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
}
static void spv_proc_3(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=8)spv_fail("\151\156\166\141\154\151\144\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
goto L7;
}
L1:{
SPV_COVER_BLOCK_5_0(((spv_v){0}));
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v93=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),3,0});
spv_store_packed(26,0,3,v93,1);
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v94=spv_signals[25].value;
spv_store_packed(26,0,3,v94,1);
goto L1;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v95=spv_signals[18].value;
spv_v v96=spv_unary(SPV_LogicalNot,v95,1);
if(v96.a)goto L2;
goto L3;
}
L5:{
SPV_COVER_BLOCK_5_1(((spv_v){0}));
goto L4;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=6;
spv_subscribe(pid,3);
return;
}
}
static void spv_proc_initial_4(unsigned frame_id){
}
static void spv_proc_cleanup_4(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
}
static void spv_proc_4(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=8)spv_fail("\151\156\166\141\154\151\144\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=7;return;
}
L1:{
SPV_COVER_BLOCK_6_0(((spv_v){0}));
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v97=spv_signals[26].value;
spv_v v98=spv_cast(v97,32,0,0);
spv_v v99={.a=UINT64_C(1),.w=32};
spv_v v100=(v98.x|v98.z|v99.x|v99.z)?spv_binary(SPV_Add,v98,v99,32,0,0):((spv_v){(v98.a+v99.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v101=spv_cast(v100,3,0,0);
spv_store_whole(25,3,v101);
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v102=spv_signals[26].value;
spv_store_whole(25,3,v102);
goto L1;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v103=spv_signals[7].value;
spv_v v104=spv_known(0,1);
if(spv_truth(v103)==0){spv_assign(&v104,spv_known(0,1));
}else{
spv_v v105=spv_signals[12].value;
spv_v v106=spv_unary(SPV_LogicalNot,v105,1);
spv_assign(&v104,spv_binary(SPV_LogicalAnd,v103,v106,1,0,0));}
if(v104.a)goto L2;
goto L3;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v107 SPV_TEMP=spv_hold(spv_signals[23].value);
spv_v v108=spv_signals[26].value;
int64_t o109_index=(int64_t)(v108.a^UINT64_C(0))-(int64_t)UINT64_C(0);
int64_t o109=(v108.x|v108.z)||o109_index<0||o109_index>7?INT64_MIN:(7-o109_index)*24;
spv_v v110=(o109==INT64_MIN?spv_x(24):spv_select(v107,o109,24));
spv_store_whole(5,24,v110);
goto L4;
}
L6:{
SPV_COVER_BLOCK_6_1(((spv_v){0}));
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_case_flush(pid);if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
spv_subscribe(pid,4);goto L6;
}
}
static void spv_proc_initial_5(unsigned frame_id){
}
static void spv_proc_cleanup_5(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
}
static void spv_proc_5(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=11)spv_fail("\151\156\166\141\154\151\144\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,&&L8,&&L9,&&L10,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=10;return;
}
L1:{
SPV_COVER_BLOCK_7_0(((spv_v){0}));
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v111=spv_signals[7].value;
spv_v v112=spv_known(0,1);
if(spv_truth(v111)==0){spv_assign(&v112,spv_known(0,1));
}else{
spv_v v113=spv_signals[12].value;
spv_assign(&v112,spv_binary(SPV_LogicalAnd,v111,v113,1,0,0));}
spv_store_whole(14,1,v112);
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v114=spv_signals[6].value;
spv_v v115=spv_known(0,1);
if(spv_truth(v114)==0){spv_assign(&v115,spv_known(0,1));
}else{
spv_v v116=spv_signals[10].value;
spv_assign(&v115,spv_binary(SPV_LogicalAnd,v114,v116,1,0,0));}
spv_store_whole(13,1,v115);
goto L2;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v117=spv_signals[24].value;
spv_v v118=spv_signals[26].value;
spv_v v119=(v117.x|v117.z|v118.x|v118.z)?spv_binary(SPV_Subtract,v117,v118,3,0,0):((spv_v){(v117.a-v118.a)&UINT64_C(7),0,0,3,0});
spv_v v120=spv_signals[15].value;
spv_v v121=(v119.x|v119.z|v120.x|v120.z)?spv_binary(SPV_GreaterThanEqual,v119,v120,1,0,0):((spv_v){(v119.a^UINT64_C(0))>=(v120.a^UINT64_C(0)),0,0,1,0});
spv_store_whole(9,1,v121);
goto L3;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v122=spv_signals[24].value;
spv_v v123=spv_signals[26].value;
spv_v v124=(v122.x|v122.z|v123.x|v123.z)?spv_binary(SPV_Subtract,v122,v123,3,0,0):((spv_v){(v122.a-v123.a)&UINT64_C(7),0,0,3,0});
spv_v v125=spv_signals[16].value;
spv_v v126=(v124.x|v124.z|v125.x|v125.z)?spv_binary(SPV_LessThanEqual,v124,v125,1,0,0):((spv_v){(v124.a^UINT64_C(0))<=(v125.a^UINT64_C(0)),0,0,1,0});
spv_store_whole(11,1,v126);
goto L4;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v127=spv_signals[25].value;
spv_v v128=spv_signals[24].value;
spv_v v129={.a=UINT64_C(1),.w=3};
spv_v v130=(v128.x|v128.z|v129.x|v129.z)?spv_binary(SPV_Add,v128,v129,3,0,0):((spv_v){(v128.a+v129.a)&UINT64_C(7),0,0,3,0});
spv_v v131=(v127.x|v127.z|v130.x|v130.z)?spv_binary(SPV_Equality,v127,v130,1,0,0):((spv_v){(v127.a^UINT64_C(0))==(v130.a^UINT64_C(0)),0,0,1,0});
spv_store_whole(10,1,v131);
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v132=spv_signals[26].value;
spv_v v133=spv_signals[24].value;
spv_v v134=(v132.x|v132.z|v133.x|v133.z)?spv_binary(SPV_Equality,v132,v133,1,0,0):((spv_v){(v132.a^UINT64_C(0))==(v133.a^UINT64_C(0)),0,0,1,0});
spv_store_whole(12,1,v134);
goto L6;
}
L8:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v135=spv_signals[24].value;
spv_v v136=spv_cast(v135,4,0,0);
spv_v v137=spv_signals[26].value;
spv_v v138=spv_cast(v137,4,0,0);
spv_v v139=(v136.x|v136.z|v138.x|v138.z)?spv_binary(SPV_Subtract,v136,v138,4,0,0):((spv_v){(v136.a-v138.a)&UINT64_C(15),0,0,4,0});
spv_store_whole(8,4,v139);
goto L7;
}
L9:{
SPV_COVER_BLOCK_7_1(((spv_v){0}));
goto L8;
}
L10:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_case_flush(pid);if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
spv_subscribe(pid,5);goto L9;
}
}
static void spv_proc_initial_8(unsigned frame_id){
}
static void spv_proc_cleanup_8(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
}
static void spv_proc_8(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=3)spv_fail("\151\156\166\141\154\151\144\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
goto L2;
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v142=spv_signals[0].value;
spv_v v143=((spv_v){.a=UINT64_C(1)&~(v142.a|v142.x|v142.z),.x=v142.x|v142.z,.w=1});
spv_store_whole(0,1,v143);
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=1;
spv_v v144={.a=UINT64_C(10),.w=32};
spv_v v145={.a=UINT64_C(2),.w=32};
spv_v v146=(v144.x|v144.z|v145.x|v145.z)||!v145.a?spv_binary(SPV_Divide,v144,v145,32,1,1):((spv_v){((uint64_t)((int32_t)((int64_t)(v144.a^UINT64_C(2147483648))-(int64_t)UINT64_C(2147483648))/(int32_t)((int64_t)(v145.a^UINT64_C(2147483648))-(int64_t)UINT64_C(2147483648))))&UINT64_C(4294967295),0,0,32,0});
spv_delay(pid,spv_delay_ticks((spv_unknown(v146)?0.0L:(long double)(uint64_t)spv_index(v146,1)),UINT64_C(1000),UINT64_C(1)));return;
}
}
static void spv_proc_initial_9(unsigned frame_id){
}
static void spv_proc_cleanup_9(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
}
static void spv_proc_9(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=7)spv_fail("\151\156\166\141\154\151\144\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
goto L6;
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v147=spv_bounded_select(spv_signals[30].value,0,32,0,32);
spv_v v148=spv_binary(SPV_Add,v147,spv_known(1,32),32,0,0);
spv_store_whole(30,32,spv_cast(v148,32,0,1));
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v149=spv_signals[14].value;
if(v149.a)goto L1;
goto L0;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v150=spv_bounded_select(spv_signals[29].value,0,32,0,32);
spv_v v151=spv_binary(SPV_Add,v150,spv_known(1,32),32,0,0);
spv_store_whole(29,32,spv_cast(v151,32,0,1));
goto L2;
}
L4:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v152=spv_signals[13].value;
if(v152.a)goto L3;
goto L2;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L4;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=5;
spv_subscribe(pid,8);
return;
}
}
static void spv_proc_initial_10(unsigned frame_id){
}
static void spv_proc_cleanup_10(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
}
static void spv_proc_10(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=4)spv_fail("\151\156\166\141\154\151\144\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_process_finish(pid);return;
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_finished=1;return;
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\164\142\137\146\151\146\157\040\106\101\111\114\105\104\072\040\164\151\155\145\157\165\164",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=2;
spv_delay(pid,UINT64_C(1000000000));return;
}
}
static void spv_proc_initial_11(unsigned frame_id){
spv_assign(spv_task_local(frame_id,0),((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
}
static void spv_proc_cleanup_11(unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);
spv_update_drop(&p->saved[0]);
spv_update_drop(&p->saved[1]);
spv_update_drop(&p->saved[2]);
spv_update_drop(&p->saved[3]);
spv_update_drop(&p->saved[4]);
spv_update_drop(&p->saved[5]);
spv_update_drop(&p->saved[6]);
spv_update_drop(&p->saved[7]);
spv_update_drop(&p->saved[8]);
spv_update_drop(&p->saved[9]);
spv_update_drop(&p->saved[10]);
spv_update_drop(&p->saved[11]);
spv_update_drop(&p->saved[12]);
spv_update_drop(&p->saved[13]);
spv_update_drop(&p->saved[14]);
spv_update_drop(&p->saved[15]);
spv_update_drop(&p->saved[16]);
}
static void spv_proc_11(unsigned pid,unsigned frame_id){spv_task_frame *p=spv_task_require(frame_id);spv_v self_value SPV_TEMP=spv_hold(p->self);spv_v *arguments=p->args;spv_reference *references=p->refs;
if(p->pc>=282)spv_fail("\151\156\166\141\154\151\144\040\143\157\156\164\151\156\165\141\164\151\157\156");
static void *const targets[]={&&L0,&&L1,&&L2,&&L3,&&L4,&&L5,&&L6,&&L7,&&L8,&&L9,&&L10,&&L11,&&L12,&&L13,&&L14,&&L15,&&L16,&&L17,&&L18,&&L19,&&L20,&&L21,&&L22,&&L23,&&L24,&&L25,&&L26,&&L27,&&L28,&&L29,&&L30,&&L31,&&L32,&&L33,&&L34,&&L35,&&L36,&&L37,&&L38,&&L39,&&L40,&&L41,&&L42,&&L43,&&L44,&&L45,&&L46,&&L47,&&L48,&&L49,&&L50,&&L51,&&L52,&&L53,&&L54,&&L55,&&L56,&&L57,&&L58,&&L59,&&L60,&&L61,&&L62,&&L63,&&L64,&&L65,&&L66,&&L67,&&L68,&&L69,&&L70,&&L71,&&L72,&&L73,&&L74,&&L75,&&L76,&&L77,&&L78,&&L79,&&L80,&&L81,&&L82,&&L83,&&L84,&&L85,&&L86,&&L87,&&L88,&&L89,&&L90,&&L91,&&L92,&&L93,&&L94,&&L95,&&L96,&&L97,&&L98,&&L99,&&L100,&&L101,&&L102,&&L103,&&L104,&&L105,&&L106,&&L107,&&L108,&&L109,&&L110,&&L111,&&L112,&&L113,&&L114,&&L115,&&L116,&&L117,&&L118,&&L119,&&L120,&&L121,&&L122,&&L123,&&L124,&&L125,&&L126,&&L127,&&L128,&&L129,&&L130,&&L131,&&L132,&&L133,&&L134,&&L135,&&L136,&&L137,&&L138,&&L139,&&L140,&&L141,&&L142,&&L143,&&L144,&&L145,&&L146,&&L147,&&L148,&&L149,&&L150,&&L151,&&L152,&&L153,&&L154,&&L155,&&L156,&&L157,&&L158,&&L159,&&L160,&&L161,&&L162,&&L163,&&L164,&&L165,&&L166,&&L167,&&L168,&&L169,&&L170,&&L171,&&L172,&&L173,&&L174,&&L175,&&L176,&&L177,&&L178,&&L179,&&L180,&&L181,&&L182,&&L183,&&L184,&&L185,&&L186,&&L187,&&L188,&&L189,&&L190,&&L191,&&L192,&&L193,&&L194,&&L195,&&L196,&&L197,&&L198,&&L199,&&L200,&&L201,&&L202,&&L203,&&L204,&&L205,&&L206,&&L207,&&L208,&&L209,&&L210,&&L211,&&L212,&&L213,&&L214,&&L215,&&L216,&&L217,&&L218,&&L219,&&L220,&&L221,&&L222,&&L223,&&L224,&&L225,&&L226,&&L227,&&L228,&&L229,&&L230,&&L231,&&L232,&&L233,&&L234,&&L235,&&L236,&&L237,&&L238,&&L239,&&L240,&&L241,&&L242,&&L243,&&L244,&&L245,&&L246,&&L247,&&L248,&&L249,&&L250,&&L251,&&L252,&&L253,&&L254,&&L255,&&L256,&&L257,&&L258,&&L259,&&L260,&&L261,&&L262,&&L263,&&L264,&&L265,&&L266,&&L267,&&L268,&&L269,&&L270,&&L271,&&L272,&&L273,&&L274,&&L275,&&L276,&&L277,&&L278,&&L279,&&L280,&&L281,};goto *targets[p->pc];
L0:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_process_finish(pid);return;
}
L1:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_finished=1;return;
goto L0;
}
L2:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v153=spv_signals[27].value;
spv_v v154 SPV_TEMP=spv_hold(spv_x(88));
int truth_155=(v153.a?1:(v153.x|v153.z)?-1:0);
if(truth_155==1){
spv_v v156 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(6061922344657241412),UINT64_C(0),UINT64_C(0)},{UINT64_C(5522771),UINT64_C(0),UINT64_C(0)},}));
spv_assign(&v154,v156);}else if(truth_155==0){
spv_v v157 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(6061933339941750084),UINT64_C(0),UINT64_C(0)},{UINT64_C(5522771),UINT64_C(0),UINT64_C(0)},}));
spv_assign(&v154,v157);}else{
spv_v v158 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(6061922344657241412),UINT64_C(0),UINT64_C(0)},{UINT64_C(5522771),UINT64_C(0),UINT64_C(0)},}));
spv_v v159 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(6061933339941750084),UINT64_C(0),UINT64_C(0)},{UINT64_C(5522771),UINT64_C(0),UINT64_C(0)},}));
spv_assign(&v154,spv_merge(v158,v159,88));}
spv_v v160=spv_signals[27].value;
spv_display("\012\075\075\075\040\045\163\040\050\045\060\144\040\145\162\162\157\162\163\051\040\075\075\075",(spv_arg[]){{v154,NULL,0,0,0,NULL},{v160,NULL,1,0,0,NULL},},2,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L1;
}
L3:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v238 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(6647152),UINT64_C(0),UINT64_C(0)},}));
spv_v v239 SPV_TEMP=spv_hold(spv_string_from_packed(v238));
spv_v arguments_240[]={spv_hold(v239),};
spv_call_values call_240 SPV_CALL_TEMP={1,arguments_240};
spv_reference references_240[]={{0},};
spv_v v241 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_240,references_240));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L2;
}
L4:{
SPV_COVER_BLOCK_10_0(((spv_v){0}));
goto L3;
}
L5:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v242={.a=UINT64_C(0),.w=1};
spv_store_whole(7,1,v242);
goto L4;
}
L6:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L5;
}
L7:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=6;
spv_subscribe(pid,9);
return;
}
L8:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v243={.a=UINT64_C(1),.w=1};
spv_store_whole(7,1,v243);
goto L7;
}
L9:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v244=spv_signals[36].value;
spv_display("\040\040\116\117\124\105\040\040\164\150\145\040\167\141\151\164\151\156\147\040\160\151\170\145\154\040\167\141\163\040\153\145\160\164\040\050\045\150\051",(spv_arg[]){{v244,NULL,0,0,0,NULL},},1,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L8;
}
L10:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v245=spv_signals[36].value;
spv_v v246=spv_signals[5].value;
spv_display("\040\040\116\117\124\105\040\040\153\156\157\167\156\040\142\145\150\141\166\151\157\162\072\040\164\150\145\040\167\141\151\164\151\156\147\040\160\151\170\145\154\040\045\150\040\167\141\163\040\162\145\160\154\141\143\145\144\040\142\171\040\045\150\040\157\146\040\164\150\145\040\144\162\157\160\160\145\144\040\167\157\162\144",(spv_arg[]){{v245,NULL,0,0,0,NULL},{v246,NULL,0,0,0,NULL},},2,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L8;
}
L11:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v247=spv_signals[5].value;
spv_v v248=spv_signals[36].value;
spv_v v249={.a=((v247.a^v248.a)|(v247.x^v248.x)|(v247.z^v248.z))==0,.w=1};
if(v249.a)goto L9;
goto L10;
}
L12:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v250=spv_queue_owner_pop(&spv_signals[28].value,28,1);
spv_store_whole(36,24,v250);
goto L11;
}
L13:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L12;
}
L14:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=13;
spv_subscribe(pid,10);
return;
}
L15:{
SPV_COVER_BLOCK_10_1(((spv_v){0}));
goto L14;
}
L16:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[0]){p->count[0]--;goto L18;
}goto L15;
}
L17:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L16;
}
L18:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=17;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L16;
}
L19:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v264=((spv_v){UINT64_C(7),UINT64_C(0),UINT64_C(0),32,0});
p->count[0]=spv_unknown(v264)||spv_negative(v264)?0:v264.a;
goto L16;
}
L20:{
SPV_COVER_BLOCK_12_0(((spv_v){0}));
goto L19;
}
L21:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v265=spv_signals[29].value;
spv_v v266=spv_signals[35].value;
spv_v v267=(v265.x|v265.z|v266.x|v266.z)?spv_binary(SPV_Subtract,v265,v266,32,1,1):((spv_v){(v265.a-v266.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v268 SPV_TEMP=spv_hold(spv_sformat("\157\166\145\162\146\154\157\167\040\160\165\154\163\145\163\072\040\045\060\144\040\145\170\160\145\143\164\145\144\040\061",(spv_arg[]){{v267,NULL,1,0,0,NULL},},1,UINT64_C(1000),"\164\142\137\146\151\146\157"));
spv_v v269=spv_signals[29].value;
spv_v v270=spv_signals[35].value;
spv_v v271=(v269.x|v269.z|v270.x|v270.z)?spv_binary(SPV_Subtract,v269,v270,32,1,1):((spv_v){(v269.a-v270.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v272=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v273=(v271.x|v271.z|v272.x|v272.z)?spv_binary(SPV_Equality,v271,v272,1,1,1):((spv_v){(v271.a^UINT64_C(2147483648))==(v272.a^UINT64_C(2147483648)),0,0,1,0});
spv_v arguments_274[]={spv_hold(v268),spv_hold(v273),};
spv_call_values call_274 SPV_CALL_TEMP={2,arguments_274};
spv_reference references_274[]={{0},{0},};
spv_v v275 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_274,references_274));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L20;
}
L22:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L21;
}
L23:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v319={.a=UINT64_C(286331153),.w=32};
spv_v v320={.a=UINT64_C(572662306),.w=32};
spv_v v321={.a=UINT64_C(858993459),.w=32};
spv_v arguments_322[]={spv_hold(v319),spv_hold(v320),spv_hold(v321),};
spv_call_values call_322 SPV_CALL_TEMP={3,arguments_322};
spv_reference references_322[]={{0},{0},{0},};
p->pc=22;spv_task_start(pid,4,spv_known(0,0),arguments_322,references_322);return;
goto L21;
}
L24:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v323=spv_signals[29].value;
spv_v v324={.a=v323.a,.w=32};
spv_store_whole(35,32,v324);
goto L23;
}
L25:{
SPV_COVER_BLOCK_12_1(((spv_v){0}));
goto L24;
}
L26:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v325 SPV_TEMP=spv_hold(spv_literal(200,(const spv_word[]){{UINT64_C(2339445636994788967),UINT64_C(0),UINT64_C(0)},{UINT64_C(2333181749132551532),UINT64_C(0),UINT64_C(0)},{UINT64_C(8461256686620472424),UINT64_C(0),UINT64_C(0)},{UINT64_C(102),UINT64_C(0),UINT64_C(0)},}));
spv_v v326 SPV_TEMP=spv_hold(spv_string_from_packed(v325));
spv_v v327=spv_signals[10].value;
spv_v v328=spv_cast(v327,32,0,0);
spv_v v329={.a=UINT64_C(1),.w=32};
spv_v v330={.a=((v328.a^v329.a)|(v328.x^v329.x)|(v328.z^v329.z))==0,.w=1};
spv_v v331=spv_known(0,1);
if(spv_truth(v330)==0){spv_assign(&v331,spv_known(0,1));
}else{
spv_v v332=((spv_v){.a=(uint32_t)spv_seq_size(spv_signals[28].value),.w=32});
spv_v v333=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v334=(v332.x|v332.z|v333.x|v333.z)?spv_binary(SPV_Equality,v332,v333,1,1,1):((spv_v){(v332.a^UINT64_C(2147483648))==(v333.a^UINT64_C(2147483648)),0,0,1,0});
spv_assign(&v331,spv_binary(SPV_LogicalAnd,v330,v334,1,0,0));}
spv_v arguments_335[]={spv_hold(v326),spv_hold(v331),};
spv_call_values call_335 SPV_CALL_TEMP={2,arguments_335};
spv_reference references_335[]={{0},{0},};
spv_v v336 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_335,references_335));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L25;
}
L27:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L26;
}
L28:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v337={.a=UINT64_C(3503411923),.w=32};
spv_v v338={.a=UINT64_C(3772900067),.w=32};
spv_v v339={.a=UINT64_C(4042388211),.w=32};
spv_v arguments_340[]={spv_hold(v337),spv_hold(v338),spv_hold(v339),};
spv_call_values call_340 SPV_CALL_TEMP={3,arguments_340};
spv_reference references_340[]={{0},{0},{0},};
p->pc=27;spv_task_start(pid,4,spv_known(0,0),arguments_340,references_340);return;
goto L26;
}
L29:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L28;
}
L30:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v341={.a=UINT64_C(2694947491),.w=32};
spv_v v342={.a=UINT64_C(2964435635),.w=32};
spv_v v343={.a=UINT64_C(3233923779),.w=32};
spv_v arguments_344[]={spv_hold(v341),spv_hold(v342),spv_hold(v343),};
spv_call_values call_344 SPV_CALL_TEMP={3,arguments_344};
spv_reference references_344[]={{0},{0},{0},};
p->pc=29;spv_task_start(pid,4,spv_known(0,0),arguments_344,references_344);return;
goto L28;
}
L31:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L30;
}
L32:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=31;spv_task_start(pid,5,spv_known(0,0),NULL,NULL);return;
goto L30;
}
L33:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\124\145\163\164\040\061\060\072\040\167\162\137\145\156\040\167\150\151\154\145\040\146\165\154\154\040\167\151\164\150\040\141\040\160\151\170\145\154\040\167\141\151\164\151\156\147\040\151\156\040\164\150\145\040\142\165\146\146\145\162",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L32;
}
L34:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v358 SPV_TEMP=spv_hold(spv_literal(112,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(62921814404464),UINT64_C(0),UINT64_C(0)},}));
spv_v v359 SPV_TEMP=spv_hold(spv_string_from_packed(v358));
spv_v arguments_360[]={spv_hold(v359),};
spv_call_values call_360 SPV_CALL_TEMP={1,arguments_360};
spv_reference references_360[]={{0},};
spv_v v361 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_360,references_360));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L33;
}
L35:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[1]){p->count[1]--;goto L37;
}goto L34;
}
L36:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L35;
}
L37:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=36;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L35;
}
L38:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v362=((spv_v){UINT64_C(5),UINT64_C(0),UINT64_C(0),32,0});
p->count[1]=spv_unknown(v362)||spv_negative(v362)?0:v362.a;
goto L35;
}
L39:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v363 SPV_TEMP=spv_hold(spv_literal(184,(const spv_word[]){{UINT64_C(3756053905631617079),UINT64_C(0),UINT64_C(0)},{UINT64_C(7791285818990490144),UINT64_C(0),UINT64_C(0)},{UINT64_C(16107984604460645),UINT64_C(0),UINT64_C(0)},}));
spv_v v364 SPV_TEMP=spv_hold(spv_string_from_packed(v363));
spv_v arguments_365[]={spv_hold(v364),};
spv_call_values call_365 SPV_CALL_TEMP={1,arguments_365};
spv_reference references_365[]={{0},};
spv_v v366 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_365,references_365));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L38;
}
L40:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L39;
}
L41:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v367={.a=UINT64_C(1785425005),.w=32};
spv_v v368={.a=UINT64_C(2054913149),.w=32};
spv_v v369={.a=UINT64_C(2324401293),.w=32};
spv_v arguments_370[]={spv_hold(v367),spv_hold(v368),spv_hold(v369),};
spv_call_values call_370 SPV_CALL_TEMP={3,arguments_370};
spv_reference references_370[]={{0},{0},{0},};
p->pc=40;spv_task_start(pid,4,spv_known(0,0),arguments_370,references_370);return;
goto L39;
}
L42:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[2]){p->count[2]--;goto L44;
}goto L41;
}
L43:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L42;
}
L44:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=43;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L42;
}
L45:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v371=((spv_v){UINT64_C(3),UINT64_C(0),UINT64_C(0),32,0});
p->count[2]=spv_unknown(v371)||spv_negative(v371)?0:v371.a;
goto L42;
}
L46:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v372 SPV_TEMP=spv_hold(spv_literal(200,(const spv_word[]){{UINT64_C(8388065496094892400),UINT64_C(0),UINT64_C(0)},{UINT64_C(3756109181894357536),UINT64_C(0),UINT64_C(0)},{UINT64_C(4188466836488416288),UINT64_C(0),UINT64_C(0)},{UINT64_C(57),UINT64_C(0),UINT64_C(0)},}));
spv_v v373 SPV_TEMP=spv_hold(spv_string_from_packed(v372));
spv_v arguments_374[]={spv_hold(v373),};
spv_call_values call_374 SPV_CALL_TEMP={1,arguments_374};
spv_reference references_374[]={{0},};
spv_v v375 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_374,references_374));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L45;
}
L47:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v376=spv_signals[24].value;
spv_v v377=spv_signals[26].value;
spv_v v378 SPV_TEMP=spv_hold(spv_sformat("\071\072\040\167\162\151\164\145\040\160\157\151\156\164\145\162\040\167\162\141\160\160\145\144\040\050\167\162\040\045\060\144\040\074\040\162\144\040\045\060\144\051",(spv_arg[]){{v376,NULL,0,0,0,NULL},{v377,NULL,0,0,0,NULL},},2,UINT64_C(1000),"\164\142\137\146\151\146\157"));
spv_v v379=spv_signals[24].value;
spv_v v380=spv_signals[26].value;
spv_v v381=(v379.x|v379.z|v380.x|v380.z)?spv_binary(SPV_LessThan,v379,v380,1,0,0):((spv_v){(v379.a^UINT64_C(0))<(v380.a^UINT64_C(0)),0,0,1,0});
spv_v arguments_382[]={spv_hold(v378),spv_hold(v381),};
spv_call_values call_382 SPV_CALL_TEMP={2,arguments_382};
spv_reference references_382[]={{0},{0},};
spv_v v383 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_382,references_382));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L46;
}
L48:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L47;
}
L49:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v384={.a=UINT64_C(976960573),.w=32};
spv_v v385={.a=UINT64_C(1246448717),.w=32};
spv_v v386={.a=UINT64_C(1515936861),.w=32};
spv_v arguments_387[]={spv_hold(v384),spv_hold(v385),spv_hold(v386),};
spv_call_values call_387 SPV_CALL_TEMP={3,arguments_387};
spv_reference references_387[]={{0},{0},{0},};
p->pc=48;spv_task_start(pid,4,spv_known(0,0),arguments_387,references_387);return;
goto L47;
}
L50:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[3]){p->count[3]--;goto L52;
}goto L49;
}
L51:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L50;
}
L52:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=51;
spv_subscribe(pid,18);
return;
}
L53:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v388=((spv_v){UINT64_C(3),UINT64_C(0),UINT64_C(0),32,0});
p->count[3]=spv_unknown(v388)||spv_negative(v388)?0:v388.a;
goto L50;
}
L54:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[4]){p->count[4]--;goto L56;
}goto L53;
}
L55:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L54;
}
L56:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=55;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L54;
}
L57:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v389=((spv_v){UINT64_C(4),UINT64_C(0),UINT64_C(0),32,0});
p->count[4]=spv_unknown(v389)||spv_negative(v389)?0:v389.a;
goto L54;
}
L58:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L57;
}
L59:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v390={.a=UINT64_C(168496141),.w=32};
spv_v v391={.a=UINT64_C(437984285),.w=32};
spv_v v392={.a=UINT64_C(707472429),.w=32};
spv_v arguments_393[]={spv_hold(v390),spv_hold(v391),spv_hold(v392),};
spv_call_values call_393 SPV_CALL_TEMP={3,arguments_393};
spv_reference references_393[]={{0},{0},{0},};
p->pc=58;spv_task_start(pid,4,spv_known(0,0),arguments_393,references_393);return;
goto L57;
}
L60:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L59;
}
L61:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=60;spv_task_start(pid,5,spv_known(0,0),NULL,NULL);return;
goto L59;
}
L62:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\124\145\163\164\040\071\072\040\160\157\151\156\164\145\162\040\167\162\141\160",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L61;
}
L63:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v394 SPV_TEMP=spv_hold(spv_literal(120,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(15871699998567792),UINT64_C(0),UINT64_C(0)},}));
spv_v v395 SPV_TEMP=spv_hold(spv_string_from_packed(v394));
spv_v arguments_396[]={spv_hold(v395),};
spv_call_values call_396 SPV_CALL_TEMP={1,arguments_396};
spv_reference references_396[]={{0},};
spv_v v397 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_396,references_396));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L62;
}
L64:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[5]){p->count[5]--;goto L66;
}goto L63;
}
L65:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L64;
}
L66:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=65;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L64;
}
L67:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v398=((spv_v){UINT64_C(4),UINT64_C(0),UINT64_C(0),32,0});
p->count[5]=spv_unknown(v398)||spv_negative(v398)?0:v398.a;
goto L64;
}
L68:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v399 SPV_TEMP=spv_hold(spv_literal(384,(const spv_word[]){{UINT64_C(7311348187237213548),UINT64_C(0),UINT64_C(0)},{UINT64_C(7738627219045818478),UINT64_C(0),UINT64_C(0)},{UINT64_C(7214888028016243809),UINT64_C(0),UINT64_C(0)},{UINT64_C(2338042625524786281),UINT64_C(0),UINT64_C(0)},{UINT64_C(7791284719478663269),UINT64_C(0),UINT64_C(0)},{UINT64_C(4063155199750272613),UINT64_C(0),UINT64_C(0)},}));
spv_v v400 SPV_TEMP=spv_hold(spv_string_from_packed(v399));
spv_v arguments_401[]={spv_hold(v400),};
spv_call_values call_401 SPV_CALL_TEMP={1,arguments_401};
spv_reference references_401[]={{0},};
spv_v v402 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_401,references_401));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L67;
}
L69:{
SPV_COVER_BLOCK_17_0(((spv_v){0}));
goto L68;
}
L70:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v403=spv_signals[30].value;
spv_v v404=spv_signals[34].value;
spv_v v405=(v403.x|v403.z|v404.x|v404.z)?spv_binary(SPV_Subtract,v403,v404,32,1,1):((spv_v){(v403.a-v404.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v406 SPV_TEMP=spv_hold(spv_sformat("\070\143\072\040\145\155\160\164\171\040\053\040\167\162\151\164\145\040\053\040\162\145\141\144\072\040\165\156\144\145\162\146\154\157\167\040\160\165\154\163\145\163\040\045\060\144\040\145\170\160\145\143\164\145\144\040\061",(spv_arg[]){{v405,NULL,1,0,0,NULL},},1,UINT64_C(1000),"\164\142\137\146\151\146\157"));
spv_v v407=spv_signals[30].value;
spv_v v408=spv_signals[34].value;
spv_v v409=(v407.x|v407.z|v408.x|v408.z)?spv_binary(SPV_Subtract,v407,v408,32,1,1):((spv_v){(v407.a-v408.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v410=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v411=(v409.x|v409.z|v410.x|v410.z)?spv_binary(SPV_Equality,v409,v410,1,1,1):((spv_v){(v409.a^UINT64_C(2147483648))==(v410.a^UINT64_C(2147483648)),0,0,1,0});
spv_v arguments_412[]={spv_hold(v406),spv_hold(v411),};
spv_call_values call_412 SPV_CALL_TEMP={2,arguments_412};
spv_reference references_412[]={{0},{0},};
spv_v v413 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_412,references_412));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L69;
}
L71:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L70;
}
L72:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v474={.a=UINT64_C(2442302356),.w=32};
spv_v v475={.a=UINT64_C(2711790500),.w=32};
spv_v v476={.a=UINT64_C(2981278644),.w=32};
spv_v arguments_477[]={spv_hold(v474),spv_hold(v475),spv_hold(v476),};
spv_call_values call_477 SPV_CALL_TEMP={3,arguments_477};
spv_reference references_477[]={{0},{0},{0},};
p->pc=71;spv_task_start(pid,7,spv_known(0,0),arguments_477,references_477);return;
goto L70;
}
L73:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v478=spv_signals[30].value;
spv_v v479={.a=v478.a,.w=32};
spv_store_whole(34,32,v479);
goto L72;
}
L74:{
SPV_COVER_BLOCK_17_1(((spv_v){0}));
goto L73;
}
L75:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v480 SPV_TEMP=spv_hold(spv_literal(120,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(15870600486940016),UINT64_C(0),UINT64_C(0)},}));
spv_v v481 SPV_TEMP=spv_hold(spv_string_from_packed(v480));
spv_v arguments_482[]={spv_hold(v481),};
spv_call_values call_482 SPV_CALL_TEMP={1,arguments_482};
spv_reference references_482[]={{0},};
spv_v v483 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_482,references_482));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L74;
}
L76:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v484=((spv_v){.a=(uint32_t)spv_seq_size(spv_signals[28].value),.w=32});
spv_v v485=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_v v486=(v484.x|v484.z|v485.x|v485.z)?spv_binary(SPV_GreaterThan,v484,v485,1,1,1):((spv_v){(v484.a^UINT64_C(2147483648))>(v485.a^UINT64_C(2147483648)),0,0,1,0});
if(spv_truth(v486)==1)goto L78;
goto L75;
}
L77:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L76;
}
L78:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=77;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L76;
}
L79:{
SPV_COVER_BLOCK_20_0(((spv_v){0}));
goto L76;
}
L80:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v487=spv_signals[29].value;
spv_v v488=spv_signals[33].value;
spv_v v489=(v487.x|v487.z|v488.x|v488.z)?spv_binary(SPV_Subtract,v487,v488,32,1,1):((spv_v){(v487.a-v488.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v490 SPV_TEMP=spv_hold(spv_sformat("\070\142\072\040\146\165\154\154\040\053\040\167\162\151\164\145\040\053\040\162\145\141\144\072\040\157\166\145\162\146\154\157\167\040\160\165\154\163\145\163\040\045\060\144\040\145\170\160\145\143\164\145\144\040\060",(spv_arg[]){{v489,NULL,1,0,0,NULL},},1,UINT64_C(1000),"\164\142\137\146\151\146\157"));
spv_v v491=spv_signals[29].value;
spv_v v492=spv_signals[33].value;
spv_v v493=(v491.x|v491.z|v492.x|v492.z)?spv_binary(SPV_Equality,v491,v492,1,1,1):((spv_v){(v491.a^UINT64_C(2147483648))==(v492.a^UINT64_C(2147483648)),0,0,1,0});
spv_v arguments_494[]={spv_hold(v490),spv_hold(v493),};
spv_call_values call_494 SPV_CALL_TEMP={2,arguments_494};
spv_reference references_494[]={{0},{0},};
spv_v v495 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_494,references_494));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L79;
}
L81:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L80;
}
L82:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v496={.a=UINT64_C(1633837924),.w=32};
spv_v v497={.a=UINT64_C(1903326068),.w=32};
spv_v v498={.a=UINT64_C(2172814212),.w=32};
spv_v arguments_499[]={spv_hold(v496),spv_hold(v497),spv_hold(v498),};
spv_call_values call_499 SPV_CALL_TEMP={3,arguments_499};
spv_reference references_499[]={{0},{0},{0},};
p->pc=81;spv_task_start(pid,7,spv_known(0,0),arguments_499,references_499);return;
goto L80;
}
L83:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v500=spv_signals[29].value;
spv_v v501={.a=v500.a,.w=32};
spv_store_whole(33,32,v501);
goto L82;
}
L84:{
SPV_COVER_BLOCK_20_1(((spv_v){0}));
goto L83;
}
L85:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v502 SPV_TEMP=spv_hold(spv_literal(184,(const spv_word[]){{UINT64_C(2317981841463517239),UINT64_C(0),UINT64_C(0)},{UINT64_C(7308251703565688881),UINT64_C(0),UINT64_C(0)},{UINT64_C(15869500975768950),UINT64_C(0),UINT64_C(0)},}));
spv_v v503 SPV_TEMP=spv_hold(spv_string_from_packed(v502));
spv_v arguments_504[]={spv_hold(v503),};
spv_call_values call_504 SPV_CALL_TEMP={1,arguments_504};
spv_reference references_504[]={{0},};
spv_v v505 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_504,references_504));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L84;
}
L86:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L85;
}
L87:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v506={.a=UINT64_C(825373492),.w=32};
spv_v v507={.a=UINT64_C(1094861636),.w=32};
spv_v v508={.a=UINT64_C(1364349780),.w=32};
spv_v arguments_509[]={spv_hold(v506),spv_hold(v507),spv_hold(v508),};
spv_call_values call_509 SPV_CALL_TEMP={3,arguments_509};
spv_reference references_509[]={{0},{0},{0},};
p->pc=86;spv_task_start(pid,7,spv_known(0,0),arguments_509,references_509);return;
goto L85;
}
L88:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L87;
}
L89:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v510={.a=UINT64_C(16909060),.w=32};
spv_v v511={.a=UINT64_C(286397204),.w=32};
spv_v v512={.a=UINT64_C(555885348),.w=32};
spv_v arguments_513[]={spv_hold(v510),spv_hold(v511),spv_hold(v512),};
spv_call_values call_513 SPV_CALL_TEMP={3,arguments_513};
spv_reference references_513[]={{0},{0},{0},};
p->pc=88;spv_task_start(pid,4,spv_known(0,0),arguments_513,references_513);return;
goto L87;
}
L90:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L89;
}
L91:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=90;spv_task_start(pid,5,spv_known(0,0),NULL,NULL);return;
goto L89;
}
L92:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\124\145\163\164\040\070\072\040\167\162\151\164\145\040\141\156\144\040\162\145\141\144\040\151\156\040\164\150\145\040\163\141\155\145\040\143\154\157\143\153",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L91;
}
L93:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v514=spv_signals[29].value;
spv_v v515=spv_signals[30].value;
spv_v v516 SPV_TEMP=spv_hold(spv_sformat("\156\157\040\157\166\145\162\146\154\157\167\040\057\040\165\156\144\145\162\146\154\157\167\040\151\156\040\156\157\162\155\141\154\040\164\162\141\146\146\151\143\040\050\045\060\144\040\057\040\045\060\144\051",(spv_arg[]){{v514,NULL,1,0,0,NULL},{v515,NULL,1,0,0,NULL},},2,UINT64_C(1000),"\164\142\137\146\151\146\157"));
spv_v v517=spv_signals[29].value;
spv_v v518=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v519=(v517.x|v517.z|v518.x|v518.z)?spv_binary(SPV_Equality,v517,v518,1,1,1):((spv_v){(v517.a^UINT64_C(2147483648))==(v518.a^UINT64_C(2147483648)),0,0,1,0});
spv_v v520=spv_known(0,1);
if(spv_truth(v519)==0){spv_assign(&v520,spv_known(0,1));
}else{
spv_v v521=spv_signals[30].value;
spv_v v522=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v523=(v521.x|v521.z|v522.x|v522.z)?spv_binary(SPV_Equality,v521,v522,1,1,1):((spv_v){(v521.a^UINT64_C(2147483648))==(v522.a^UINT64_C(2147483648)),0,0,1,0});
spv_assign(&v520,spv_binary(SPV_LogicalAnd,v519,v523,1,0,0));}
spv_v arguments_524[]={spv_hold(v516),spv_hold(v520),};
spv_call_values call_524 SPV_CALL_TEMP={2,arguments_524};
spv_reference references_524[]={{0},{0},};
spv_v v525 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_524,references_524));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L92;
}
L94:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v526 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(6647152),UINT64_C(0),UINT64_C(0)},}));
spv_v v527 SPV_TEMP=spv_hold(spv_string_from_packed(v526));
spv_v arguments_528[]={spv_hold(v527),};
spv_call_values call_528 SPV_CALL_TEMP={1,arguments_528};
spv_reference references_528[]={{0},};
spv_v v529 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_528,references_528));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L93;
}
L95:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v530=((spv_v){.a=(uint32_t)spv_seq_size(spv_signals[28].value),.w=32});
spv_v v531=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_v v532=(v530.x|v530.z|v531.x|v531.z)?spv_binary(SPV_GreaterThan,v530,v531,1,1,1):((spv_v){(v530.a^UINT64_C(2147483648))>(v531.a^UINT64_C(2147483648)),0,0,1,0});
if(spv_truth(v532)==1)goto L97;
goto L94;
}
L96:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L95;
}
L97:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=96;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L95;
}
L98:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v533 SPV_TEMP=spv_hold(spv_literal(192,(const spv_word[]){{UINT64_C(2338619869167511907),UINT64_C(0),UINT64_C(0)},{UINT64_C(7286949959874932589),UINT64_C(0),UINT64_C(0)},{UINT64_C(7018425048358745192),UINT64_C(0),UINT64_C(0)},}));
spv_v v534 SPV_TEMP=spv_hold(spv_string_from_packed(v533));
spv_v arguments_535[]={spv_hold(v534),};
spv_call_values call_535 SPV_CALL_TEMP={1,arguments_535};
spv_reference references_535[]={{0},};
spv_v v536 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_535,references_535));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L95;
}
L99:{
SPV_COVER_BLOCK_21_0(((spv_v){0}));
goto L98;
}
L100:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v554=(*spv_task_local(frame_id,0));
spv_v v555=((spv_v){UINT64_C(300),UINT64_C(0),UINT64_C(0),32,0});
spv_v v556=(v554.x|v554.z|v555.x|v555.z)?spv_binary(SPV_LessThan,v554,v555,1,1,1):((spv_v){(v554.a^UINT64_C(2147483648))<(v555.a^UINT64_C(2147483648)),0,0,1,0});
if(!(v556).a)goto L99;
goto L106;
}
L101:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v537=(*spv_task_local(frame_id,0));
spv_v v538=((spv_v){(v537.a+UINT64_C(1))&UINT64_C(4294967295),0,0,32,0});
spv_local_store(&(*spv_task_local(frame_id,0)),0,32,v538,0,32);
goto L100;
}
L102:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L101;
}
L103:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v539 SPV_TEMP=spv_hold(spv_known(spv_urandom(),32));
spv_v v540 SPV_TEMP=spv_hold(spv_known(spv_urandom(),32));
spv_v v541 SPV_TEMP=spv_hold(spv_known(spv_urandom(),32));
spv_v arguments_542[]={spv_hold(v539),spv_hold(v540),spv_hold(v541),};
spv_call_values call_542 SPV_CALL_TEMP={3,arguments_542};
spv_reference references_542[]={{0},{0},{0},};
p->pc=102;spv_task_start(pid,4,spv_known(0,0),arguments_542,references_542);return;
goto L101;
}
L104:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L101;
}
L105:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=104;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L101;
}
L106:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v543=((spv_v){.a=(uint32_t)spv_seq_size(spv_signals[28].value),.w=32});
spv_v v544=((spv_v){UINT64_C(3),UINT64_C(0),UINT64_C(0),32,0});
spv_v v545=(v543.x|v543.z|v544.x|v544.z)?spv_binary(SPV_LessThanEqual,v543,v544,1,1,1):((spv_v){(v543.a^UINT64_C(2147483648))<=(v544.a^UINT64_C(2147483648)),0,0,1,0});
spv_v v546=spv_known(0,1);
if(spv_truth(v545)==0){spv_assign(&v546,spv_known(0,1));
}else{
spv_v v547=((spv_v){.a=(uint32_t)spv_seq_size(spv_signals[28].value),.w=32});
spv_v v548=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_v v549=(v547.x|v547.z|v548.x|v548.z)?spv_binary(SPV_Equality,v547,v548,1,1,1):((spv_v){(v547.a^UINT64_C(2147483648))==(v548.a^UINT64_C(2147483648)),0,0,1,0});
spv_v v550=spv_known(0,1);
if(spv_truth(v549)==1){spv_assign(&v550,spv_known(1,1));
}else{
spv_v v551={.a=UINT64_C(0),.w=32};
spv_v v552={.a=UINT64_C(1),.w=32};
spv_v v553 SPV_TEMP=spv_hold(spv_known(spv_urandom_range(spv_rand_bound(v551),spv_rand_bound(v552)),32));
spv_assign(&v550,spv_binary(SPV_LogicalOr,v549,v553,1,0,0));}
spv_assign(&v546,spv_binary(SPV_LogicalAnd,v545,v550,1,0,0));}
if(v546.a)goto L103;
goto L105;
}
L107:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v557=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_task_rebind(frame_id,0,spv_cast(v557,32,1,1));
goto L100;
}
L108:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v558=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_task_rebind(frame_id,0,spv_cast(v558,32,1,1));
goto L107;
}
L109:{
SPV_COVER_BLOCK_21_1(((spv_v){0}));
goto L108;
}
L110:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L109;
}
L111:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=110;spv_task_start(pid,5,spv_known(0,0),NULL,NULL);return;
goto L109;
}
L112:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\124\145\163\164\040\067\072\040\156\157\162\155\141\154\040\164\162\141\146\146\151\143\054\040\162\141\156\144\157\155\040\144\141\164\141",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L111;
}
L113:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v559 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(6647152),UINT64_C(0),UINT64_C(0)},}));
spv_v v560 SPV_TEMP=spv_hold(spv_string_from_packed(v559));
spv_v arguments_561[]={spv_hold(v560),};
spv_call_values call_561 SPV_CALL_TEMP={1,arguments_561};
spv_reference references_561[]={{0},};
spv_v v562 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_561,references_561));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L112;
}
L114:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v563=((spv_v){UINT64_C(2),UINT64_C(0),UINT64_C(0),3,0});
spv_store_whole(16,3,v563);
goto L113;
}
L115:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L114;
}
L116:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=115;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L114;
}
L117:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v564 SPV_TEMP=spv_hold(spv_literal(304,(const spv_word[]){{UINT64_C(7885931011106480177),UINT64_C(0),UINT64_C(0)},{UINT64_C(7020106244609564517),UINT64_C(0),UINT64_C(0)},{UINT64_C(7311142560153545760),UINT64_C(0),UINT64_C(0)},{UINT64_C(8028902325121458284),UINT64_C(0),UINT64_C(0)},{UINT64_C(127991944672104),UINT64_C(0),UINT64_C(0)},}));
spv_v v565 SPV_TEMP=spv_hold(spv_string_from_packed(v564));
spv_v arguments_566[]={spv_hold(v565),};
spv_call_values call_566 SPV_CALL_TEMP={1,arguments_566};
spv_reference references_566[]={{0},};
spv_v v567 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_566,references_566));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L116;
}
L118:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L117;
}
L119:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=118;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L117;
}
L120:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v568 SPV_TEMP=spv_hold(spv_literal(304,(const spv_word[]){{UINT64_C(7885931011106480176),UINT64_C(0),UINT64_C(0)},{UINT64_C(7020106244609564517),UINT64_C(0),UINT64_C(0)},{UINT64_C(7311142560153611296),UINT64_C(0),UINT64_C(0)},{UINT64_C(8028902325121458284),UINT64_C(0),UINT64_C(0)},{UINT64_C(127991944672104),UINT64_C(0),UINT64_C(0)},}));
spv_v v569 SPV_TEMP=spv_hold(spv_string_from_packed(v568));
spv_v arguments_570[]={spv_hold(v569),};
spv_call_values call_570 SPV_CALL_TEMP={1,arguments_570};
spv_reference references_570[]={{0},};
spv_v v571 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_570,references_570));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L119;
}
L121:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[6]){p->count[6]--;goto L123;
}goto L120;
}
L122:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L121;
}
L123:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=122;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L121;
}
L124:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v572=((spv_v){UINT64_C(2),UINT64_C(0),UINT64_C(0),32,0});
p->count[6]=spv_unknown(v572)||spv_negative(v572)?0:v572.a;
goto L121;
}
L125:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L124;
}
L126:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v573={.a=UINT64_C(1616994915),.w=32};
spv_v v574={.a=UINT64_C(1886483059),.w=32};
spv_v v575={.a=UINT64_C(2155971203),.w=32};
spv_v arguments_576[]={spv_hold(v573),spv_hold(v574),spv_hold(v575),};
spv_call_values call_576 SPV_CALL_TEMP={3,arguments_576};
spv_reference references_576[]={{0},{0},{0},};
p->pc=125;spv_task_start(pid,4,spv_known(0,0),arguments_576,references_576);return;
goto L124;
}
L127:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v577={.a=UINT64_C(1),.w=3};
spv_store_whole(16,3,v577);
goto L126;
}
L128:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L127;
}
L129:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=128;
spv_subscribe(pid,22);
return;
}
L130:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v578 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(6647152),UINT64_C(0),UINT64_C(0)},}));
spv_v v579 SPV_TEMP=spv_hold(spv_string_from_packed(v578));
spv_v arguments_580[]={spv_hold(v579),};
spv_call_values call_580 SPV_CALL_TEMP={1,arguments_580};
spv_reference references_580[]={{0},};
spv_v v581 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_580,references_580));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L129;
}
L131:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L130;
}
L132:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=131;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L130;
}
L133:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v582 SPV_TEMP=spv_hold(spv_literal(200,(const spv_word[]){{UINT64_C(7885931011106480177),UINT64_C(0),UINT64_C(0)},{UINT64_C(7020106244609564517),UINT64_C(0),UINT64_C(0)},{UINT64_C(7311142560153545760),UINT64_C(0),UINT64_C(0)},{UINT64_C(108),UINT64_C(0),UINT64_C(0)},}));
spv_v v583 SPV_TEMP=spv_hold(spv_string_from_packed(v582));
spv_v arguments_584[]={spv_hold(v583),};
spv_call_values call_584 SPV_CALL_TEMP={1,arguments_584};
spv_reference references_584[]={{0},};
spv_v v585 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_584,references_584));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L132;
}
L134:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L133;
}
L135:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=134;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L133;
}
L136:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v586 SPV_TEMP=spv_hold(spv_literal(200,(const spv_word[]){{UINT64_C(7885931011106480177),UINT64_C(0),UINT64_C(0)},{UINT64_C(7020106244609564517),UINT64_C(0),UINT64_C(0)},{UINT64_C(7311142560153611296),UINT64_C(0),UINT64_C(0)},{UINT64_C(108),UINT64_C(0),UINT64_C(0)},}));
spv_v v587 SPV_TEMP=spv_hold(spv_string_from_packed(v586));
spv_v arguments_588[]={spv_hold(v587),};
spv_call_values call_588 SPV_CALL_TEMP={1,arguments_588};
spv_reference references_588[]={{0},};
spv_v v589 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_588,references_588));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L135;
}
L137:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L136;
}
L138:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=137;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L136;
}
L139:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v590 SPV_TEMP=spv_hold(spv_literal(200,(const spv_word[]){{UINT64_C(7885931011106480176),UINT64_C(0),UINT64_C(0)},{UINT64_C(7020106244609564517),UINT64_C(0),UINT64_C(0)},{UINT64_C(7311142560153676832),UINT64_C(0),UINT64_C(0)},{UINT64_C(108),UINT64_C(0),UINT64_C(0)},}));
spv_v v591 SPV_TEMP=spv_hold(spv_string_from_packed(v590));
spv_v arguments_592[]={spv_hold(v591),};
spv_call_values call_592 SPV_CALL_TEMP={1,arguments_592};
spv_reference references_592[]={{0},};
spv_v v593 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_592,references_592));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L138;
}
L140:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L139;
}
L141:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=140;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L139;
}
L142:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v594 SPV_TEMP=spv_hold(spv_literal(200,(const spv_word[]){{UINT64_C(7885931011106480176),UINT64_C(0),UINT64_C(0)},{UINT64_C(7020106244609564517),UINT64_C(0),UINT64_C(0)},{UINT64_C(7311142560153742368),UINT64_C(0),UINT64_C(0)},{UINT64_C(108),UINT64_C(0),UINT64_C(0)},}));
spv_v v595 SPV_TEMP=spv_hold(spv_string_from_packed(v594));
spv_v arguments_596[]={spv_hold(v595),};
spv_call_values call_596 SPV_CALL_TEMP={1,arguments_596};
spv_reference references_596[]={{0},};
spv_v v597 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_596,references_596));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L141;
}
L143:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L142;
}
L144:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v598={.a=UINT64_C(66051),.w=32};
spv_v v599={.a=UINT64_C(269554195),.w=32};
spv_v v600={.a=UINT64_C(539042339),.w=32};
spv_v arguments_601[]={spv_hold(v598),spv_hold(v599),spv_hold(v600),};
spv_call_values call_601 SPV_CALL_TEMP={3,arguments_601};
spv_reference references_601[]={{0},{0},{0},};
p->pc=143;spv_task_start(pid,4,spv_known(0,0),arguments_601,references_601);return;
goto L142;
}
L145:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L144;
}
L146:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=145;spv_task_start(pid,5,spv_known(0,0),NULL,NULL);return;
goto L144;
}
L147:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\124\145\163\164\040\066\072\040\141\154\155\157\163\164\137\145\155\160\164\171",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L146;
}
L148:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v602 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(6647152),UINT64_C(0),UINT64_C(0)},}));
spv_v v603 SPV_TEMP=spv_hold(spv_string_from_packed(v602));
spv_v arguments_604[]={spv_hold(v603),};
spv_call_values call_604 SPV_CALL_TEMP={1,arguments_604};
spv_reference references_604[]={{0},};
spv_v v605 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_604,references_604));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L147;
}
L149:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v606=((spv_v){UINT64_C(6),UINT64_C(0),UINT64_C(0),3,0});
spv_store_whole(15,3,v606);
goto L148;
}
L150:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[7]){p->count[7]--;goto L152;
}goto L149;
}
L151:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L150;
}
L152:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=151;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L150;
}
L153:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v607=((spv_v){UINT64_C(3),UINT64_C(0),UINT64_C(0),32,0});
p->count[7]=spv_unknown(v607)||spv_negative(v607)?0:v607.a;
goto L150;
}
L154:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v608 SPV_TEMP=spv_hold(spv_literal(296,(const spv_word[]){{UINT64_C(7382926375796940848),UINT64_C(0),UINT64_C(0)},{UINT64_C(2333265299231700063),UINT64_C(0),UINT64_C(0)},{UINT64_C(7810779306721817388),UINT64_C(0),UINT64_C(0)},{UINT64_C(7525352679652207648),UINT64_C(0),UINT64_C(0)},{UINT64_C(499968533875),UINT64_C(0),UINT64_C(0)},}));
spv_v v609 SPV_TEMP=spv_hold(spv_string_from_packed(v608));
spv_v arguments_610[]={spv_hold(v609),};
spv_call_values call_610 SPV_CALL_TEMP={1,arguments_610};
spv_reference references_610[]={{0},};
spv_v v611 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_610,references_610));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L153;
}
L155:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L154;
}
L156:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=155;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L154;
}
L157:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v612 SPV_TEMP=spv_hold(spv_literal(296,(const spv_word[]){{UINT64_C(7382926375796940849),UINT64_C(0),UINT64_C(0)},{UINT64_C(2333265299231700063),UINT64_C(0),UINT64_C(0)},{UINT64_C(7810779306721817644),UINT64_C(0),UINT64_C(0)},{UINT64_C(7525352679652207648),UINT64_C(0),UINT64_C(0)},{UINT64_C(499968533875),UINT64_C(0),UINT64_C(0)},}));
spv_v v613 SPV_TEMP=spv_hold(spv_string_from_packed(v612));
spv_v arguments_614[]={spv_hold(v613),};
spv_call_values call_614 SPV_CALL_TEMP={1,arguments_614};
spv_reference references_614[]={{0},};
spv_v v615 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_614,references_614));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L156;
}
L158:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L157;
}
L159:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v616={.a=UINT64_C(1616994915),.w=32};
spv_v v617={.a=UINT64_C(1886483059),.w=32};
spv_v v618={.a=UINT64_C(2155971203),.w=32};
spv_v arguments_619[]={spv_hold(v616),spv_hold(v617),spv_hold(v618),};
spv_call_values call_619 SPV_CALL_TEMP={3,arguments_619};
spv_reference references_619[]={{0},{0},{0},};
p->pc=158;spv_task_start(pid,4,spv_known(0,0),arguments_619,references_619);return;
goto L157;
}
L160:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v620={.a=UINT64_C(4),.w=3};
spv_store_whole(15,3,v620);
goto L159;
}
L161:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L160;
}
L162:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=161;
spv_subscribe(pid,23);
return;
}
L163:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v621 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(6647152),UINT64_C(0),UINT64_C(0)},}));
spv_v v622 SPV_TEMP=spv_hold(spv_string_from_packed(v621));
spv_v arguments_623[]={spv_hold(v622),};
spv_call_values call_623 SPV_CALL_TEMP={1,arguments_623};
spv_reference references_623[]={{0},};
spv_v v624 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_623,references_623));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L162;
}
L164:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[8]){p->count[8]--;goto L166;
}goto L163;
}
L165:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L164;
}
L166:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=165;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L164;
}
L167:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v625=((spv_v){UINT64_C(5),UINT64_C(0),UINT64_C(0),32,0});
p->count[8]=spv_unknown(v625)||spv_negative(v625)?0:v625.a;
goto L164;
}
L168:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v626 SPV_TEMP=spv_hold(spv_literal(192,(const spv_word[]){{UINT64_C(7382926375796940848),UINT64_C(0),UINT64_C(0)},{UINT64_C(2333265299231700063),UINT64_C(0),UINT64_C(0)},{UINT64_C(7810779306721817900),UINT64_C(0),UINT64_C(0)},}));
spv_v v627 SPV_TEMP=spv_hold(spv_string_from_packed(v626));
spv_v arguments_628[]={spv_hold(v627),};
spv_call_values call_628 SPV_CALL_TEMP={1,arguments_628};
spv_reference references_628[]={{0},};
spv_v v629 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_628,references_628));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L167;
}
L169:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L168;
}
L170:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=169;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L168;
}
L171:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v630 SPV_TEMP=spv_hold(spv_literal(192,(const spv_word[]){{UINT64_C(7382926375796940849),UINT64_C(0),UINT64_C(0)},{UINT64_C(2333265299231700063),UINT64_C(0),UINT64_C(0)},{UINT64_C(7810779306721818156),UINT64_C(0),UINT64_C(0)},}));
spv_v v631 SPV_TEMP=spv_hold(spv_string_from_packed(v630));
spv_v arguments_632[]={spv_hold(v631),};
spv_call_values call_632 SPV_CALL_TEMP={1,arguments_632};
spv_reference references_632[]={{0},};
spv_v v633 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_632,references_632));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L170;
}
L172:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L171;
}
L173:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=172;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L171;
}
L174:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v634 SPV_TEMP=spv_hold(spv_literal(192,(const spv_word[]){{UINT64_C(7382926375796940849),UINT64_C(0),UINT64_C(0)},{UINT64_C(2333265299231700063),UINT64_C(0),UINT64_C(0)},{UINT64_C(7810779306721818412),UINT64_C(0),UINT64_C(0)},}));
spv_v v635 SPV_TEMP=spv_hold(spv_string_from_packed(v634));
spv_v arguments_636[]={spv_hold(v635),};
spv_call_values call_636 SPV_CALL_TEMP={1,arguments_636};
spv_reference references_636[]={{0},};
spv_v v637 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_636,references_636));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L173;
}
L175:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[9]){p->count[9]--;goto L177;
}goto L174;
}
L176:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L175;
}
L177:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=176;
spv_subscribe(pid,24);
return;
}
L178:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v638=((spv_v){UINT64_C(2),UINT64_C(0),UINT64_C(0),32,0});
p->count[9]=spv_unknown(v638)||spv_negative(v638)?0:v638.a;
goto L175;
}
L179:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L178;
}
L180:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=179;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L178;
}
L181:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L180;
}
L182:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v639={.a=UINT64_C(808530483),.w=32};
spv_v v640={.a=UINT64_C(1078018627),.w=32};
spv_v v641={.a=UINT64_C(1347506771),.w=32};
spv_v arguments_642[]={spv_hold(v639),spv_hold(v640),spv_hold(v641),};
spv_call_values call_642 SPV_CALL_TEMP={3,arguments_642};
spv_reference references_642[]={{0},{0},{0},};
p->pc=181;spv_task_start(pid,4,spv_known(0,0),arguments_642,references_642);return;
goto L180;
}
L183:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v643 SPV_TEMP=spv_hold(spv_literal(192,(const spv_word[]){{UINT64_C(7382926375796940848),UINT64_C(0),UINT64_C(0)},{UINT64_C(2333265299231700063),UINT64_C(0),UINT64_C(0)},{UINT64_C(7810779306721817644),UINT64_C(0),UINT64_C(0)},}));
spv_v v644 SPV_TEMP=spv_hold(spv_string_from_packed(v643));
spv_v arguments_645[]={spv_hold(v644),};
spv_call_values call_645 SPV_CALL_TEMP={1,arguments_645};
spv_reference references_645[]={{0},};
spv_v v646 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_645,references_645));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L182;
}
L184:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L183;
}
L185:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v647={.a=UINT64_C(66051),.w=32};
spv_v v648={.a=UINT64_C(269554195),.w=32};
spv_v v649={.a=UINT64_C(539042339),.w=32};
spv_v arguments_650[]={spv_hold(v647),spv_hold(v648),spv_hold(v649),};
spv_call_values call_650 SPV_CALL_TEMP={3,arguments_650};
spv_reference references_650[]={{0},{0},{0},};
p->pc=184;spv_task_start(pid,4,spv_known(0,0),arguments_650,references_650);return;
goto L183;
}
L186:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L185;
}
L187:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=186;spv_task_start(pid,5,spv_known(0,0),NULL,NULL);return;
goto L185;
}
L188:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\124\145\163\164\040\065\072\040\141\154\155\157\163\164\137\146\165\154\154",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L187;
}
L189:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v651 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(6647152),UINT64_C(0),UINT64_C(0)},}));
spv_v v652 SPV_TEMP=spv_hold(spv_string_from_packed(v651));
spv_v arguments_653[]={spv_hold(v652),};
spv_call_values call_653 SPV_CALL_TEMP={1,arguments_653};
spv_reference references_653[]={{0},};
spv_v v654 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_653,references_653));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L188;
}
L190:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[10]){p->count[10]--;goto L192;
}goto L189;
}
L191:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L190;
}
L192:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=191;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L190;
}
L193:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v655=((spv_v){UINT64_C(7),UINT64_C(0),UINT64_C(0),32,0});
p->count[10]=spv_unknown(v655)||spv_negative(v655)?0:v655.a;
goto L190;
}
L194:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v656 SPV_TEMP=spv_hold(spv_literal(264,(const spv_word[]){{UINT64_C(7286932453454144882),UINT64_C(0),UINT64_C(0)},{UINT64_C(8391086167912641640),UINT64_C(0),UINT64_C(0)},{UINT64_C(7523666041704505705),UINT64_C(0),UINT64_C(0)},{UINT64_C(8461256736700788596),UINT64_C(0),UINT64_C(0)},{UINT64_C(102),UINT64_C(0),UINT64_C(0)},}));
spv_v v657 SPV_TEMP=spv_hold(spv_string_from_packed(v656));
spv_v arguments_658[]={spv_hold(v657),};
spv_call_values call_658 SPV_CALL_TEMP={1,arguments_658};
spv_reference references_658[]={{0},};
spv_v v659 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_658,references_658));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L193;
}
L195:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[11]){p->count[11]--;goto L197;
}goto L194;
}
L196:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L195;
}
L197:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=196;
spv_subscribe(pid,25);
return;
}
L198:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v660=((spv_v){UINT64_C(2),UINT64_C(0),UINT64_C(0),32,0});
p->count[11]=spv_unknown(v660)||spv_negative(v660)?0:v660.a;
goto L195;
}
L199:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L198;
}
L200:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=199;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L198;
}
L201:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v661=((spv_v){.a=(uint32_t)spv_seq_size(spv_signals[28].value),.w=32});
spv_v v662 SPV_TEMP=spv_hold(spv_sformat("\167\141\151\164\151\156\147\072\040\155\157\144\145\154\040\045\060\144\040\145\170\160\145\143\164\145\144\040\070",(spv_arg[]){{v661,NULL,1,0,0,NULL},},1,UINT64_C(1000),"\164\142\137\146\151\146\157"));
spv_v v663=((spv_v){.a=(uint32_t)spv_seq_size(spv_signals[28].value),.w=32});
spv_v v664=((spv_v){UINT64_C(8),UINT64_C(0),UINT64_C(0),32,0});
spv_v v665=(v663.x|v663.z|v664.x|v664.z)?spv_binary(SPV_Equality,v663,v664,1,1,1):((spv_v){(v663.a^UINT64_C(2147483648))==(v664.a^UINT64_C(2147483648)),0,0,1,0});
spv_v arguments_666[]={spv_hold(v662),spv_hold(v665),};
spv_call_values call_666 SPV_CALL_TEMP={2,arguments_666};
spv_reference references_666[]={{0},{0},};
spv_v v667 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_666,references_666));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L200;
}
L202:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v668 SPV_TEMP=spv_hold(spv_literal(144,(const spv_word[]){{UINT64_C(8461256686386225201),UINT64_C(0),UINT64_C(0)},{UINT64_C(7598814394180051046),UINT64_C(0),UINT64_C(0)},{UINT64_C(30561),UINT64_C(0),UINT64_C(0)},}));
spv_v v669 SPV_TEMP=spv_hold(spv_string_from_packed(v668));
spv_v v670=spv_signals[10].value;
spv_v v671=spv_cast(v670,32,0,0);
spv_v v672={.a=UINT64_C(1),.w=32};
spv_v v673={.a=((v671.a^v672.a)|(v671.x^v672.x)|(v671.z^v672.z))==0,.w=1};
spv_v arguments_674[]={spv_hold(v669),spv_hold(v673),};
spv_call_values call_674 SPV_CALL_TEMP={2,arguments_674};
spv_reference references_674[]={{0},{0},};
spv_v v675 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_674,references_674));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L201;
}
L203:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v676=spv_signals[8].value;
spv_v v677 SPV_TEMP=spv_hold(spv_sformat("\167\141\151\164\151\156\147\072\040\154\145\166\145\154\040\045\060\144\040\145\170\160\145\143\164\145\144\040\067",(spv_arg[]){{v676,NULL,0,0,0,NULL},},1,UINT64_C(1000),"\164\142\137\146\151\146\157"));
spv_v v678=spv_signals[8].value;
spv_v v679=spv_cast(v678,32,0,0);
spv_v v680={.a=UINT64_C(7),.w=32};
spv_v v681={.a=((v679.a^v680.a)|(v679.x^v680.x)|(v679.z^v680.z))==0,.w=1};
spv_v arguments_682[]={spv_hold(v677),spv_hold(v681),};
spv_call_values call_682 SPV_CALL_TEMP={2,arguments_682};
spv_reference references_682[]={{0},{0},};
spv_v v683 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_682,references_682));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L202;
}
L204:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[12]){p->count[12]--;goto L206;
}goto L203;
}
L205:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L204;
}
L206:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=205;
spv_subscribe(pid,26);
return;
}
L207:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v684=((spv_v){UINT64_C(10),UINT64_C(0),UINT64_C(0),32,0});
p->count[12]=spv_unknown(v684)||spv_negative(v684)?0:v684.a;
goto L204;
}
L208:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L207;
}
L209:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v685={.a=UINT64_C(3503411923),.w=32};
spv_v v686={.a=UINT64_C(3772900067),.w=32};
spv_v v687={.a=UINT64_C(4042388211),.w=32};
spv_v arguments_688[]={spv_hold(v685),spv_hold(v686),spv_hold(v687),};
spv_call_values call_688 SPV_CALL_TEMP={3,arguments_688};
spv_reference references_688[]={{0},{0},{0},};
p->pc=208;spv_task_start(pid,4,spv_known(0,0),arguments_688,references_688);return;
goto L207;
}
L210:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L209;
}
L211:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v689={.a=UINT64_C(2694947491),.w=32};
spv_v v690={.a=UINT64_C(2964435635),.w=32};
spv_v v691={.a=UINT64_C(3233923779),.w=32};
spv_v arguments_692[]={spv_hold(v689),spv_hold(v690),spv_hold(v691),};
spv_call_values call_692 SPV_CALL_TEMP={3,arguments_692};
spv_reference references_692[]={{0},{0},{0},};
p->pc=210;spv_task_start(pid,4,spv_known(0,0),arguments_692,references_692);return;
goto L209;
}
L212:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L211;
}
L213:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=212;spv_task_start(pid,5,spv_known(0,0),NULL,NULL);return;
goto L211;
}
L214:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\124\145\163\164\040\064\072\040\142\165\162\163\164\040\163\164\157\160\160\145\144\040\142\171\040\146\165\154\154",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L213;
}
L215:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v693 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(6647152),UINT64_C(0),UINT64_C(0)},}));
spv_v v694 SPV_TEMP=spv_hold(spv_string_from_packed(v693));
spv_v arguments_695[]={spv_hold(v694),};
spv_call_values call_695 SPV_CALL_TEMP={1,arguments_695};
spv_reference references_695[]={{0},};
spv_v v696 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_695,references_695));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L214;
}
L216:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[13]){p->count[13]--;goto L218;
}goto L215;
}
L217:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L216;
}
L218:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=217;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L216;
}
L219:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v697=((spv_v){UINT64_C(4),UINT64_C(0),UINT64_C(0),32,0});
p->count[13]=spv_unknown(v697)||spv_negative(v697)?0:v697.a;
goto L216;
}
L220:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L219;
}
L221:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v698={.a=UINT64_C(1431655765),.w=32};
spv_v v699={.a=UINT64_C(1717986918),.w=32};
spv_v v700={.a=UINT64_C(2004318071),.w=32};
spv_v arguments_701[]={spv_hold(v698),spv_hold(v699),spv_hold(v700),};
spv_call_values call_701 SPV_CALL_TEMP={3,arguments_701};
spv_reference references_701[]={{0},{0},{0},};
p->pc=220;spv_task_start(pid,4,spv_known(0,0),arguments_701,references_701);return;
goto L219;
}
L222:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v702 SPV_TEMP=spv_hold(spv_literal(200,(const spv_word[]){{UINT64_C(8031924127817036645),UINT64_C(0),UINT64_C(0)},{UINT64_C(2338896958966621804),UINT64_C(0),UINT64_C(0)},{UINT64_C(7382637230012262501),UINT64_C(0),UINT64_C(0)},{UINT64_C(97),UINT64_C(0),UINT64_C(0)},}));
spv_v v703 SPV_TEMP=spv_hold(spv_string_from_packed(v702));
spv_v arguments_704[]={spv_hold(v703),};
spv_call_values call_704 SPV_CALL_TEMP={1,arguments_704};
spv_reference references_704[]={{0},};
spv_v v705 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_704,references_704));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L221;
}
L223:{
SPV_COVER_BLOCK_22_0(((spv_v){0}));
goto L222;
}
L224:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v706=spv_signals[30].value;
spv_v v707=spv_signals[32].value;
spv_v v708=(v706.x|v706.z|v707.x|v707.z)?spv_binary(SPV_Subtract,v706,v707,32,1,1):((spv_v){(v706.a-v707.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v709 SPV_TEMP=spv_hold(spv_sformat("\165\156\144\145\162\146\154\157\167\040\160\165\154\163\145\163\072\040\045\060\144\040\145\170\160\145\143\164\145\144\040\061",(spv_arg[]){{v708,NULL,1,0,0,NULL},},1,UINT64_C(1000),"\164\142\137\146\151\146\157"));
spv_v v710=spv_signals[30].value;
spv_v v711=spv_signals[32].value;
spv_v v712=(v710.x|v710.z|v711.x|v711.z)?spv_binary(SPV_Subtract,v710,v711,32,1,1):((spv_v){(v710.a-v711.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v713=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v714=(v712.x|v712.z|v713.x|v713.z)?spv_binary(SPV_Equality,v712,v713,1,1,1):((spv_v){(v712.a^UINT64_C(2147483648))==(v713.a^UINT64_C(2147483648)),0,0,1,0});
spv_v arguments_715[]={spv_hold(v709),spv_hold(v714),};
spv_call_values call_715 SPV_CALL_TEMP={2,arguments_715};
spv_reference references_715[]={{0},{0},};
spv_v v716 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_715,references_715));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L223;
}
L225:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L224;
}
L226:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=225;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L224;
}
L227:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v717=spv_signals[30].value;
spv_v v718={.a=v717.a,.w=32};
spv_store_whole(32,32,v718);
goto L226;
}
L228:{
SPV_COVER_BLOCK_22_1(((spv_v){0}));
goto L227;
}
L229:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v719=((spv_v){UINT64_C(435627783289),UINT64_C(0),UINT64_C(0),40,0});
spv_v v720 SPV_TEMP=spv_hold(spv_string_from_packed(v719));
spv_v arguments_721[]={spv_hold(v720),};
spv_call_values call_721 SPV_CALL_TEMP={1,arguments_721};
spv_reference references_721[]={{0},};
spv_v v722 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_721,references_721));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L228;
}
L230:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[14]){p->count[14]--;goto L232;
}goto L229;
}
L231:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L230;
}
L232:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=231;
spv_subscribe(pid,27);
return;
}
L233:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v723=((spv_v){UINT64_C(2),UINT64_C(0),UINT64_C(0),32,0});
p->count[14]=spv_unknown(v723)||spv_negative(v723)?0:v723.a;
goto L230;
}
L234:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L233;
}
L235:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=234;spv_task_start(pid,5,spv_known(0,0),NULL,NULL);return;
goto L233;
}
L236:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\124\145\163\164\040\063\072\040\162\145\141\144\040\167\150\151\154\145\040\145\155\160\164\171",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L235;
}
L237:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v724 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(8392774983299983726),UINT64_C(0),UINT64_C(0)},{UINT64_C(6647152),UINT64_C(0),UINT64_C(0)},}));
spv_v v725 SPV_TEMP=spv_hold(spv_string_from_packed(v724));
spv_v arguments_726[]={spv_hold(v725),};
spv_call_values call_726 SPV_CALL_TEMP={1,arguments_726};
spv_reference references_726[]={{0},};
spv_v v727 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_726,references_726));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L236;
}
L238:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[15]){p->count[15]--;goto L240;
}goto L237;
}
L239:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L238;
}
L240:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=239;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L238;
}
L241:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v728=((spv_v){UINT64_C(7),UINT64_C(0),UINT64_C(0),32,0});
p->count[15]=spv_unknown(v728)||spv_negative(v728)?0:v728.a;
goto L238;
}
L242:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v729 SPV_TEMP=spv_hold(spv_literal(176,(const spv_word[]){{UINT64_C(8098989595501228644),UINT64_C(0),UINT64_C(0)},{UINT64_C(8388065495776128880),UINT64_C(0),UINT64_C(0)},{UINT64_C(107092667363872),UINT64_C(0),UINT64_C(0)},}));
spv_v v730 SPV_TEMP=spv_hold(spv_string_from_packed(v729));
spv_v arguments_731[]={spv_hold(v730),};
spv_call_values call_731 SPV_CALL_TEMP={1,arguments_731};
spv_reference references_731[]={{0},};
spv_v v732 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_731,references_731));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L241;
}
L243:{
SPV_COVER_BLOCK_23_0(((spv_v){0}));
goto L242;
}
L244:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v733=spv_signals[29].value;
spv_v v734=spv_signals[31].value;
spv_v v735=(v733.x|v733.z|v734.x|v734.z)?spv_binary(SPV_Subtract,v733,v734,32,1,1):((spv_v){(v733.a-v734.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v736 SPV_TEMP=spv_hold(spv_sformat("\157\166\145\162\146\154\157\167\040\160\165\154\163\145\163\072\040\045\060\144\040\145\170\160\145\143\164\145\144\040\061",(spv_arg[]){{v735,NULL,1,0,0,NULL},},1,UINT64_C(1000),"\164\142\137\146\151\146\157"));
spv_v v737=spv_signals[29].value;
spv_v v738=spv_signals[31].value;
spv_v v739=(v737.x|v737.z|v738.x|v738.z)?spv_binary(SPV_Subtract,v737,v738,32,1,1):((spv_v){(v737.a-v738.a)&UINT64_C(4294967295),0,0,32,0});
spv_v v740=((spv_v){UINT64_C(1),UINT64_C(0),UINT64_C(0),32,0});
spv_v v741=(v739.x|v739.z|v740.x|v740.z)?spv_binary(SPV_Equality,v739,v740,1,1,1):((spv_v){(v739.a^UINT64_C(2147483648))==(v740.a^UINT64_C(2147483648)),0,0,1,0});
spv_v arguments_742[]={spv_hold(v736),spv_hold(v741),};
spv_call_values call_742 SPV_CALL_TEMP={2,arguments_742};
spv_reference references_742[]={{0},{0},};
spv_v v743 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_742,references_742));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L243;
}
L245:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L244;
}
L246:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v744={.a=UINT64_C(286331153),.w=32};
spv_v v745={.a=UINT64_C(572662306),.w=32};
spv_v v746={.a=UINT64_C(858993459),.w=32};
spv_v arguments_747[]={spv_hold(v744),spv_hold(v745),spv_hold(v746),};
spv_call_values call_747 SPV_CALL_TEMP={3,arguments_747};
spv_reference references_747[]={{0},{0},{0},};
p->pc=245;spv_task_start(pid,4,spv_known(0,0),arguments_747,references_747);return;
goto L244;
}
L247:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v748=spv_signals[29].value;
spv_v v749={.a=v748.a,.w=32};
spv_store_whole(31,32,v749);
goto L246;
}
L248:{
SPV_COVER_BLOCK_23_1(((spv_v){0}));
goto L247;
}
L249:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v750 SPV_TEMP=spv_hold(spv_literal(264,(const spv_word[]){{UINT64_C(7286932453454144882),UINT64_C(0),UINT64_C(0)},{UINT64_C(8391086167912641640),UINT64_C(0),UINT64_C(0)},{UINT64_C(7523666041704505705),UINT64_C(0),UINT64_C(0)},{UINT64_C(8461256736700788596),UINT64_C(0),UINT64_C(0)},{UINT64_C(102),UINT64_C(0),UINT64_C(0)},}));
spv_v v751 SPV_TEMP=spv_hold(spv_string_from_packed(v750));
spv_v arguments_752[]={spv_hold(v751),};
spv_call_values call_752 SPV_CALL_TEMP={1,arguments_752};
spv_reference references_752[]={{0},};
spv_v v753 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_752,references_752));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L248;
}
L250:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(p->count[16]){p->count[16]--;goto L252;
}goto L249;
}
L251:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L250;
}
L252:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=251;
spv_subscribe(pid,28);
return;
}
L253:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v754=((spv_v){UINT64_C(2),UINT64_C(0),UINT64_C(0),32,0});
p->count[16]=spv_unknown(v754)||spv_negative(v754)?0:v754.a;
goto L250;
}
L254:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L253;
}
L255:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=254;spv_task_start(pid,3,spv_known(0,0),NULL,NULL);return;
goto L253;
}
L256:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L255;
}
L257:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v755={.a=UINT64_C(3503411923),.w=32};
spv_v v756={.a=UINT64_C(3772900067),.w=32};
spv_v v757={.a=UINT64_C(4042388211),.w=32};
spv_v arguments_758[]={spv_hold(v755),spv_hold(v756),spv_hold(v757),};
spv_call_values call_758 SPV_CALL_TEMP={3,arguments_758};
spv_reference references_758[]={{0},{0},{0},};
p->pc=256;spv_task_start(pid,4,spv_known(0,0),arguments_758,references_758);return;
goto L255;
}
L258:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L257;
}
L259:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v759={.a=UINT64_C(2694947491),.w=32};
spv_v v760={.a=UINT64_C(2964435635),.w=32};
spv_v v761={.a=UINT64_C(3233923779),.w=32};
spv_v arguments_762[]={spv_hold(v759),spv_hold(v760),spv_hold(v761),};
spv_call_values call_762 SPV_CALL_TEMP={3,arguments_762};
spv_reference references_762[]={{0},{0},{0},};
p->pc=258;spv_task_start(pid,4,spv_known(0,0),arguments_762,references_762);return;
goto L257;
}
L260:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L259;
}
L261:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=260;spv_task_start(pid,5,spv_known(0,0),NULL,NULL);return;
goto L259;
}
L262:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\124\145\163\164\040\062\072\040\167\162\151\164\145\040\167\150\151\154\145\040\146\165\154\154",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L261;
}
L263:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v763 SPV_TEMP=spv_hold(spv_literal(328,(const spv_word[]){{UINT64_C(7813594859602911280),UINT64_C(0),UINT64_C(0)},{UINT64_C(4188476770445783654),UINT64_C(0),UINT64_C(0)},{UINT64_C(7286944496508759141),UINT64_C(0),UINT64_C(0)},{UINT64_C(7310503732320433256),UINT64_C(0),UINT64_C(0)},{UINT64_C(7382637230012130675),UINT64_C(0),UINT64_C(0)},{UINT64_C(97),UINT64_C(0),UINT64_C(0)},}));
spv_v v764 SPV_TEMP=spv_hold(spv_string_from_packed(v763));
spv_v v765=spv_signals[14].value;
spv_v v766=spv_cast(v765,32,0,0);
spv_v v767={.a=UINT64_C(0),.w=32};
spv_v v768={.a=((v766.a^v767.a)|(v766.x^v767.x)|(v766.z^v767.z))==0,.w=1};
spv_v arguments_769[]={spv_hold(v764),spv_hold(v768),};
spv_call_values call_769 SPV_CALL_TEMP={2,arguments_769};
spv_reference references_769[]={{0},{0},};
spv_v v770 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_769,references_769));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L262;
}
L264:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v771 SPV_TEMP=spv_hold(spv_literal(320,(const spv_word[]){{UINT64_C(7813594859602911280),UINT64_C(0),UINT64_C(0)},{UINT64_C(7294178209579758182),UINT64_C(0),UINT64_C(0)},{UINT64_C(7522454406883992684),UINT64_C(0),UINT64_C(0)},{UINT64_C(8315179969566089332),UINT64_C(0),UINT64_C(0)},{UINT64_C(7018425048358744677),UINT64_C(0),UINT64_C(0)},}));
spv_v v772 SPV_TEMP=spv_hold(spv_string_from_packed(v771));
spv_v v773=spv_signals[13].value;
spv_v v774=spv_cast(v773,32,0,0);
spv_v v775={.a=UINT64_C(0),.w=32};
spv_v v776={.a=((v774.a^v775.a)|(v774.x^v775.x)|(v774.z^v775.z))==0,.w=1};
spv_v arguments_777[]={spv_hold(v772),spv_hold(v776),};
spv_call_values call_777 SPV_CALL_TEMP={2,arguments_777};
spv_reference references_777[]={{0},{0},};
spv_v v778 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_777,references_777));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L263;
}
L265:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v779 SPV_TEMP=spv_hold(spv_literal(200,(const spv_word[]){{UINT64_C(7286944496508759141),UINT64_C(0),UINT64_C(0)},{UINT64_C(7310503732320433256),UINT64_C(0),UINT64_C(0)},{UINT64_C(7382637230012130675),UINT64_C(0),UINT64_C(0)},{UINT64_C(97),UINT64_C(0),UINT64_C(0)},}));
spv_v v780 SPV_TEMP=spv_hold(spv_string_from_packed(v779));
spv_v arguments_781[]={spv_hold(v780),};
spv_call_values call_781 SPV_CALL_TEMP={1,arguments_781};
spv_reference references_781[]={{0},};
spv_v v782 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_781,references_781));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L264;
}
L266:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L265;
}
L267:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=266;
spv_subscribe(pid,29);
return;
}
L268:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L267;
}
L269:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=268;spv_task_start(pid,5,spv_known(0,0),NULL,NULL);return;
goto L267;
}
L270:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v783 SPV_TEMP=spv_hold(spv_literal(240,(const spv_word[]){{UINT64_C(7286944496508759141),UINT64_C(0),UINT64_C(0)},{UINT64_C(7310503732320433256),UINT64_C(0),UINT64_C(0)},{UINT64_C(2338608890057483635),UINT64_C(0),UINT64_C(0)},{UINT64_C(108187649798757),UINT64_C(0),UINT64_C(0)},}));
spv_v v784 SPV_TEMP=spv_hold(spv_string_from_packed(v783));
spv_v arguments_785[]={spv_hold(v784),};
spv_call_values call_785 SPV_CALL_TEMP={1,arguments_785};
spv_reference references_785[]={{0},};
spv_v v786 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_785,references_785));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L269;
}
L271:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v *returned=spv_task_returned_arguments(pid);
spv_task_release_returned(pid);
goto L270;
}
L272:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v787={.a=UINT64_C(16909060),.w=32};
spv_v v788={.a=UINT64_C(286397204),.w=32};
spv_v v789={.a=UINT64_C(555885348),.w=32};
spv_v arguments_790[]={spv_hold(v787),spv_hold(v788),spv_hold(v789),};
spv_call_values call_790 SPV_CALL_TEMP={3,arguments_790};
spv_reference references_790[]={{0},{0},{0},};
p->pc=271;spv_task_start(pid,4,spv_known(0,0),arguments_790,references_790);return;
goto L270;
}
L273:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v791 SPV_TEMP=spv_hold(spv_literal(216,(const spv_word[]){{UINT64_C(7813594859602911280),UINT64_C(0),UINT64_C(0)},{UINT64_C(4188476770445783654),UINT64_C(0),UINT64_C(0)},{UINT64_C(7309940820876158324),UINT64_C(0),UINT64_C(0)},{UINT64_C(6383220),UINT64_C(0),UINT64_C(0)},}));
spv_v v792 SPV_TEMP=spv_hold(spv_string_from_packed(v791));
spv_v v793=spv_signals[14].value;
spv_v v794=spv_cast(v793,32,0,0);
spv_v v795={.a=UINT64_C(0),.w=32};
spv_v v796={.a=((v794.a^v795.a)|(v794.x^v795.x)|(v794.z^v795.z))==0,.w=1};
spv_v arguments_797[]={spv_hold(v792),spv_hold(v796),};
spv_call_values call_797 SPV_CALL_TEMP={2,arguments_797};
spv_reference references_797[]={{0},{0},};
spv_v v798 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_797,references_797));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L272;
}
L274:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v799 SPV_TEMP=spv_hold(spv_literal(208,(const spv_word[]){{UINT64_C(7813594859602911280),UINT64_C(0),UINT64_C(0)},{UINT64_C(8375042120148677222),UINT64_C(0),UINT64_C(0)},{UINT64_C(8387235364731188069),UINT64_C(0),UINT64_C(0)},{UINT64_C(24934),UINT64_C(0),UINT64_C(0)},}));
spv_v v800 SPV_TEMP=spv_hold(spv_string_from_packed(v799));
spv_v v801=spv_signals[13].value;
spv_v v802=spv_cast(v801,32,0,0);
spv_v v803={.a=UINT64_C(0),.w=32};
spv_v v804={.a=((v802.a^v803.a)|(v802.x^v803.x)|(v802.z^v803.z))==0,.w=1};
spv_v arguments_805[]={spv_hold(v800),spv_hold(v804),};
spv_call_values call_805 SPV_CALL_TEMP={2,arguments_805};
spv_reference references_805[]={{0},{0},};
spv_v v806 SPV_TEMP=spv_hold(spv_fn_1(spv_known(0,0),arguments_805,references_805));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L273;
}
L275:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v807 SPV_TEMP=spv_hold(spv_literal(88,(const spv_word[]){{UINT64_C(7309940820876158324),UINT64_C(0),UINT64_C(0)},{UINT64_C(6383220),UINT64_C(0),UINT64_C(0)},}));
spv_v v808 SPV_TEMP=spv_hold(spv_string_from_packed(v807));
spv_v arguments_809[]={spv_hold(v808),};
spv_call_values call_809 SPV_CALL_TEMP={1,arguments_809};
spv_reference references_809[]={{0},};
spv_v v810 SPV_TEMP=spv_hold(spv_fn_0(spv_known(0,0),arguments_809,references_809));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L274;
}
L276:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
if(spv_processes[pid].case_reports)spv_case_flush(pid);
if(spv_assert_proc_heads||spv_processes[pid].deferred_assert_reports[0]||spv_processes[pid].deferred_assert_reports[1])spv_assert_deferred_flush(pid);
goto L275;
}
L277:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=276;
spv_subscribe(pid,30);
return;
}
L278:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_display("\124\145\163\164\040\061\072\040\162\145\163\145\164",NULL,0,1,UINT64_C(1000),"\164\142\137\146\151\146\157");
goto L277;
}
L279:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v811={.a=UINT64_C(1),.w=1};
spv_store_whole(1,1,v811);
goto L278;
}
L280:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
p->pc=279;
spv_delay(pid,UINT64_C(20000));return;
}
L281:{
if(spv_deferred_n||spv_object_allocations>=1024)spv_temp_sweep();
spv_v v812 SPV_TEMP=spv_hold(spv_fn_5(spv_known(0,0),NULL,NULL));
if(spv_finished||(spv_current_pid<spv_process_n&&spv_processes[spv_current_pid].done)){return;
}
p=spv_task_require(frame_id);
goto L280;
}
}
static int spv_initialize_0(void){
spv_task_types[3]=(spv_task_desc){1,0,0,11,spv_task_run_2,spv_task_initial_2,spv_task_cleanup_2};
spv_task_types[4]=(spv_task_desc){4,3,1,22,spv_task_run_3,spv_task_initial_3,spv_task_cleanup_3};
spv_task_types[5]=(spv_task_desc){0,0,1,11,spv_task_run_4,spv_task_initial_4,spv_task_cleanup_4};
spv_task_types[7]=(spv_task_desc){6,3,1,30,spv_task_run_6,spv_task_initial_6,spv_task_cleanup_6};
spv_task_types[8]=(spv_task_desc){1,0,0,10,spv_proc_0,spv_proc_initial_0,spv_proc_cleanup_0};
spv_task_types[9]=(spv_task_desc){0,0,0,8,spv_proc_1,spv_proc_initial_1,spv_proc_cleanup_1};
spv_task_types[10]=(spv_task_desc){0,0,0,20,spv_proc_2,spv_proc_initial_2,spv_proc_cleanup_2};
spv_task_types[11]=(spv_task_desc){0,0,0,7,spv_proc_3,spv_proc_initial_3,spv_proc_cleanup_3};
spv_task_types[12]=(spv_task_desc){0,0,0,7,spv_proc_4,spv_proc_initial_4,spv_proc_cleanup_4};
spv_task_types[13]=(spv_task_desc){0,0,0,10,spv_proc_5,spv_proc_initial_5,spv_proc_cleanup_5};
spv_task_types[16]=(spv_task_desc){0,0,0,2,spv_proc_8,spv_proc_initial_8,spv_proc_cleanup_8};
spv_task_types[17]=(spv_task_desc){0,0,0,6,spv_proc_9,spv_proc_initial_9,spv_proc_cleanup_9};
spv_task_types[18]=(spv_task_desc){0,0,0,3,spv_proc_10,spv_proc_initial_10,spv_proc_cleanup_10};
spv_task_types[19]=(spv_task_desc){1,0,17,281,spv_proc_11,spv_proc_initial_11,spv_proc_cleanup_11};
spv_seq_types[1]=(spv_seq_desc){spv_seq_default_1,UINT64_C(0),1,0};
spv_signals[0].two=0;spv_signals[0].net_kind=SPV_NET_WIRE;spv_signals[0].strengths=0;spv_signals[0].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[0].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[1].two=0;spv_signals[1].net_kind=SPV_NET_WIRE;spv_signals[1].strengths=0;spv_signals[1].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[1].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[1].direct_watchers=1;
spv_signals[2].two=0;spv_signals[2].net_kind=SPV_NET_WIRE;spv_signals[2].strengths=0;spv_signals[2].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[2].value,((spv_v){UINT64_C(0),UINT64_C(4294967295),UINT64_C(0),32,0}));
spv_signals[3].two=0;spv_signals[3].net_kind=SPV_NET_WIRE;spv_signals[3].strengths=0;spv_signals[3].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[3].value,((spv_v){UINT64_C(0),UINT64_C(4294967295),UINT64_C(0),32,0}));
spv_signals[4].two=0;spv_signals[4].net_kind=SPV_NET_WIRE;spv_signals[4].strengths=0;spv_signals[4].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[4].value,((spv_v){UINT64_C(0),UINT64_C(4294967295),UINT64_C(0),32,0}));
spv_signals[5].two=0;spv_signals[5].net_kind=SPV_NET_WIRE;spv_signals[5].strengths=0;spv_signals[5].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[5].value,((spv_v){UINT64_C(0),UINT64_C(16777215),UINT64_C(0),24,0}));
spv_signals[6].two=0;spv_signals[6].net_kind=SPV_NET_WIRE;spv_signals[6].strengths=0;spv_signals[6].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[6].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[7].two=0;spv_signals[7].net_kind=SPV_NET_WIRE;spv_signals[7].strengths=0;spv_signals[7].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[7].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[8].two=0;spv_signals[8].net_kind=SPV_NET_WIRE;spv_signals[8].strengths=0;spv_signals[8].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[8].value,((spv_v){UINT64_C(0),UINT64_C(15),UINT64_C(0),4,0}));
spv_signals[9].two=0;spv_signals[9].net_kind=SPV_NET_WIRE;spv_signals[9].strengths=0;spv_signals[9].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[9].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[10].two=0;spv_signals[10].net_kind=SPV_NET_WIRE;spv_signals[10].strengths=0;spv_signals[10].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[10].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[11].two=0;spv_signals[11].net_kind=SPV_NET_WIRE;spv_signals[11].strengths=0;spv_signals[11].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[11].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[12].two=0;spv_signals[12].net_kind=SPV_NET_WIRE;spv_signals[12].strengths=0;spv_signals[12].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[12].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[13].two=0;spv_signals[13].net_kind=SPV_NET_WIRE;spv_signals[13].strengths=0;spv_signals[13].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[13].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[14].two=0;spv_signals[14].net_kind=SPV_NET_WIRE;spv_signals[14].strengths=0;spv_signals[14].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[14].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[15].two=0;spv_signals[15].net_kind=SPV_NET_WIRE;spv_signals[15].strengths=0;spv_signals[15].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[15].value,((spv_v){UINT64_C(0),UINT64_C(7),UINT64_C(0),3,0}));
spv_signals[16].two=0;spv_signals[16].net_kind=SPV_NET_WIRE;spv_signals[16].strengths=0;spv_signals[16].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[16].value,((spv_v){UINT64_C(0),UINT64_C(7),UINT64_C(0),3,0}));
spv_signals[17].two=0;spv_signals[17].net_kind=SPV_NET_WIRE;spv_signals[17].strengths=0;spv_signals[17].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[17].value,spv_fill(1,3));
spv_signals[18].two=0;spv_signals[18].net_kind=SPV_NET_WIRE;spv_signals[18].strengths=0;spv_signals[18].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[18].value,spv_fill(1,3));
spv_signals[19].two=0;spv_signals[19].net_kind=SPV_NET_WIRE;spv_signals[19].strengths=0;spv_signals[19].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[19].value,spv_literal(72,(const spv_word[]){{UINT64_C(0),UINT64_C(18446744073709551615),UINT64_C(0)},{UINT64_C(0),UINT64_C(255),UINT64_C(0)},}));
spv_signals[20].two=0;spv_signals[20].net_kind=SPV_NET_WIRE;spv_signals[20].strengths=0;spv_signals[20].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[20].value,spv_literal(72,(const spv_word[]){{UINT64_C(0),UINT64_C(18446744073709551615),UINT64_C(0)},{UINT64_C(0),UINT64_C(255),UINT64_C(0)},}));
spv_signals[21].two=0;spv_signals[21].net_kind=SPV_NET_WIRE;spv_signals[21].strengths=0;spv_signals[21].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[21].value,((spv_v){UINT64_C(0),UINT64_C(3),UINT64_C(0),2,0}));
spv_signals[22].two=0;spv_signals[22].net_kind=SPV_NET_WIRE;spv_signals[22].strengths=0;spv_signals[22].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[22].value,((spv_v){UINT64_C(0),UINT64_C(1),UINT64_C(0),1,0}));
spv_signals[23].two=0;spv_signals[23].net_kind=SPV_NET_WIRE;spv_signals[23].strengths=0;spv_signals[23].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[23].value,spv_literal(192,(const spv_word[]){{UINT64_C(0),UINT64_C(18446744073709551615),UINT64_C(0)},{UINT64_C(0),UINT64_C(18446744073709551615),UINT64_C(0)},{UINT64_C(0),UINT64_C(18446744073709551615),UINT64_C(0)},}));
spv_signals[24].two=0;spv_signals[24].net_kind=SPV_NET_WIRE;spv_signals[24].strengths=0;spv_signals[24].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[24].value,((spv_v){UINT64_C(0),UINT64_C(7),UINT64_C(0),3,0}));
spv_signals[25].two=0;spv_signals[25].net_kind=SPV_NET_WIRE;spv_signals[25].strengths=0;spv_signals[25].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[25].value,((spv_v){UINT64_C(0),UINT64_C(7),UINT64_C(0),3,0}));
spv_signals[26].two=0;spv_signals[26].net_kind=SPV_NET_WIRE;spv_signals[26].strengths=0;spv_signals[26].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[26].value,((spv_v){UINT64_C(0),UINT64_C(7),UINT64_C(0),3,0}));
spv_signals[27].two=1;spv_signals[27].net_kind=SPV_NET_WIRE;spv_signals[27].strengths=0;spv_signals[27].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[27].value,((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
spv_signals[28].two=0;spv_signals[28].net_kind=SPV_NET_WIRE;spv_signals[28].strengths=0;spv_signals[28].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[28].value,spv_seq_empty(1));
spv_signals[29].two=1;spv_signals[29].net_kind=SPV_NET_WIRE;spv_signals[29].strengths=0;spv_signals[29].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[29].value,((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
spv_signals[30].two=1;spv_signals[30].net_kind=SPV_NET_WIRE;spv_signals[30].strengths=0;spv_signals[30].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[30].value,((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
spv_signals[31].two=1;spv_signals[31].net_kind=SPV_NET_WIRE;spv_signals[31].strengths=0;spv_signals[31].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[31].value,((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
spv_signals[32].two=1;spv_signals[32].net_kind=SPV_NET_WIRE;spv_signals[32].strengths=0;spv_signals[32].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[32].value,((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
spv_signals[33].two=1;spv_signals[33].net_kind=SPV_NET_WIRE;spv_signals[33].strengths=0;spv_signals[33].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[33].value,((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
spv_signals[34].two=1;spv_signals[34].net_kind=SPV_NET_WIRE;spv_signals[34].strengths=0;spv_signals[34].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[34].value,((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
spv_signals[35].two=1;spv_signals[35].net_kind=SPV_NET_WIRE;spv_signals[35].strengths=0;spv_signals[35].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[35].value,((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0}));
spv_signals[36].two=0;spv_signals[36].net_kind=SPV_NET_WIRE;spv_signals[36].strengths=0;spv_signals[36].charge_strength=SPV_ST_MEDIUM;spv_assign(&spv_signals[36].value,((spv_v){UINT64_C(0),UINT64_C(16777215),UINT64_C(0),24,0}));
spv_net_drivers[0]=(spv_net_driver){.signal=17,.next=spv_signals[17].drivers,.strength0=SPV_ST_STRONG,.strength1=SPV_ST_STRONG,.ambiguity=SPV_NET_RANGE_FULL};spv_signals[17].disjoint_drivers=1;spv_signals[17].drivers=1;
spv_net_drivers[1]=(spv_net_driver){.signal=18,.next=spv_signals[18].drivers,.strength0=SPV_ST_STRONG,.strength1=SPV_ST_STRONG,.ambiguity=SPV_NET_RANGE_FULL};spv_signals[18].disjoint_drivers=1;spv_signals[18].drivers=2;
spv_offsets[0]=0;
spv_links[0]=6;
spv_links[1]=7;
spv_links[2]=8;
spv_links[3]=9;
spv_links[4]=10;
spv_links[5]=11;
spv_links[6]=12;
spv_links[7]=13;
spv_links[8]=14;
spv_links[9]=15;
spv_links[10]=16;
spv_links[11]=17;
spv_links[12]=18;
spv_links[13]=19;
spv_links[14]=20;
spv_links[15]=21;
spv_links[16]=22;
spv_links[17]=23;
spv_links[18]=24;
spv_links[19]=25;
spv_links[20]=26;
spv_links[21]=27;
spv_links[22]=28;
spv_links[23]=43;
spv_offsets[1]=24;
spv_links[24]=44;
spv_offsets[2]=25;
spv_links[25]=29;
spv_offsets[3]=26;
spv_links[26]=30;
spv_offsets[4]=27;
spv_links[27]=31;
spv_offsets[5]=28;
spv_offsets[6]=28;
spv_links[28]=36;
spv_offsets[7]=29;
spv_links[29]=32;
spv_links[30]=37;
spv_offsets[8]=31;
spv_offsets[9]=31;
spv_offsets[10]=31;
spv_offsets[11]=31;
spv_offsets[12]=31;
spv_links[31]=33;
spv_offsets[13]=32;
spv_offsets[14]=32;
spv_offsets[15]=32;
spv_links[32]=38;
spv_offsets[16]=33;
spv_links[33]=39;
spv_offsets[17]=34;
spv_links[34]=0;
spv_links[35]=2;
spv_links[36]=4;
spv_offsets[18]=37;
spv_links[37]=1;
spv_links[38]=3;
spv_links[39]=5;
spv_offsets[19]=40;
spv_offsets[20]=40;
spv_offsets[21]=40;
spv_offsets[22]=40;
spv_offsets[23]=40;
spv_links[40]=34;
spv_offsets[24]=41;
spv_links[41]=40;
spv_offsets[25]=42;
spv_links[42]=41;
spv_offsets[26]=43;
spv_links[43]=35;
spv_links[44]=42;
spv_offsets[27]=45;
spv_offsets[28]=45;
spv_offsets[29]=45;
spv_offsets[30]=45;
spv_offsets[31]=45;
spv_offsets[32]=45;
spv_offsets[33]=45;
spv_offsets[34]=45;
spv_offsets[35]=45;
spv_offsets[36]=45;
spv_offsets[37]=45;
spv_field_offsets[0]=0;
spv_init_watch(0,1,1,1,spv_read_17,NULL,0);spv_watches[0].cover=0;
spv_init_watch(1,1,1,2,spv_read_18,NULL,0);spv_watches[1].cover=0;
spv_init_watch(2,2,2,1,spv_read_17,NULL,0);spv_watches[2].cover=0;
spv_init_watch(3,2,2,2,spv_read_18,NULL,0);spv_watches[3].cover=0;
spv_init_watch(4,3,3,1,spv_read_17,NULL,0);spv_watches[4].cover=0;
spv_init_watch(5,3,3,2,spv_read_18,NULL,0);spv_watches[5].cover=0;
spv_init_watch(6,9,8,1,spv_read_0,NULL,0);spv_watches[6].cover=0;
spv_init_watch(7,11,9,2,spv_read_0,NULL,0);spv_watches[7].cover=0;
spv_init_watch(8,11,10,2,spv_read_0,NULL,0);spv_watches[8].cover=0;
spv_init_watch(9,0,11,2,spv_read_0,NULL,0);spv_watches[9].cover=0;
spv_init_watch(10,0,12,2,spv_read_0,NULL,0);spv_watches[10].cover=0;
spv_init_watch(11,0,13,2,spv_read_0,NULL,0);spv_watches[11].cover=0;
spv_init_watch(12,0,14,2,spv_read_0,NULL,0);spv_watches[12].cover=0;
spv_init_watch(13,0,15,2,spv_read_0,NULL,0);spv_watches[13].cover=0;
spv_init_watch(14,0,16,2,spv_read_0,NULL,0);spv_watches[14].cover=0;
spv_init_watch(15,0,17,2,spv_read_0,NULL,0);spv_watches[15].cover=0;
spv_init_watch(16,11,18,2,spv_read_0,NULL,0);spv_watches[16].cover=0;
spv_init_watch(17,0,19,2,spv_read_0,NULL,0);spv_watches[17].cover=0;
spv_init_watch(18,0,20,2,spv_read_0,NULL,0);spv_watches[18].cover=0;
spv_init_watch(19,0,21,2,spv_read_0,NULL,0);spv_watches[19].cover=0;
spv_init_watch(20,11,22,2,spv_read_0,NULL,0);spv_watches[20].cover=0;
spv_init_watch(21,11,23,2,spv_read_0,NULL,0);spv_watches[21].cover=0;
spv_init_watch(22,11,24,2,spv_read_0,NULL,0);spv_watches[22].cover=0;
spv_init_watch(23,11,25,2,spv_read_0,NULL,0);spv_watches[23].cover=0;
spv_init_watch(24,11,26,2,spv_read_0,NULL,0);spv_watches[24].cover=0;
spv_init_watch(25,11,27,2,spv_read_0,NULL,0);spv_watches[25].cover=0;
spv_init_watch(26,11,28,2,spv_read_0,NULL,0);spv_watches[26].cover=0;
spv_init_watch(27,11,29,2,spv_read_0,NULL,0);spv_watches[27].cover=0;
spv_init_watch(28,11,30,2,spv_read_0,NULL,0);spv_watches[28].cover=0;
spv_init_watch(29,0,0,0,spv_read_2,NULL,8);spv_watches[29].cover=0;
spv_init_watch(30,0,0,0,spv_read_3,NULL,8);spv_watches[30].cover=0;
spv_init_watch(31,0,0,0,spv_read_4,NULL,8);spv_watches[31].cover=0;
spv_init_watch(32,4,4,0,spv_read_7,NULL,0);spv_watches[32].cover=0;
spv_init_watch(33,4,4,0,spv_read_12,NULL,0);spv_watches[33].cover=0;
spv_init_watch(34,4,4,0,spv_read_23,NULL,0);spv_watches[34].cover=0;
spv_init_watch(35,4,4,0,spv_read_26,NULL,0);spv_watches[35].cover=0;
spv_init_watch(36,5,5,0,spv_read_6,NULL,0);spv_watches[36].cover=0;
spv_init_watch(37,5,5,0,spv_read_7,NULL,0);spv_watches[37].cover=0;
spv_init_watch(38,5,5,0,spv_read_15,NULL,0);spv_watches[38].cover=0;
spv_init_watch(39,5,5,0,spv_read_16,NULL,0);spv_watches[39].cover=0;
spv_init_watch(40,5,5,0,spv_read_24,NULL,0);spv_watches[40].cover=0;
spv_init_watch(41,5,5,0,spv_read_25,NULL,0);spv_watches[41].cover=0;
spv_init_watch(42,5,5,0,spv_read_26,NULL,0);spv_watches[42].cover=0;
spv_init_watch(43,6,6,0,spv_read_0,NULL,0);spv_watches[43].cover=0;
spv_init_watch(44,7,7,0,spv_read_1,NULL,0);spv_watches[44].cover=0;
{
spv_v v813={.a=UINT64_C(0),.w=1};
spv_assign(&spv_signals[0].value,spv_cast(v813,1,0,0));
}
{
spv_v v814={.a=UINT64_C(0),.w=1};
spv_assign(&spv_signals[1].value,spv_cast(v814,1,0,0));
}
{
spv_v v815=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_assign(&spv_signals[27].value,spv_cast(v815,32,1,1));
}
{
spv_v v816=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_assign(&spv_signals[29].value,spv_cast(v816,32,1,1));
}
{
spv_v v817=((spv_v){UINT64_C(0),UINT64_C(0),UINT64_C(0),32,0});
spv_assign(&spv_signals[30].value,spv_cast(v817,32,1,1));
}
spv_clock_begin_slot();
spv_temp_sweep();
spv_init_process(0,10,1,NULL);spv_processes[0].frame=spv_task_create(8,spv_known(0,0),NULL,NULL,0);
spv_init_process(1,8,0,NULL);spv_processes[1].frame=spv_task_create(9,spv_known(0,0),NULL,NULL,0);
spv_init_process(2,20,0,NULL);spv_processes[2].frame=spv_task_create(10,spv_known(0,0),NULL,NULL,0);
spv_init_process(3,7,0,NULL);spv_processes[3].frame=spv_task_create(11,spv_known(0,0),NULL,NULL,0);
spv_init_process(4,7,1,NULL);spv_processes[4].frame=spv_task_create(12,spv_known(0,0),NULL,NULL,0);
spv_init_process(5,10,1,NULL);spv_processes[5].frame=spv_task_create(13,spv_known(0,0),NULL,NULL,0);
spv_init_process(6,0,1,spv_run_port_copy);spv_processes[6].port_copy=&spv_port_copy_6;
spv_init_process(7,0,1,spv_run_port_copy);spv_processes[7].port_copy=&spv_port_copy_7;
spv_init_process(8,2,0,NULL);spv_processes[8].frame=spv_task_create(16,spv_known(0,0),NULL,NULL,0);
spv_init_process(9,6,0,NULL);spv_processes[9].frame=spv_task_create(17,spv_known(0,0),NULL,NULL,0);
spv_init_process(10,3,0,NULL);spv_processes[10].frame=spv_task_create(18,spv_known(0,0),NULL,NULL,0);
spv_init_process(11,281,0,NULL);spv_processes[11].frame=spv_task_create(19,spv_known(0,0),NULL,NULL,0);
return 0;}
static const unsigned spv_assert_scope_data[]={0,};
static const unsigned char spv_assert_scope_label_data[]={0,};
int main(int argc,char **argv){if(spv_runtime_init_v1(&spv_design_config)){fputs("TraceSim: Native runtime ABI or authorization check failed\n",stderr);return 1;}spv_boot(argc,argv);
spv_assert_control_setup(1,spv_assert_scope_data,spv_assert_scope_label_data);
if(spv_coverage_enabled)spv_fail("Native executable has no coverage export inventory");
if(spv_initialize_0())return spv_exit;
spv_static_reactive=SPV_STATIC_REACTIVE;
spv_plain_notifications=1;
spv_sdf_startup(NULL,0,-12);
spv_waveform_setup(NULL,0,NULL,0,-12);
return spv_run();}
