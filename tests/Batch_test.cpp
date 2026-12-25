//
// Created by Flueraru Alexandru Achille on 25/12/2026.
//

#undef NDEBUG
#include "Batch.h"
#include <cassert>
#include <vector>
#include "TestSuites.h"

void testBatch() {
    // Test data setup
    std::vector<double> data1 = {1.0, 2.0, 3.0};
    std::vector<double> data2 = {4.0, 5.0, 6.0};
    std::vector<double> data3 = {7.0, 8.0, 9.0};
    ColumnChunk chunk1(data1);
    ColumnChunk chunk2(data2);
    ColumnChunk chunk3(data3);
    std::vector<ColumnChunk> chunks = {chunk1, chunk2, chunk3};
    RowGroup rowGroup(chunks);
    Batch batch(rowGroup);

    // Test size
    assert(batch.size() == 3);

    // Test sum
    double sumColumn0 = batch.sum(0);
    assert(sumColumn0 == 6.0); // 1 + 2 + 3

    double sumColumn1 = batch.sum(1);
    assert(sumColumn1 == 15.0); // 4 + 5 + 6

    double sumColumn2 = batch.sum(2);
    assert(sumColumn2 == 24.0); // 7 + 8 + 9

    // Test keepWhere
    Batch filteredBatch = batch.keepWhere(0, 2.0, 5.0);
    assert(filteredBatch.size() == 2); // Rows 1 and 2 (col 0: 2.0, 3.0)

    double filteredSumColumn0 = filteredBatch.sum(0);
    assert(filteredSumColumn0 == 5.0); // 2 + 3

    double filteredSumColumn1 = filteredBatch.sum(1);
    assert(filteredSumColumn1 == 11.0); // 5 + 6

    double filteredSumColumn2 = filteredBatch.sum(2);
    assert(filteredSumColumn2 == 17.0); // 8 + 9


    filteredBatch = filteredBatch.keepWhere(1, 2.0, 5.0);
    assert(filteredBatch.size() == 1); // Only row 1 remains (col 1: 5.0)

    filteredSumColumn0 = filteredBatch.sum(0);
    assert(filteredSumColumn0 == 2.0); // row 1

    filteredSumColumn1 = filteredBatch.sum(1);
    assert(filteredSumColumn1 == 5.0); // row 1

    filteredSumColumn2 = filteredBatch.sum(2);
    assert(filteredSumColumn2 == 8.0); // row 1


    filteredBatch = filteredBatch.keepWhere(2, 8.0, 10.0);
    assert(filteredBatch.size() == 1); // Row 1 still remains (col 2: 8.0)

    filteredSumColumn0 = filteredBatch.sum(0);
    assert(filteredSumColumn0 == 2.0); // row 1

    filteredSumColumn1 = filteredBatch.sum(1);
    assert(filteredSumColumn1 == 5.0); // row 1

    filteredSumColumn2 = filteredBatch.sum(2);
    assert(filteredSumColumn2 == 8.0); // row 1


    filteredBatch = batch.keepWhere(0, 5.0, 10.0);
    assert(filteredBatch.size() == 0); // Rows with values in column 0 between 5 and 10

    double filteredSumColumn0_2 = filteredBatch.sum(0);
    assert(filteredSumColumn0_2 == 0.0);

    double filteredSumColumn1_2 = filteredBatch.sum(1);
    assert(filteredSumColumn1_2 == 0.0);

    double filteredSumColumn2_2 = filteredBatch.sum(2);
    assert(filteredSumColumn2_2 == 0.0);
}
