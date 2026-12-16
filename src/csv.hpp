#pragma once
#include <string>
#include <vector>
#include <stdexcept>
namespace csvio {
// Semicolon-separated RFC 4180 fields, including quoted newlines and escaped quotes.
inline std::vector<std::vector<std::string>> parse(std::string text){
 if(text.size()>32*1024*1024)throw std::runtime_error("CSV exceeds 32 MiB");
 if(text.compare(0,3,"\xef\xbb\xbf")==0)text.erase(0,3);
 if(text.find('\0')!=std::string::npos)throw std::runtime_error("NUL in CSV");
 std::vector<std::vector<std::string>> rows;std::vector<std::string> row;std::string field;
 bool quoted=false,closed=false,start=true;
 auto endField=[&]{row.push_back(field);field.clear();start=true;closed=false;if(row.size()>64)throw std::runtime_error("Too many CSV columns");};
 auto endRow=[&]{endField();if(row.size()>1||!row[0].empty())rows.push_back(row);row.clear();if(rows.size()>200000)throw std::runtime_error("Too many CSV rows");};
 for(size_t i=0;i<text.size();++i){char c=text[i];
  if(quoted){if(c=='"'){if(i+1<text.size()&&text[i+1]=='"'){field+='"';++i;}else{quoted=false;closed=true;}}else field+=c;continue;}
  if(c==';'){endField();continue;}
  if(c=='\r'||c=='\n'){if(c=='\r'&&i+1<text.size()&&text[i+1]=='\n')++i;endRow();continue;}
  if(closed)throw std::runtime_error("Characters after CSV quote");
  if(c=='"'){if(!start)throw std::runtime_error("Unexpected CSV quote");quoted=true;start=false;}
  else{field+=c;start=false;}
 }
 if(quoted)throw std::runtime_error("Unclosed CSV quote");
 if(!row.empty()||!field.empty()||closed)endRow();
 if(rows.empty())throw std::runtime_error("Empty CSV");
 for(size_t i=1;i<rows.size();++i)if(rows[i].size()!=rows[0].size())throw std::runtime_error("Inconsistent CSV columns");
 return rows;
}
}
