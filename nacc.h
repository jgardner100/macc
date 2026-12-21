#define MAX_NAME  16
#define MAX_ENTRY 32
#define MAX_DATE  16

typedef struct {
	char name[MAX_NAME];
	ACC_TYPE type;
} ACC;

typedef struct {
	char entry[MAX_ENTRY];
	char date[MAX_DATE];
	char debit_acc[MAX_NAME]:
	char credit_acc[MAX_NAME];
	long amount;
} JOURNAL;

typedef struct {
	char entry[MAX_ENTRY];
	char date[MAX_DATE];
	char debit_acc[MAX_NAME]:
	char credit_acc[MAX_NAME];
	long amount;
} TRAN;

typedef struct {
	TYPE type;
	int record;
} SHARED_TRAN;