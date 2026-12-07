struct ApricornTree
{
    u8 minimum;
    u8 maximum;
    enum ApricornType apricornType;
};

const struct ApricornTree gApricornTrees[APRICORN_TREE_COUNT] =
{
    #if APRICORN_TREE_COUNT > 0
    [APRICORN_TREE_NONE] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_RED,
    },
    [APRICORN_TREE_AZALEA_TOWN] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_PINK,
    },
    [APRICORN_TREE_VIOLET_CITY] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_GREEN,
    },
    [APRICORN_TREE_ROUTE_26] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_RED,
    },
    [APRICORN_TREE_ROUTE_29] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_BLACK,
    },
    [APRICORN_TREE_ROUTE_30_NORTH] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_BLACK,
    },
    [APRICORN_TREE_ROUTE_30_SOUTH] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_BLACK,
    },
    [APRICORN_TREE_ROUTE_31] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_GREEN,
    },
    [APRICORN_TREE_ROUTE_33] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_PINK,
    },
    [APRICORN_TREE_ROUTE_35] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_RED,
    },
    [APRICORN_TREE_ROUTE_36] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_RED,
    },
    [APRICORN_TREE_ROUTE_37] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_YELLOW,
    },
    [APRICORN_TREE_ROUTE_38] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_BLUE,
    },
    [APRICORN_TREE_ROUTE_39] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_BLUE,
    },
    [APRICORN_TREE_ROUTE_42] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_YELLOW,
    },
    [APRICORN_TREE_ROUTE_43_SOUTH] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_GREEN,
    },
    [APRICORN_TREE_ROUTE_43_NORTH] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_PINK,
    },
    [APRICORN_TREE_ROUTE_44] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_WHITE,
    },
    [APRICORN_TREE_ROUTE_45] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_WHITE,
    },
    [APRICORN_TREE_ROUTE_46] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_WHITE,
    },
    [APRICORN_TREE_ROUTE_47] =
    {
        .minimum = 1,
        .maximum = 1,
        .apricornType = APRICORN_BLUE,
    },
    #endif
};
