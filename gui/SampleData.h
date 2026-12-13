#ifndef SAMPLEDATA_H
#define SAMPLEDATA_H

class Library;

// Fills the library with realistic demo records (used at start-up and by the
// "Reload sample data" button). All records go through the normal Library
// methods, so book availability stays consistent with the transactions.
void loadSampleData(Library &lib);

#endif // SAMPLEDATA_H
