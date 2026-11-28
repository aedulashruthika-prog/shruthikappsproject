/*
 * Mahatma Gandhi Institute of Technology (Autonomous)
 * Course: Programming for Problem Solving (CS101ES)
 * Branch: B.Tech. I Semester (ECE-1) | Roll No: 26261A0405
 * Additional Assignment - Complete C Implementations for Questions 1 to 5
 *
 * Compile: gcc -Wall -Wextra -std=c11 26261A0405_assignment.c -o assignment
 * Run:     ./assignment
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * COMMON HELPER: Safe line reading & input buffer cleanup
 * ============================================================================ */
static void clear_stdin_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard remaining characters */
    }
}

/* ============================================================================
 * QUESTION 1:
 * Select highest and lowest valid marks from multiple examiners while
 * retaining student roll numbers and all tie counts.
 * - Valid marks: 0..100
 * - Absent: -1 (excluded; must NOT become minimum)
 * - Other out-of-range values (< -1 or > 100): invalid (excluded)
 * - Handles zero total records and zero valid records cleanly
 * ============================================================================ */
#define Q1_MAX_RECORDS 100

static void solve_q1_process(const int rolls[], const int marks[], int n) {
    int valid_count = 0;
    int absent_count = 0;
    int invalid_count = 0;

    int max_mark = 0, min_mark = 0;
    int max_tie_count = 0, min_tie_count = 0;
    int max_rolls[Q1_MAX_RECORDS];
    int min_rolls[Q1_MAX_RECORDS];

    /* Loop Invariant:
     * After processing i records:
     * - valid_count + absent_count + invalid_count == i
     * - If valid_count > 0, max_mark and min_mark are the true maximum and
     *   minimum over all valid marks in [0..i-1], and max_rolls/min_rolls
     *   store all roll numbers achieving those extremes.
     */
    for (int i = 0; i < n; i++) {
        int m = marks[i];

        /* Step 1: Validate BEFORE updating any candidate */
        if (m == -1) {
            absent_count++;
            continue;
        }
        if (m < 0 || m > 100) {
            invalid_count++;
            continue;
        }

        /* Step 2: Update candidates using only admissible marks */
        if (valid_count == 0) {
            /* Initialize from first valid mark (never hardcode max=100 or min=0) */
            max_mark = min_mark = m;
            max_rolls[0] = rolls[i];
            min_rolls[0] = rolls[i];
            max_tie_count = 1;
            min_tie_count = 1;
        } else {
            if (m > max_mark) {
                max_mark = m;
                max_tie_count = 0;
                max_rolls[max_tie_count++] = rolls[i];
            } else if (m == max_mark) {
                max_rolls[max_tie_count++] = rolls[i];
            }

            if (m < min_mark) {
                min_mark = m;
                min_tie_count = 0;
                min_rolls[min_tie_count++] = rolls[i];
            } else if (m == min_mark) {
                min_rolls[min_tie_count++] = rolls[i];
            }
        }
        valid_count++;
    }

    printf("\n--- Question 1 Result ---\n");
    printf("Total records: %d | Valid: %d | Absent (-1): %d | Invalid: %d\n",
           n, valid_count, absent_count, invalid_count);

    if (valid_count == 0) {
        printf("No valid marks found (no-solution outcome).\n");
        return;
    }

    printf("Highest valid mark: %d (Tie count: %d) | Roll No(s):", max_mark, max_tie_count);
    for (int i = 0; i < max_tie_count; i++) {
        printf(" %d", max_rolls[i]);
    }
    printf("\n");

    printf("Lowest valid mark : %d (Tie count: %d) | Roll No(s):", min_mark, min_tie_count);
    for (int i = 0; i < min_tie_count; i++) {
        printf(" %d", min_rolls[i]);
    }
    printf("\n");
}

static void run_q1_demo(void) {
    printf("\n[Q1 Built-in Test Suite]\n");

    /* Case 1: Mixed valid, absent (-1), invalid (-5, 105), and duplicate extremes */
    int rolls1[] = {101, 102, 103, 104, 105, 106, 107};
    int marks1[] = {75, -1, 105, 42, -5, 75, 42};
    printf("Case 1 (Mixed + Ties + Absent + Invalid):");
    solve_q1_process(rolls1, marks1, 7);

    /* Case 2: All absent / invalid -> no-solution */
    int rolls2[] = {201, 202};
    int marks2[] = {-1, 120};
    printf("\nCase 2 (No Valid Marks):");
    solve_q1_process(rolls2, marks2, 2);

    /* Case 3: Zero records */
    printf("\nCase 3 (Zero Records):");
    solve_q1_process(NULL, NULL, 0);
}

static void run_q1_interactive(void) {
    int n;
    int rolls[Q1_MAX_RECORDS];
    int marks[Q1_MAX_RECORDS];

    printf("\n[Q1 Interactive Mode]\n");
    printf("Enter number of records (0 to %d): ", Q1_MAX_RECORDS);
    if (scanf("%d", &n) != 1 || n < 0 || n > Q1_MAX_RECORDS) {
        printf("Invalid count.\n");
        clear_stdin_line();
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("Record %d - Enter RollNo and Mark (-1 for absent): ", i + 1);
        if (scanf("%d %d", &rolls[i], &marks[i]) != 2) {
            printf("Invalid input format.\n");
            clear_stdin_line();
            return;
        }
    }
    clear_stdin_line();
    solve_q1_process(rolls, marks, n);
}

/* ============================================================================
 * QUESTION 2:
 * Award a grade using total mark, attendance eligibility, and moderation cap;
 * count each grade across sections.
 * - Bands: A >= 85, B >= 70, C >= 50, F < 50 (exact boundaries enter band)
 * - Attendance < 75% => Ineligible (checked before grade awarding)
 * - Moderation adds at most 5, capped at 100
 * - State-update invariant: rejected/invalid records NEVER alter counts/totals
 * ============================================================================ */
#define Q2_MAX_SECTIONS 10

typedef struct {
    int section;
    int raw_mark;
    double attendance;
    int moderation;
} Q2Record;

static void solve_q2_process(const Q2Record recs[], int n) {
    int count_A[Q2_MAX_SECTIONS] = {0};
    int count_B[Q2_MAX_SECTIONS] = {0};
    int count_C[Q2_MAX_SECTIONS] = {0};
    int count_F[Q2_MAX_SECTIONS] = {0};
    int count_Inelig[Q2_MAX_SECTIONS] = {0};
    int section_used[Q2_MAX_SECTIONS] = {0};
    int rejected_count = 0;

    printf("\n--- Question 2 Record Evaluation ---\n");
    printf("%-6s %-8s %-10s %-6s %-8s %-12s\n",
           "Sec", "RawMark", "Attend(%)", "Mod", "Final", "Outcome");

    for (int i = 0; i < n; i++) {
        int sec = recs[i].section;
        int raw = recs[i].raw_mark;
        double att = recs[i].attendance;
        int mod = recs[i].moderation;

        /* Step 1: Reject invalid records BEFORE updating any section counters */
        if (sec < 0 || sec >= Q2_MAX_SECTIONS ||
            raw < 0 || raw > 100 ||
            att < 0.0 || att > 100.0 ||
            mod < 0 || mod > 5) {
            rejected_count++;
            printf("%-6d %-8d %-10.1f %-6d %-8s %-12s\n",
                   sec, raw, att, mod, "N/A", "REJECTED");
            continue;
        }

        section_used[sec] = 1;

        /* Step 2: Check attendance eligibility BEFORE awarding grade */
        if (att < 75.0) {
            count_Inelig[sec]++;
            printf("%-6d %-8d %-10.1f %-6d %-8s %-12s\n",
                   sec, raw, att, mod, "N/A", "INELIGIBLE");
            continue;
        }

        /* Step 3: Apply moderation (max +5, capped at 100) */
        int final_mark = raw + mod;
        if (final_mark > 100) {
            final_mark = 100;
        }

        /* Step 4: Ordered if-else chain for grade bands (exact boundary enters band) */
        char grade;
        if (final_mark >= 85) {
            grade = 'A';
            count_A[sec]++;
        } else if (final_mark >= 70) {
            grade = 'B';
            count_B[sec]++;
        } else if (final_mark >= 50) {
            grade = 'C';
            count_C[sec]++;
        } else {
            grade = 'F';
            count_F[sec]++;
        }

        printf("%-6d %-8d %-10.1f %-6d %-8d Grade %c\n",
               sec, raw, att, mod, final_mark, grade);
    }

    printf("\n--- Question 2 Section-wise Summary ---\n");
    printf("%-8s %-4s %-4s %-4s %-4s %-10s\n", "Section", "A", "B", "C", "F", "Ineligible");
    for (int s = 0; s < Q2_MAX_SECTIONS; s++) {
        if (section_used[s]) {
            printf("%-8d %-4d %-4d %-4d %-4d %-10d\n",
                   s, count_A[s], count_B[s], count_C[s], count_F[s], count_Inelig[s]);
        }
    }
    printf("Rejected (invalid) records: %d (counts unchanged by rejected records)\n", rejected_count);
}

static void run_q2_demo(void) {
    printf("\n[Q2 Built-in Test Suite]\n");
    Q2Record sample[] = {
        {1, 85, 80.0, 0},   /* Exact boundary A (85) */
        {1, 66, 75.0, 4},   /* Exact boundary B (70) & exact attendance boundary (75%) */
        {1, 90, 70.0, 5},   /* Conflicting: high mark >=85 AND attendance <75% => INELIGIBLE */
        {2, 98, 88.0, 5},   /* Moderation capped at 100 => A */
        {2, 49, 82.0, 0},   /* Just below C boundary => F */
        {2, 50, 90.0, 0},   /* Exact boundary C (50) */
        {2, 105, 85.0, 2},  /* Invalid mark (>100) => REJECTED */
        {2, 72, 85.0, 7}    /* Invalid moderation (>5) => REJECTED */
    };
    solve_q2_process(sample, (int)(sizeof(sample) / sizeof(sample[0])));
}

static void run_q2_interactive(void) {
    int n;
    Q2Record recs[100];

    printf("\n[Q2 Interactive Mode]\n");
    printf("Enter number of student records (0 to 100): ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 100) {
        printf("Invalid count.\n");
        clear_stdin_line();
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("Record %d - Enter Section(0-9), RawMark(0-100), Attendance(0-100), Moderation(0-5): ", i + 1);
        if (scanf("%d %d %lf %d", &recs[i].section, &recs[i].raw_mark,
                  &recs[i].attendance, &recs[i].moderation) != 4) {
            printf("Invalid input format.\n");
            clear_stdin_line();
            return;
        }
    }
    clear_stdin_line();
    solve_q2_process(recs, n);
}

/* ============================================================================
 * QUESTION 3:
 * Store marks, roll numbers, and section indices in parallel arrays (max 40).
 * Construct a ranking that leaves the source arrays completely intact.
 * - -1 is absent (excluded); invalid marks (<0 or >100) excluded
 * - Rank descending by valid mark, then ascending by original array position
 * - Handles duplicate keys, tied ranks, and empty valid subset
 * ============================================================================ */
#define Q3_MAX_SCRIPTS 40

static void solve_q3_process(const int rolls[], const int sections[], const int marks[], int n) {
    int rank_idx[Q3_MAX_SCRIPTS];
    int valid_count = 0;

    /* Collect indices of valid scripts only (source arrays untouched) */
    for (int i = 0; i < n; i++) {
        if (marks[i] >= 0 && marks[i] <= 100) {
            rank_idx[valid_count++] = i;
        }
    }

    /* Sort index array using insertion sort:
     * Primary key: marks[idx] descending
     * Tie-breaker: original position (idx) ascending
     */
    for (int i = 1; i < valid_count; i++) {
        int key_idx = rank_idx[i];
        int j = i - 1;
        while (j >= 0 &&
               (marks[rank_idx[j]] < marks[key_idx] ||
               (marks[rank_idx[j]] == marks[key_idx] && rank_idx[j] > key_idx))) {
            rank_idx[j + 1] = rank_idx[j];
            j--;
        }
        rank_idx[j + 1] = key_idx;
    }

    printf("\n--- Question 3 Ranking Output (Source Arrays Intact) ---\n");
    if (valid_count == 0) {
        printf("Empty valid subset: no valid scripts to rank.\n");
    } else {
        printf("%-6s %-8s %-8s %-8s %-10s\n", "Rank", "RollNo", "Section", "Mark", "OrigPos");
        int current_rank = 1;
        for (int i = 0; i < valid_count; i++) {
            int idx = rank_idx[i];
            if (i > 0 && marks[idx] < marks[rank_idx[i - 1]]) {
                current_rank = i + 1; /* standard competition ranking for ties */
            }
            printf("%-6d %-8d %-8d %-8d %-10d\n",
                   current_rank, rolls[idx], sections[idx], marks[idx], idx);
        }
    }

    printf("\nSource Parallel Arrays (Verified Unchanged):\n");
    printf("%-8s %-8s %-8s %-8s\n", "OrigPos", "RollNo", "Section", "Mark");
    for (int i = 0; i < n; i++) {
        printf("%-8d %-8d %-8d %-8d\n", i, rolls[i], sections[i], marks[i]);
    }
}

static void run_q3_demo(void) {
    printf("\n[Q3 Built-in Test Suite]\n");

    /* Adversarial 6-record array with ties, duplicate keys, absent (-1) */
    int rolls1[]    = {401, 402, 403, 404, 405, 406};
    int sections1[] = {1,   2,   1,   2,   1,   2};
    int marks1[]    = {88,  -1,  92,  88,  92,  75};
    printf("Case 1 (Adversarial 6 records with ties & absent):");
    solve_q3_process(rolls1, sections1, marks1, 6);

    /* Empty valid subset */
    int rolls2[]    = {501, 502};
    int sections2[] = {1,   1};
    int marks2[]    = {-1,  -1};
    printf("\nCase 2 (Empty Valid Subset):");
    solve_q3_process(rolls2, sections2, marks2, 2);
}

static void run_q3_interactive(void) {
    int n;
    int rolls[Q3_MAX_SCRIPTS];
    int sections[Q3_MAX_SCRIPTS];
    int marks[Q3_MAX_SCRIPTS];

    printf("\n[Q3 Interactive Mode]\n");
    printf("Enter number of scripts (0 to %d): ", Q3_MAX_SCRIPTS);
    if (scanf("%d", &n) != 1 || n < 0 || n > Q3_MAX_SCRIPTS) {
        printf("Invalid count.\n");
        clear_stdin_line();
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("Script %d - Enter RollNo, Section, Mark (-1 for absent): ", i + 1);
        if (scanf("%d %d %d", &rolls[i], &sections[i], &marks[i]) != 3) {
            printf("Invalid input format.\n");
            clear_stdin_line();
            return;
        }
    }
    clear_stdin_line();
    solve_q3_process(rolls, sections, marks, n);
}

/* ============================================================================
 * QUESTION 4:
 * Read full student names, compare exact entries, and create a fixed-length
 * result line without splitting a name.
 * - Buffer size: 32 bytes including '\0' (max 31 characters)
 * - Whole-line reading via fgets; trailing '\n' (and '\r') stripped
 * - Empty-line policy: empty line is rejected (returns status 0)
 * - Exact comparison via strcmp (avoids shared-prefix false matches)
 * - Result line must fit 32-byte buffer without splitting/truncating the name
 * ============================================================================ */
#define Q4_BUF_SIZE 32

/* Strip trailing '\n' and '\r'. Returns 1 if valid non-empty name, 0 if empty, -1 if overflow. */
static int sanitize_name_line(char *buf, size_t buf_size, int had_newline) {
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
        had_newline = 1;
    }
    if (len > 0 && buf[len - 1] == '\r') {
        buf[--len] = '\0';
    }
    if (!had_newline && len == buf_size - 1) {
        return -1; /* Line exceeded 31-character limit */
    }
    if (len == 0) {
        return 0;  /* Empty line policy: reject */
    }
    return 1;
}

static int read_student_name(const char *prompt, char out_name[Q4_BUF_SIZE]) {
    printf("%s", prompt);
    if (fgets(out_name, Q4_BUF_SIZE, stdin) == NULL) {
        return 0;
    }

    int had_newline = (strchr(out_name, '\n') != NULL);
    if (!had_newline) {
        clear_stdin_line(); /* discard overflow characters */
    }

    return sanitize_name_line(out_name, Q4_BUF_SIZE, had_newline);
}

/* Build a fixed-length result line inside a 32-byte buffer without splitting the name.
 * Returns 1 on success, 0 if name + suffix would exceed 31 characters.
 */
static int build_result_line(const char *name, const char *status, char out_line[Q4_BUF_SIZE]) {
    size_t needed = strlen(name) + strlen(": ") + strlen(status);
    if (needed >= Q4_BUF_SIZE) {
        out_line[0] = '\0';
        return 0; /* Do not split or truncate the student's name */
    }
    snprintf(out_line, Q4_BUF_SIZE, "%s: %s", name, status);
    return 1;
}

static void run_q4_demo(void) {
    printf("\n[Q4 Built-in Test Suite]\n");

    const char *raw_inputs[] = {
        "\n",                                /* Empty line */
        "Ananya Rao\n",                      /* Embedded space + trailing newline */
        "Ananya\n",                          /* Shared prefix with "Ananya Rao" */
        "VeryLongStudentNameExceeding25\n"   /* Name that fits 32B alone, but not with ": PASS" */
    };
    const int num_inputs = (int)(sizeof(raw_inputs) / sizeof(raw_inputs[0]));
    const char *registered_name = "Ananya Rao";

    for (int i = 0; i < num_inputs; i++) {
        char buf[Q4_BUF_SIZE];
        strncpy(buf, raw_inputs[i], Q4_BUF_SIZE - 1);
        buf[Q4_BUF_SIZE - 1] = '\0';
        int had_nl = (strchr(raw_inputs[i], '\n') != NULL && strlen(raw_inputs[i]) < Q4_BUF_SIZE);

        int status = sanitize_name_line(buf, Q4_BUF_SIZE, had_nl);
        printf("Test %d -> ", i + 1);
        if (status == 0) {
            printf("Empty line rejected by policy.\n");
        } else if (status == -1) {
            printf("Line exceeded 31-char buffer limit; rejected.\n");
        } else {
            int exact_match = (strcmp(buf, registered_name) == 0);
            char result_line[Q4_BUF_SIZE];
            printf("Name=\"%s\" | Exact match with \"%s\": %s | ",
                   buf, registered_name, exact_match ? "YES" : "NO");
            if (build_result_line(buf, exact_match ? "MATCH" : "NO_MATCH", result_line)) {
                printf("ResultLine=\"%s\" (len=%zu)\n", result_line, strlen(result_line));
            } else {
                printf("ResultLine cannot fit 32-byte buffer without splitting name.\n");
            }
        }
    }
}

static void run_q4_interactive(void) {
    char name1[Q4_BUF_SIZE];
    char name2[Q4_BUF_SIZE];
    char result_line[Q4_BUF_SIZE];

    printf("\n[Q4 Interactive Mode] (Max 31 chars per name)\n");
    int s1 = read_student_name("Enter registered full name: ", name1);
    if (s1 <= 0) {
        printf(s1 == 0 ? "Empty line rejected.\n" : "Name too long (>31 chars).\n");
        return;
    }

    int s2 = read_student_name("Enter candidate full name : ", name2);
    if (s2 <= 0) {
        printf(s2 == 0 ? "Empty line rejected.\n" : "Name too long (>31 chars).\n");
        return;
    }

    int exact_match = (strcmp(name1, name2) == 0);
    printf("Exact comparison (strcmp): %s\n", exact_match ? "EXACT MATCH" : "DIFFERENT");

    if (build_result_line(name2, exact_match ? "MATCH" : "NO_MATCH", result_line)) {
        printf("Fixed-length result line (<=31 chars): \"%s\"\n", result_line);
    } else {
        printf("Error: Result line would exceed 32-byte buffer; name not split.\n");
    }
}

/* ============================================================================
 * QUESTION 5:
 * Top-down mark validation, eligibility, and grade functions with output
 * parameters for final mark and integer reason code.
 * - Integer reason codes (never overload grade char with reason code)
 * - Ineligible marks are NEVER converted to a valid grade
 * - Caller-visible outputs stay consistent if a call fails after an
 *   intermediate calculation (no partial writes on failure)
 * - Pure / stateless: repeated calls for one student always produce same result
 * ============================================================================ */
typedef enum {
    Q5_OK                     = 0,
    Q5_ERR_NULL_PTR           = 1,
    Q5_ERR_INVALID_MARK       = 2,
    Q5_ERR_INVALID_ATTENDANCE = 3,
    Q5_ERR_INVALID_MODERATION = 4,
    Q5_ERR_INELIGIBLE_ATTEND  = 5
} Q5ReasonCode;

/* Top-down function prototypes */
static int  q5_validate_inputs(int raw_mark, int attendance, int moderation, int *reason_code);
static int  q5_compute_final_mark(int raw_mark, int moderation);
static int  q5_check_eligibility(int attendance, int *reason_code);
static char q5_assign_grade(int final_mark);
static int  q5_evaluate_student(int raw_mark, int attendance, int moderation,
                                int *out_final_mark, char *out_grade, int *out_reason_code);
static const char *q5_reason_to_string(int reason_code);

static int q5_validate_inputs(int raw_mark, int attendance, int moderation, int *reason_code) {
    if (raw_mark < 0 || raw_mark > 100) {
        *reason_code = Q5_ERR_INVALID_MARK;
        return 0;
    }
    if (attendance < 0 || attendance > 100) {
        *reason_code = Q5_ERR_INVALID_ATTENDANCE;
        return 0;
    }
    if (moderation < 0 || moderation > 5) {
        *reason_code = Q5_ERR_INVALID_MODERATION;
        return 0;
    }
    *reason_code = Q5_OK;
    return 1;
}

static int q5_compute_final_mark(int raw_mark, int moderation) {
    int total = raw_mark + moderation;
    return (total > 100) ? 100 : total;
}

static int q5_check_eligibility(int attendance, int *reason_code) {
    if (attendance < 75) {
        *reason_code = Q5_ERR_INELIGIBLE_ATTEND;
        return 0;
    }
    *reason_code = Q5_OK;
    return 1;
}

static char q5_assign_grade(int final_mark) {
    if (final_mark >= 85) return 'A';
    if (final_mark >= 70) return 'B';
    if (final_mark >= 50) return 'C';
    return 'F';
}

/* Top-level coordinator:
 * Returns 1 on success (updates *out_final_mark, *out_grade, *out_reason_code).
 * Returns 0 on failure (sets *out_reason_code, leaves *out_final_mark and *out_grade UNCHANGED).
 */
static int q5_evaluate_student(int raw_mark, int attendance, int moderation,
                               int *out_final_mark, char *out_grade, int *out_reason_code) {
    if (out_final_mark == NULL || out_grade == NULL || out_reason_code == NULL) {
        if (out_reason_code != NULL) {
            *out_reason_code = Q5_ERR_NULL_PTR;
        }
        return 0;
    }

    int local_reason = Q5_OK;

    /* 1. Validate inputs */
    if (!q5_validate_inputs(raw_mark, attendance, moderation, &local_reason)) {
        *out_reason_code = local_reason;
        return 0;
    }

    /* 2. Compute intermediate result in a local variable (NOT caller's pointer) */
    int local_final = q5_compute_final_mark(raw_mark, moderation);

    /* 3. Check eligibility (may fail AFTER intermediate result is computed) */
    if (!q5_check_eligibility(attendance, &local_reason)) {
        *out_reason_code = local_reason;
        /* Caller's *out_final_mark and *out_grade remain untouched & consistent */
        return 0;
    }

    /* 4. All checks passed: atomically commit caller-visible outputs */
    *out_final_mark = local_final;
    *out_grade = q5_assign_grade(local_final);
    *out_reason_code = Q5_OK;
    return 1;
}

static const char *q5_reason_to_string(int reason_code) {
    switch (reason_code) {
        case Q5_OK:                     return "OK";
        case Q5_ERR_NULL_PTR:           return "NULL_OUTPUT_POINTER";
        case Q5_ERR_INVALID_MARK:       return "INVALID_MARK";
        case Q5_ERR_INVALID_ATTENDANCE: return "INVALID_ATTENDANCE";
        case Q5_ERR_INVALID_MODERATION: return "INVALID_MODERATION";
        case Q5_ERR_INELIGIBLE_ATTEND:  return "INELIGIBLE_ATTENDANCE";
        default:                        return "UNKNOWN";
    }
}

static void run_q5_demo(void) {
    printf("\n[Q5 Built-in Test Suite]\n");

    int final_mark = -1;
    char grade = '?';
    int reason = Q5_OK;

    /* Test 1: Valid student */
    int ok1 = q5_evaluate_student(82, 85, 3, &final_mark, &grade, &reason);
    printf("Call 1 (Valid 82+3, att=85)     -> status=%d, final=%d, grade=%c, reason=%d (%s)\n",
           ok1, final_mark, grade, reason, q5_reason_to_string(reason));

    /* Test 2: Failure AFTER intermediate final mark computed (att < 75).
     * Verify caller's final_mark (85) and grade ('A') stay untouched!
     */
    int ok2 = q5_evaluate_student(90, 60, 5, &final_mark, &grade, &reason);
    printf("Call 2 (Ineligible 90+5, att=60)-> status=%d, final=%d, grade=%c, reason=%d (%s) [Prev outputs preserved]\n",
           ok2, final_mark, grade, reason, q5_reason_to_string(reason));

    /* Test 3: Repeated call for same valid student -> must produce identical grade */
    int final_mark_repeat = -1;
    char grade_repeat = '?';
    int reason_repeat = Q5_OK;
    int ok3 = q5_evaluate_student(82, 85, 3, &final_mark_repeat, &grade_repeat, &reason_repeat);
    printf("Call 3 (Repeat of Call 1)       -> status=%d, final=%d, grade=%c, reason=%d (%s)\n",
           ok3, final_mark_repeat, grade_repeat, reason_repeat, q5_reason_to_string(reason_repeat));
}

static void run_q5_interactive(void) {
    int raw_mark, attendance, moderation;
    int final_mark = -1;
    char grade = '-';
    int reason = Q5_OK;

    printf("\n[Q5 Interactive Mode]\n");
    printf("Enter RawMark(0-100), Attendance(0-100), Moderation(0-5): ");
    if (scanf("%d %d %d", &raw_mark, &attendance, &moderation) != 3) {
        printf("Invalid input.\n");
        clear_stdin_line();
        return;
    }
    clear_stdin_line();

    int ok = q5_evaluate_student(raw_mark, attendance, moderation, &final_mark, &grade, &reason);
    if (ok) {
        printf("SUCCESS -> Final Mark: %d | Grade: %c | Reason Code: %d (%s)\n",
               final_mark, grade, reason, q5_reason_to_string(reason));
    } else {
        printf("FAILED  -> Reason Code: %d (%s) | Caller outputs untouched (final=%d, grade=%c)\n",
               reason, q5_reason_to_string(reason), final_mark, grade);
    }
}

/* ============================================================================
 * MAIN MENU
 * ============================================================================ */
int main(void) {
    int choice;

    while (1) {
        printf("\n============================================================\n");
        printf(" CS101ES Assignment (Roll No: 26261A0405) - All 5 Programs\n");
        printf("============================================================\n");
        printf(" 1. Question 1 - Highest/Lowest Valid Marks & Tie Counts\n");
        printf(" 2. Question 2 - Grade Awarding, Attendance & Moderation\n");
        printf(" 3. Question 3 - Parallel Array Non-Destructive Ranking\n");
        printf(" 4. Question 4 - Safe Name Reading, Exact Compare & 32B Line\n");
        printf(" 5. Question 5 - Top-Down Modular Grading with Reason Codes\n");
        printf(" 6. Run Built-in Test Suites for ALL 5 Questions\n");
        printf(" 0. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice. Please enter a number.\n");
            clear_stdin_line();
            continue;
        }
        clear_stdin_line();

        switch (choice) {
            case 1: run_q1_interactive(); break;
            case 2: run_q2_interactive(); break;
            case 3: run_q3_interactive(); break;
            case 4: run_q4_interactive(); break;
            case 5: run_q5_interactive(); break;
            case 6:
                run_q1_demo();
                run_q2_demo();
                run_q3_demo();
                run_q4_demo();
                run_q5_demo();
                break;
            case 0:
                printf("Exiting.\n");
                return 0;
            default:
                printf("Unknown option. Try again.\n");
                break;
        }
    }
}
