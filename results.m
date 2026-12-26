% Landon Wardle
% TCES 420
% November 8th, 2026
% Results for project 2

% Matrix size for testing was 3000x3000

% Data
ONETHREAD_TIME = mean([ 77.196 81.029 83.015 ]);
TWOTHREAD_TIME = mean([ 42.522 41.184 40.034 ]);
FOURTHREAD_TIME = mean([ 23.010 21.954 23.514 ]);
EIGHTTHREAD_TIME = mean([ 11.785 13.447 13.635 ]);
SIXTEENTHREAD_TIME = mean([ 9.979 10.222 12.440]);

% Relative speedup calculation
THREAD_SPEED_VALUES = ONETHREAD_TIME ./ [ ONETHREAD_TIME TWOTHREAD_TIME FOURTHREAD_TIME EIGHTTHREAD_TIME SIXTEENTHREAD_TIME ];
% Number of threads
THREAD_NUMBER = [ 1 2 4 8 16 ];

bar(1:numel(THREAD_NUMBER), THREAD_SPEED_VALUES);
title("Multithreaded Matrix multiplication speedup relative to single-threaded variant");
ylabel("Relative speedup to single-thread variant");
xlabel("Number of threads");

set(gca, 'XTick', 1:numel(THREAD_NUMBER));
set(gca, 'XTickLabel', THREAD_NUMBER);