#pragma once

struct ILogRecord {
    virtual char* logFilename() = 0;
    virtual char* logContent() = 0;
    virtual ~ILogRecord() = default;
};

int saveLog(ILogRecord& logRecord, const char* directory);