# Heap Algorithm Architecture Design

## 1. 개요 (Overview)

C언어로 구현되는 범용 힙(Heap) 자료구조의 아키텍처 설계입니다. 최소 힙(Min-Heap)과 최대 힙(Max-Heap)을 모두 지원하며, 제네릭 데이터 타입을 처리할 수 있는 유연한 구조를 제공합니다.

## 2. 설계 목표 (Design Goals)

- **효율성**: 핵심 연산의 O(log n) 시간 복잡도 보장
- **유연성**: 모든 데이터 타입 지원 (void pointer 활용)
- **안정성**: 강력한 에러 핸들링과 메모리 관리
- **확장성**: 동적 크기 조정과 모듈화된 설계
- **사용성**: 직관적이고 일관된 API 인터페이스

## 3. 시스템 아키텍처

### 3.1 디렉터리 구조
```
heap/
├── src/                    # 소스 코드
│   ├── heap.c             # 핵심 힙 구조체 구현
│   ├── heap_ops.c         # 힙 연산 구현
│   ├── heap_memory.c      # 메모리 관리 구현
│   └── heap_utils.c       # 유틸리티 함수 구현
├── include/               # 헤더 파일
│   ├── heap.h            # 메인 헤더 파일
│   └── heap_error.h      # 에러 정의
├── tests/                # 테스트 코드
├── examples/             # 사용 예제
└── docs/                # 문서
```

### 3.2 모듈 구성도
```
┌─────────────────────────────────────┐
│           Application               │
├─────────────────────────────────────┤
│             heap.h API              │
├─────────────────────────────────────┤
│  heap_ops.c  │  heap_utils.c       │
├─────────────────────────────────────┤
│  heap_memory.c  │  heap_error.h    │
├─────────────────────────────────────┤
│           heap.c (Core)             │
└─────────────────────────────────────┘
```

## 4. 핵심 데이터 구조

### 4.1 힙 구조체 (heap_t)
```c
typedef struct heap {
    void **data;              // 데이터 배열 (void 포인터 배열)
    size_t size;             // 현재 원소 개수
    size_t capacity;         // 최대 용량
    heap_type_t type;        // 힙 타입 (MIN_HEAP/MAX_HEAP)
    compare_func_t compare;  // 비교 함수 포인터
} heap_t;
```

### 4.2 지원 타입 정의
```c
// 힙 타입
typedef enum {
    MIN_HEAP = 0,
    MAX_HEAP = 1
} heap_type_t;

// 비교 함수 타입
typedef int (*compare_func_t)(const void *a, const void *b);

// 에러 코드
typedef enum {
    HEAP_SUCCESS = 0,
    HEAP_ERROR_NULL_POINTER,
    HEAP_ERROR_INVALID_SIZE,
    HEAP_ERROR_MEMORY_ALLOCATION,
    HEAP_ERROR_EMPTY_HEAP,
    HEAP_ERROR_FULL_HEAP
} heap_error_t;
```

## 5. 핵심 API 설계

### 5.1 생성/소멸 함수
```c
// 힙 생성
heap_t* heap_create(size_t initial_capacity, heap_type_t type, compare_func_t compare);

// 힙 소멸
void heap_destroy(heap_t *heap);
```

### 5.2 기본 연산
```c
// 원소 삽입 - O(log n)
heap_error_t heap_insert(heap_t *heap, void *data);

// 루트 원소 추출 - O(log n)
heap_error_t heap_extract_root(heap_t *heap, void **data);

// 루트 원소 조회 - O(1)
void* heap_peek(const heap_t *heap);

// 힙 비어있는지 확인 - O(1)
bool heap_is_empty(const heap_t *heap);

// 힙 크기 반환 - O(1)
size_t heap_size(const heap_t *heap);
```

### 5.3 유틸리티 함수
```c
// 힙 속성 검증
bool heap_validate(const heap_t *heap);

// 힙 내용 출력
void heap_print(const heap_t *heap, void (*print_func)(void *));

// 배열을 힙으로 변환 - O(n)
heap_error_t heapify(heap_t *heap, void **array, size_t size);

// 힙 정렬 - O(n log n)
heap_error_t heap_sort(void **array, size_t size, compare_func_t compare);
```

## 6. 메모리 관리 전략

### 6.1 동적 크기 조정
- **확장**: 용량 초과 시 2배로 확장
- **축소**: 사용률 25% 이하일 때 절반으로 축소
- **최소 용량**: 기본 16개 원소 보장

### 6.2 메모리 할당 정책
```c
// 초기 할당
heap->data = malloc(capacity * sizeof(void*));

// 재할당 (확장/축소)
void **new_data = realloc(heap->data, new_capacity * sizeof(void*));

// 해제
free(heap->data);
free(heap);
```

## 7. 알고리즘 상세 설계

### 7.1 힙화(Heapify) 연산
```
부모-자식 관계:
- 부모 인덱스: (i-1)/2
- 왼쪽 자식: 2*i+1
- 오른쪽 자식: 2*i+2

상향 힙화 (Heapify Up):
1. 새 원소를 배열 끝에 삽입
2. 부모와 비교하여 힙 속성 위반 시 교환
3. 루트에 도달하거나 힙 속성 만족까지 반복

하향 힙화 (Heapify Down):
1. 루트에서 시작
2. 자식들과 비교하여 더 우선순위 높은 자식과 교환
3. 리프에 도달하거나 힙 속성 만족까지 반복
```

### 7.2 성능 특성
| 연산 | 시간 복잡도 | 공간 복잡도 |
|------|-------------|-------------|
| 삽입 (Insert) | O(log n) | O(1) |
| 추출 (Extract) | O(log n) | O(1) |
| 조회 (Peek) | O(1) | O(1) |
| 힙 생성 | O(n) | O(n) |
| 힙 정렬 | O(n log n) | O(1) |

## 8. 에러 처리 전략

### 8.1 에러 코드 체계
- 모든 함수는 명확한 반환값으로 성공/실패 표시
- 에러 코드를 통한 구체적인 실패 원인 제공
- NULL 포인터, 메모리 부족, 잘못된 인자 등 포괄적 처리

### 8.2 방어적 프로그래밍
```c
// 입력 검증 예시
if (!heap || !data) {
    return HEAP_ERROR_NULL_POINTER;
}

if (heap->size >= heap->capacity) {
    heap_error_t resize_result = heap_resize(heap);
    if (resize_result != HEAP_SUCCESS) {
        return resize_result;
    }
}
```

## 9. 사용 예제

### 9.1 정수 최소 힙 생성 및 사용
```c
// 정수 비교 함수
int int_compare(const void *a, const void *b) {
    int *x = (int*)a;
    int *y = (int*)b;
    return *x - *y;
}

// 힙 생성 및 사용
heap_t *min_heap = heap_create(10, MIN_HEAP, int_compare);

int values[] = {5, 2, 8, 1, 9};
for (int i = 0; i < 5; i++) {
    heap_insert(min_heap, &values[i]);
}

int *min_val = (int*)heap_peek(min_heap);  // 1
heap_extract_root(min_heap, (void**)&min_val);

heap_destroy(min_heap);
```

## 10. 확장 계획

### 10.1 고급 기능
- **우선순위 업데이트**: 힙 내 원소의 우선순위 변경
- **병합**: 두 힙을 하나로 병합
- **분할**: 힙을 여러 개로 분할
- **스레드 안전성**: 멀티스레드 환경 지원

### 10.2 최적화 옵션
- **캐시 친화적**: 메모리 지역성 최적화
- **SIMD**: 벡터화 연산 활용
- **메모리 풀**: 사전 할당을 통한 성능 개선

이 아키텍처는 견고하고 효율적인 힙 구현을 위한 완전한 설계 청사진을 제공합니다.