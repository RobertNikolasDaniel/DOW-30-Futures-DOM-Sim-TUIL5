#include <iostream>
#include <string>
#include <vector>
#include <conio.h>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <thread>
#include <cstdlib>
#include <chrono>











//C++ TUI LESSON FIVE
//DOW JONES FUTURES TRADING SIM










//---------------------------------------------------DATA FORMATTING FUNCTIONS------------------------------------------------------------------

//fmt string, keeps double outputs formatted for clean UI use
std::string fmt( double x ) {
	//set out
	std::ostringstream out;
	//define data parameters
	out << std::fixed << std::setprecision( 3 ) << x;
	//return
	return out.str();
}


//String padLeft, makes it to where when a number gets bigger it expands to a left position
std::string padLeft( std::string text, int width ) {
	if ( text.size() < width ) {
		text = std::string( ( width - text.size() ), ' ' ) + text;
	}
	return text;
}

//Struct Candle, the data variable for the candlestic
struct Candle {
	int open;
	int high;
	int low;
	int close;
};
	
//priceToRow, function that scales the chart to the price action size
int priceToRow( int price, int lo, int hi, int toprow, int bottomrow ) {
	if ( hi == lo ) {
		return bottomrow;
	}
	int row = bottomrow - ( price - lo ) * ( bottomrow - toprow ) / ( hi - lo );
	return row;
}

//findLow, store a price variable that is the lowest seen
int findLow( std::vector<Candle> candles, int start ) {
	if ( candles.size() == 0 ) {
		return 0;
	}
	int lo = candles[start].low;
	for ( int i = start; i < candles.size(); i++ ) {
		if ( candles[i].low < lo ) {
			lo = candles[i].low;
		}
	}
	return lo;
}

//findHigh, store a price variable for the highest seen
int findHigh( std::vector<Candle> candles, int start ) {
	if ( candles.size() == 0 ) {
		return 0;
	}
	int hi = candles[start].high;
	for ( int i = start; i < candles.size(); i++ ) {
		if ( candles[i].high > hi ) {
			hi = candles[i].high;
		}
	}
	return hi;
}

//struct order, used for limit orders
struct Order {
	int priceO;
	bool isBuy;
};
	
//fmtMoney, formatting but 2 instead of 3
std::string fmtMoney( double x ) {
	//set out
	std::ostringstream out;
	//define data parametes (again)
	out << std::fixed << std::setprecision( 2 ) << x;
	//return
	return out.str();
}





















//------------------------------------------------------------VOID FUNCTIONS-----------------------------------------------------------

//moveTo, sets a position on the screen for an edit or cursor
void moveTo ( int row, int col ) {
	std::cout << "\033[" << row << ";" << col << "H";
}

//setColor, changes the color of the output
void setColor( int color ) {
	std::cout << "\033[" << color << "m";
}

//enterScreen, enters an alternative terminal screen
void enterScreen() {
	std::cout << "\033[?1049h";
}

//exitScreen, exits the alternative terminal screen
void exitScreen() {
	std::cout << "\033[?1049l";
}

//hideCursor, hids the flashing cursor
void hideCursor() {
	std::cout << "\033[?25l";
}

//showCursor, brings back the hidden cursor
void showCursor() {
	std::cout << "\033[?25h";
}

//clearScreen, clears screen, terminal history, then sets home at the top left
void clearScreen() {
	std::cout << "\033[2J";
	std::cout << "\033[3J";
	std::cout << "\033[H";
}

//clearLine, clears a line that the data is on
void clearLine() {
	std::cout << "\033[2K";
}

//drawText, draws a text output at a certain location with a certain color
void drawText( int row, int col, int color, std::string text ) {
	moveTo( row, col );
	setColor( color );
	std::cout << text;
	setColor( 0 );
}

//pauseSeconds, buffers for a number of seconds
void pauseSeconds( int s ) {
	std::this_thread::sleep_for( std::chrono::seconds( s ) );
}

//pauseMilliseconds, buffers for a number of milliseconds
void pauseMilliseconds( int m ) {
	std::this_thread::sleep_for( std::chrono::milliseconds( m ) );
}

//drawBox, draws a box at a certain location with a certain color
void drawBox( int row, int col, int width, int height, int color ) {
	setColor( color );
	moveTo( row, col );
	std::cout << std::string( width, '-' );
	for ( int c = 0; c < ( height - 2 ); c++ ) {
		moveTo( ( row + c + 1 ), col );
		std::cout << "|";
		std::cout << std::string( ( width - 2 ), ' ' );
		std::cout << "|";
	}
	moveTo( ( row + height - 1 ), col );
	std::cout << std::string( width, '-' );
	setColor( 0 );
}

//drawClock, draws a UTC clock surrounded by a box
void drawClock( int row, int col, int color ) {
	//drawbox to surround the clock
	drawBox( row, col, 15, 3, color );
	//Position top of clock
	moveTo( ( row + 1 ), ( col + 2 ) );
	//setColor for clock
	setColor( color );
	//time since 1979
	int sTime = time( nullptr );
	//TOT seconds today
	int secTod = sTime % 86400;
	//TOT hours today
	int hTod = secTod / 3600;
	//Minutes in the hour
	int mTod = ( secTod % 3600 ) / 60;
	//---OUTPUT UTC HOURS---
	std::cout << hTod << " : ";
	//---OUTPUT UTC MINUTES---
	if ( mTod < 10 ) {
		std::cout << "0" << mTod;
	} else {
		std::cout << mTod;
	}
	//output utc
	std::cout << " UTC";
}

//applyFill, used to close existing positions, yes its super long like a star wars intro
void applyFill( bool isBuy, int fillPrice, int& position, double& avgEntry, double& realizedGross, int& commissionPaid, int& lastFill ) {
	//three buck exchange fee
	commissionPaid += 3;
	//fill the order
	lastFill = fillPrice;
	//if for isbuy, long orders
	if ( isBuy ) {
		//AVG ENTRY PRICE FOR LONGS
		if ( position >= 0 ) {
			avgEntry = ( avgEntry * position + fillPrice ) / ( position + 1 );
		//TAKE PROFIT FROM LONG POSITIONS
		} else {
			realizedGross += ( avgEntry - fillPrice ) * 5;
		}
		//ADD A LONG CONTRACT FROM POSITION ENTRY
		position++;
	} else {
		//AVG ENTRY FOR SHORTS
		if ( position <= 0 ) {
			avgEntry = ( avgEntry * -position + fillPrice ) / ( -position + 1 );
		//TAKE PROFIT FROM SHORT POSITIONS
		} else {
			realizedGross += ( fillPrice - avgEntry ) * 5;
		}
		//ADD A SHORT CONTRACT FROM POSITION ENTRY
		position--;
	}
	//NO POSITIONS, NO AVERAGE ENTRY
	if ( position == 0 ) {
		avgEntry = 0.0;
	}
}

//drawMoney, draws PL
void drawMoney( int row, int endCol, double value ) {
	std::string text = fmtMoney( value );
	//baseline color as default
	int color = 0;
	//GREEN POSITIVE VALUES FOR LONGS
	if ( value > 0.004 ) {
		color = 32;
		text = "+" + text;
	//RED NEGATIVE VALUES FOR SHORTS
	} else if ( value < -0.004 ) {
		color = 31;
	}
	//OUTPUT
	drawText( row, endCol -9, color, padLeft( text, 10 ) );
}












	












//-----------------------------------------------------RENDERING FUNCTIONS---------------------------------------------------------

//vol spread int function, widens the spread as vol increases
int spreadFor( int vol ) {
	int spread = vol / 10 + 1;
	//caps spread to 7 dow points
	if ( spread >= 7 ) {
		spread = 7;
	}
	return spread;
}
		

//main rendering function for the user interface
void render( int price, int vol, int move, std::vector<Candle> candles, int athPrice, int atlPrice, int avgVol, int avgPrice, double expTick, int cursorRow, int position, int commissionPaid, std::vector<Order> orders, double avgEntry, double realizedGross ) {

	//---CLOCK, CREDITS, AND BUTTOM PRESS INSTRUCTIONS---
	drawClock( 37, 2, 33 );
	drawBox( 37, 18, 39, 3, 33 );
	drawText( 38, 20, 33, "Credits GitHub @RobertNikolasDaniel" );
	drawBox( 37, 58, 93, 3, 33 );
	drawText( 38, 60, 35, "'q' = QUIT | 'up/down' = SCROLL | 'b' = LONG | 's' = SHORT | 'f' = FLATTEN | 'c' = CANCEL" );

	//---PRICE CHART---
	drawBox( 2, 2, 81, 35, 33 );
	drawBox( 3, 4, 26, 4, 33 );
	drawText( 4, 6, 0, "DOW 30 Price" );
	//Use If Loops with price movement to color price each tick
	if ( move > 0 ) {
		drawText( 4, 22, 32, padLeft( std::to_string( price ), 6 ) );
	} else if ( move < 0 ) {
		drawText( 4, 22, 31, padLeft( std::to_string( price ), 6 ) );
	} else {
		drawText( 4, 22, 0, padLeft( std::to_string( price ), 6 ) );
	}
	drawText( 5, 6, 0, "DOW 30 Volatility" );
	drawText ( 5, 24, 0, padLeft( std::to_string( vol ), 3 ) + "%" );
	drawText( 4, 31, 36, "---DOW JONES INDUSTRIAL AVERAGE 5$ FUTURES OHLC---" );



	//---DEPTH OF MARKET PORTAL---
	drawBox( 2, 84, 33, 35, 33 );
	drawBox( 2, 84, 33, 5, 33 );
	drawText( 4, 85, 36, "     ---DEPTH OF MARKET---" );
	drawText( 7, 90, 36, "BID" );
	drawText( 7, 108, 36, "ASK" );
	


	//---SPREAD DUE TO VOL---
	int spread = spreadFor( vol );
	//set above and below so spread widens both directions when VOL increases
	int below = spread / 2;
	int above = spread - below;



	//---DOM PRICE ACTION---
	//seed random generation used for simulated bid ask sizes
	srand( time( nullptr ) );
	for ( int r = 8; r <= 34; r++ ) {
		//price column
		int level = price + 21 - r;
		int color = 0;
		if ( r == cursorRow ) {
			color = 33;
		}
		drawText( r, 98, color, padLeft( std::to_string( level ), 5 ) );

		//ADD 'B' AND 'S' FOR LIMIT ORDERS
		for ( int i = 0; i < orders.size(); i++ ) {
			if ( orders[i].priceO == level ) {
				if ( orders[i].isBuy ) {
					//B TO SHOW LIMIT BUY ORDER
					drawText( r, 87, 32, "B" );
				} else {
					//S TO SHOW LIMIT SELL ORDER
					drawText( r, 112, 31, "S" );
				}
			}
		}
		
		//simulated sizes
		if ( r <= 21 - above ) {
			//ASK, red and on right
			int dist = 22 - above - r;
			int size = rand() % ( 100 - dist * 6 ) + 5;
			drawText( r, 105, 31, padLeft( std::to_string( size ), 4 ) );
		} else if ( r >= 21 + below ) {
			//BID, green and on left
			int dist = r - 20 - below;
			int size = rand() % ( 100 - dist * 6 ) + 5;
			drawText( r, 92, 32, padLeft( std::to_string( size ), 4 ) );
		}
	}
			
			


	//---PL TABLE---
	drawBox( 2, 118, 33, 18, 33 );
	drawBox( 2, 118, 33, 5, 33 );
	drawText( 4, 120, 36, "       ---P&L TABLE---" );
	moveTo( 6, 120 );
	//CONTRACTS OPEN
	drawText( 8, 120, 0, "Contracts Open" );
	if ( position > 0 ) {
		drawText( 8, 144, 32, padLeft( "+" + std::to_string( position ), 5 ) );
	} else if ( position < 0 ) {
		drawText( 8, 144, 31, padLeft( std::to_string( position ), 5 ) );
	} else {
		drawText( 8, 148, 0, std::to_string( position ) );
	}
	//TOTAL COMMISSION
	drawText( 17, 120, 0, "Total Commission" );
	if ( commissionPaid == 0 ) {
		drawText( 17, 147, 0, "0$" );
	} else {
		drawText( 17, 143, 31, padLeft( ( "(" + std::to_string( commissionPaid ) + "$)" ), 6 ) );
	}
	//POSITION AVERAGE
	drawText( 10, 120, 0, "Position Average" );
	if ( position == 0 ) {
		drawText( 10, 148, 0, "0" );
	} else {
		drawText( 10, 141, 0, padLeft( fmtMoney( avgEntry ), 8 ) );
	}
	//UNREALIZED PL
	drawText( 12, 120, 0, "Unrealized P/L" );
	drawMoney( 12, 148, ( price - avgEntry ) * position * 5 );
	//REALIZED, COMMISSION INCLUDED
	drawText( 14, 120, 0, "Realized P/L" );
	drawMoney( 14, 148, realizedGross - commissionPaid );
	




	
	//---DOW TRADE STATS---
	drawBox( 20, 118, 33, 17, 33 );
	drawBox ( 20, 118, 33, 5, 33 );
	drawText( 22, 121, 36, "---DOW JONES TRADE STATS---" );
	//ATH
	drawText( 26, 120, 0, "All Time HIGH Price" );
	drawText( 26, 143, 32, padLeft( std::to_string( athPrice ), 6 ) );
	//ATL
	drawText( 28, 120, 0, "All Time LOW Price" );
	drawText( 28, 143, 31, padLeft( std::to_string( atlPrice), 6 ) );
	//Average Dow Jones Price
	drawText( 30, 120, 0, "Average Price" );
	drawText( 30, 143, 0, padLeft( std::to_string( avgPrice ), 6 ) );
	//ATH Vol
	drawText( 32, 120, 0, "Average Volatility" );
	drawText( 32, 145, 0, padLeft( std::to_string( avgVol ), 3 ) + "%" );
	//Expected Value Per Tick
	drawText ( 34, 120, 0, "Expected Tick +/-" );
	if ( expTick > 0 ) {
		drawText( 34, 141, 32, padLeft( ( "+" + fmt( expTick ) ), 8 ) );
	} else if ( expTick < 0 ) {
		drawText( 34, 141, 31, padLeft( fmt( expTick ), 8 ) );
	} else {
		drawText( 34, 143, 0, "=" + fmt( expTick ) );
	}
	


	//---BAR CHART---
	if ( candles.size() > 0 ) {
		//start value for scrolling smoothness
		int start = 0;
		//update chart for smooth scrolling
		if ( candles.size() > 26 ) {
			start = candles.size() - 26;
		}
		//chart low
		int lo = findLow( candles, start );
		//chart high
		int hi = findHigh( candles, start );
		int n;
		//---FOR LOOP TO GENERATE BAR CHART---
		for( n = start; n < candles.size(); n++ ) {
			//---COLORING THE BAR---
			int color = 0;
			if ( candles[n].close > candles[n].open ) {
				color = 32;
			}
			if ( candles[n].close < candles[n].open ) {
				color = 31;
			}
			int col = 5 + ( n - start ) * 3;
			int highRow = priceToRow( candles[n].high, lo, hi, 8, 34 );
			int lowRow = priceToRow( candles[n].low, lo, hi, 8, 34 );
			//---MAKE BODY OF THE BAR---
			for ( int r = highRow; r <= lowRow; r++ ) {
				drawText( r, col, color, "|" );
			}
			//---ADD TOPS AND BOTTOMS OF BAR---
			int openRow = priceToRow( candles[n].open, lo, hi, 8, 34 );
			int closeRow = priceToRow( candles[n].close, lo, hi, 8, 34 );
			drawText( openRow, col - 1, color, "-" );
			drawText( closeRow, col + 1, color, "-" );
		}
	}

}






























//----------------------------------------------------------------MAIN------------------------------------------------------------
int main() {
	//entering user interface
	enterScreen();
	hideCursor();
	clearScreen();




	//---BOOL VARIABLES---
	bool running = true;
	bool needsRender = true;
	bool allow = true;





	//---Create lastMove for 1 second intervals in TUI LOOP---
	auto lastMove = std::chrono::steady_clock::now();





	//---PRICE ACTION VARIABLES---
	int price = 50000;
	int drift = 0;
	int vol = 10;
	int move = 0;
	int ticks = 0;
	int roll;
	int inside= 0;
	//Candle Vector
	std::vector<Candle> candles;
	Candle current;
	int candleTicks = 0;
	//ALL TIME PRICE
	int athPrice = 50000;
	int atlPrice = 50000;
	//AVERAGE VOL
	long long volSum = 0;
	int avgVol = vol;
	int volCount = 0;
	//AVERAGE PRICE
	long long priceSum = 0;
	int priceCount = 0;
	int avgPrice = 50000;
	//expected tick
	double expTick = 0;
	//TRADING AND POSITION VARIABLES
	int position = 0;
	int commissionPaid = 0;
	int lastFill = 0;
	//CURSOR LOCATION
	int cursorRow = 21;
	//orders vector
	std::vector<Order> orders;
	//ENTRY AND REALIZED
	double avgEntry = 0.0;
	double realizedGross = 0.0;

	






	//-----------------------------------------------------------TUI LOOP---------------------------------------------------------------------

	//while running, running is true so the loop continues until running is false
	while ( running ) {
		//seeds the Random Generation to current seconds since 1970
		srand( time( nullptr ) );
		

		//Hide Render Behind a Bool, sets false so each time the User Interface needs rendering a bool is used
		if ( needsRender ) {
			//Render incuding all variables effected
			render( price, vol, move, candles, athPrice, atlPrice, avgVol, avgPrice, expTick, cursorRow, position, commissionPaid, orders, avgEntry, realizedGross );
			//Set needsRender to false, make true when UI updates are needed
			needsRender = false;
		}

		
		//Hide Key Presses behind _kbhit() which allows the UI While Loop to run even if no presses are made
		if( _kbhit() ) {
			int key = _getch();
			//---Q FOR QUIT---
			if ( key == 'q' ) {
				running = false;
		
			//---SPECIAL KEYS FOR SCROLLING---
			//UP KEY, 72 as an integer
			} else if ( key == 72 ) {
				//cursor row subtraction moves up
				cursorRow--;
			//DOWN KEY, 80 as an integer
			} else if ( key == 80 ) {
				//cursor row addition moves down
				cursorRow++;

			//---PRESS B TO PUT IN A LONG ORDER---
			} else if ( key == 'b' ) {
				int spread = spreadFor( vol );
				//BEST ASK, this is the best ASK Price in the DOM order portal, hypothetical sellers live here
				int bestAsk = price + ( spread - spread / 2 );
				int orderPrice = price + 21 - cursorRow;
				//IF YOUR LONG ORDER IS ABOVE THE BEST ASK PRICE IT FILLS
				if ( orderPrice >= bestAsk ) {
					//APPLYFILL, lets you trade the DOW with limit orders, LONG ORDER SPECIFIC
					applyFill( true, bestAsk, position, avgEntry, realizedGross, commissionPaid, lastFill );
				} else {
					Order o;
					o.priceO = orderPrice;
					o.isBuy = true;
					orders.push_back( o );
				}
			//---PRESS S TO PUT IN A SHORT ORDER---
			} else if ( key == 's' ) {
				int spread = spreadFor( vol );
				//BEST BID, this is the same but for BID
				int bestBid = price - ( spread / 2 );
				int orderPriceS = price + 21 - cursorRow;
				//IF YOUR SHORT ORDER IS BELOW THE BEST BID IT FILLS
				if ( orderPriceS <= bestBid ) {
					//APPLYFILL FOR SHORTS
					applyFill( false, bestBid, position, avgEntry, realizedGross, commissionPaid, lastFill );
				} else { 
					//PUTS IN LIMIT SELL ORDER
					Order o;
					o.priceO = orderPriceS;
					o.isBuy = false;
					orders.push_back( o );
				}
			//---PRESS C TO CANCEL ALL LIMIT ORDERS---
			} else if ( key == 'c' ) {
				//clear orders
				orders.clear();
	
			//---PRESS F TO FLATTEN YOUR BOOKS---
			} else if ( key == 'f' ) {
				//clear orders
				orders.clear();
				//make book to flatten out of
				int spread = spreadFor( vol );
				int bestBid = price - ( spread / 2 );
				int bestAsk = price + ( spread - spread / 2 );
				//FLATTEN OUT LONGS
				while ( position > 0 ) {
					applyFill( false, bestBid, position, avgEntry, realizedGross, commissionPaid, lastFill );
				}
				//FLATTEN OUT SHORTS
				while ( position < 0 ) {
					applyFill( true, bestAsk, position, avgEntry, realizedGross, commissionPaid, lastFill );
				}
			}




			//---CORRECT CURSOR IF OUTSIDE RANGE---
			if ( cursorRow < 8 ) {
				cursorRow = 8;
			}
			if ( cursorRow > 34 ) {
				cursorRow = 34;
			} 




			//---SET NEEDSRENDER TRUE FOR UI UPDATE---
			needsRender = true;
	
			

		//if kbhit() final bracket
		}








	//------------------------------------------------------CLOCKING FOR RENDERING---------------------------------------------------------
	
	auto now = std::chrono::steady_clock::now();
	long long elapsed = std::chrono::duration_cast<std::chrono::milliseconds>( now - lastMove ).count();

	//RUNS the loop every second, which is 1000 milliseconds
	if ( elapsed >= 1000 ) {
		//---RANDOM ROLL EACH GO ABOUT IF ALLOW IS TRUE---
		if ( allow ) {
			roll = rand() % 101;
			allow = false;
		} else {
			roll = roll;
		}
		//---DOWNSIDE TAIL CRASH---
		if ( roll < 6 ) {
			drift = -rand() % 100;
			vol = 40 + rand() % 31;
			roll = 1;
			//run the tail
			allow = false;
			inside = inside + rand() % 5;			
			if ( inside > 11 ) {
				allow = true;
				inside = 0;
				//---RECOVERY PRICE ACTION---
				drift = ( rand() % 75 );
				vol = 13;
			}
		} else if ( roll < 11 ) {
			drift = -rand() % 75;
			vol = 30 + rand() % 21;
			//run the tail
			allow = false;
			inside = inside + rand() % 4;
			if ( inside > 11 ) {
				allow = true;
				inside = 0;
				//---RECOVERY PRICE ACTION---
				drift = ( rand() % 50 );
				vol = 12;
			}
		} else if ( roll < 16 ) {
			drift = -rand() % 50;
			vol = 20 + rand() % 11;
			//run the tail
			allow = false;
			inside = inside + rand() % 3;
			if ( inside > 11 ) {
				allow = true;
				inside = 0;
				//---RECOVERY PRICE ACTION---
				drift = ( rand() % 25 );
				vol = 11;
			}
		//---UPSIDE TAIL RALLY---
		} else if ( roll < 20 ) {
			drift = rand() % 100;
			vol = 25 + rand() % 6;
			//run the tail
			allow = false;
			inside = inside + rand() % 4;
			if ( inside > 11 ) {
				allow = true;
				inside = 0;
				//---SELLOFF FROM RALLY---
				drift = ( rand() % 50 ) - 50;
				vol = 15;
			}
		} else if ( roll < 25 ) {
			drift = rand() % 75;
			vol = 20 + rand() % 6;
			//run the tail
			allow = false;
			inside = inside + rand() % 3;
			if ( inside > 14 ) {
				allow = true;
				inside = 0;
				//---SELLOFF FROM RALLY---
				drift = ( rand() % 25 ) - 25;
				vol = 14;
			}
		} else {
			//---NON ROLL REGIME CHANCES, LOW VOL BULLISH---
			//turn on allow
			allow = true;
			//Add 1 to ticks each loop run
			ticks++;
			//set the low vol
			vol = 9 + rand() % 4;
			//change regime every 30 ticks, most likely a low vol bull run
			if ( ticks % 10 == 0 ) {
				drift = rand() % 50 - 10;
			}
		}


		//---MAKE A NEW CANDLESTICK---
		if ( candleTicks == 0 ) {
			current.open = price;
			current.high = price;
			current.low = price;
			current.close = price;
		}


		//MOVE IMPACTED BY VOL
		move = ( rand() % ( 2 * vol + 1 ) ) - vol;
		//MOVE AVERAGES AROUND DRIFT
		move = move + drift;
		price += move;
		//update user interface
		needsRender = true;




		//---UPDATE ALL TIME PRICE VARIABLES---
		if ( price > athPrice ) {
			athPrice = price;
		}
		if ( price < atlPrice ) {
			atlPrice = price;
		}



		//---UPDATE SUM AND AVERAGES VOLATILITY---
		volSum += vol;
		volCount++;
		avgVol = volSum / volCount;


		//---UPDATE SUM AND AVERAGES PRICE---
		priceSum += price;
		priceCount++;
		avgPrice = priceSum / priceCount;


		//---UPDATE EXPECTED TICK---
		double priceD = price;
		double priceCountD = priceCount;
		expTick = ( priceD - 50000 ) / priceCountD;



		//---UPDATE THE CANDLESTICK---
		//make high
		if ( price > current.high ) {
			current.high = price;
		}
		//make low
		if ( price < current.low ) {
			current.low = price;
		}
		current.close = price;
		candleTicks++;


		//---MAKE THE CANDLE---
		if ( candleTicks >= 5 ) {
			candles.push_back( current );
			candleTicks = 0;
		}



		//---FILL LIMIT ORDERS---
		int spreadNow = spreadFor( vol );
		//INSTAFILL BID FOR SHORTS
		int bidNow = price - ( spreadNow / 2 );
		//INSTAFILL ASK FOR LONGS
		int askNow = price + ( spreadNow - spreadNow / 2 );
		//FOR LOOP TO FILL LIMIT ORDERS
		for ( int g = orders.size() - 1; g >= 0; g-- ) {
			//BUY LIMIT ORDERS
			if( orders[g].isBuy && askNow <= orders[g].priceO ) {
				//APPLYFILL FOR LONGS
				applyFill( true, orders[g].priceO, position, avgEntry, realizedGross, commissionPaid, lastFill );
				//ERASE FILLED ORDERS
				orders.erase( orders.begin() + g );
			//SELL LIMIT ORDERS
			} else if ( !orders[g].isBuy && bidNow >= orders[g].priceO ) {
				//APPLEFILL FOR SHORTS
				applyFill( false, orders[g].priceO, position, avgEntry, realizedGross, commissionPaid, lastFill );
				//remove that limit order
				orders.erase( orders.begin() + g );
			}
		}
			


		//---SET LASTMOVE EQUALS TO NOW TO MAKE LOOP WORK---
		lastMove = now;








	
	//---5 MILLISECOND BUFFER TO PROTECT CPU---
	pauseMilliseconds( 5 );
	}
	//while running final bracket
	}






	//r0
	exitScreen();
	showCursor();
	return 0;
}
		
	
