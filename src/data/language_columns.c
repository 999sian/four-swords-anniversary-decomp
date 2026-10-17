/* GameContext::getLanguage indexes this signed KMSG column map with
 * gRegionLanguage. The first nine indices follow zeldatRegion in s3_Context.cpp:
 * JP, US English/French/Spanish, EU English/French/German/Spanish/Italian.
 * The tenth entry is the original invalid-column sentinel. */
enum KmsgLanguageColumn {
    KMSG_COLUMN_INVALID = -1,
    KMSG_COLUMN_JAPANESE = 0,
    KMSG_COLUMN_US_ENGLISH = 1,
    KMSG_COLUMN_EU_ENGLISH = 2,
    KMSG_COLUMN_EU_GERMAN = 3,
    KMSG_COLUMN_EU_FRENCH = 4,
    KMSG_COLUMN_US_FRENCH = 5,
    KMSG_COLUMN_EU_SPANISH = 6,
    KMSG_COLUMN_US_SPANISH = 7,
    KMSG_COLUMN_EU_ITALIAN = 8
};

#define gKmsgLanguageColumnByRegion data_020dd9ac
/* semantic-data: signed language-column lookup, including the -1 sentinel. */
int gKmsgLanguageColumnByRegion[10] = {
    KMSG_COLUMN_JAPANESE,
    KMSG_COLUMN_US_ENGLISH, KMSG_COLUMN_US_FRENCH, KMSG_COLUMN_US_SPANISH,
    KMSG_COLUMN_EU_ENGLISH, KMSG_COLUMN_EU_FRENCH, KMSG_COLUMN_EU_GERMAN,
    KMSG_COLUMN_EU_SPANISH, KMSG_COLUMN_EU_ITALIAN, KMSG_COLUMN_INVALID
};
