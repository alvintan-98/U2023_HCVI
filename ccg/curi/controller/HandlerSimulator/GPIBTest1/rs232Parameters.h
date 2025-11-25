#pragma once
class RS232Parameters
{
	public:
typedef struct MessageReplyTable { 
		char receivedMessage[STRING_LEN1];
		char replyForThisMessage[STRING_LEN1];
		char statusLabelForThisMessage[STRING_LEN1];
		short replyType;
}MessageReplyTable;

	int portID;
	bool stopIT;
	bool threadRunning;
	char currentIncomingMessage[STRING_LEN1];
	std::string equipmentType;
	int lenOftableForMessages;
public:
	RS232Parameters(void);
	~RS232Parameters(void);
};
