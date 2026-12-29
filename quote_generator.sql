CREATE DATABASE IF NOT EXISTS quote_generator;
USE quote_generator;

CREATE TABLE IF NOT EXISTS love (
  id INT AUTO_INCREMENT PRIMARY KEY,
  quote_text VARCHAR(500) NOT NULL,
  author VARCHAR(100) NOT NULL DEFAULT 'Unknown'
);
CREATE TABLE IF NOT EXISTS motivation LIKE love;
CREATE TABLE IF NOT EXISTS life LIKE love;
CREATE TABLE IF NOT EXISTS technology LIKE love;
CREATE TABLE IF NOT EXISTS funny LIKE love;

INSERT INTO love (quote_text, author) VALUES
('Where there is love there is life.', 'Mahatma Gandhi'),
('Love is composed of a single soul inhabiting two bodies.', 'Aristotle'),
('The best thing to hold onto in life is each other.', 'Audrey Hepburn'),
('A loving heart is the truest wisdom.', 'Charles Dickens');

INSERT INTO motivation (quote_text, author) VALUES
('It always seems impossible until it is done.', 'Nelson Mandela'),
('The secret of getting ahead is getting started.', 'Mark Twain'),
('Great things are done by a series of small things brought together.', 'Vincent van Gogh'),
('Believe you can and you are halfway there.', 'Theodore Roosevelt');

INSERT INTO life (quote_text, author) VALUES
('Life is really simple, but we insist on making it complicated.', 'Confucius'),
('In the middle of difficulty lies opportunity.', 'Albert Einstein'),
('Life is what happens when you are busy making other plans.', 'John Lennon'),
('The purpose of our lives is to be happy.', 'Dalai Lama');

INSERT INTO technology (quote_text, author) VALUES
('Technology is best when it brings people together.', 'Matt Mullenweg'),
('Any sufficiently advanced technology is indistinguishable from magic.', 'Arthur C. Clarke'),
('First, solve the problem. Then, write the code.', 'John Johnson'),
('Innovation distinguishes between a leader and a follower.', 'Steve Jobs');

INSERT INTO funny (quote_text, author) VALUES
('I am not lazy, I am on energy-saving mode.', 'Unknown'),
('Age is of no importance unless you are a cheese.', 'Billie Burke'),
('A day without laughter is a day wasted.', 'Charlie Chaplin'),
('If at first you do not succeed, then skydiving definitely is not for you.', 'Steven Wright');

-- Check the tables:
SELECT * FROM love;
SELECT * FROM motivation;
SELECT * FROM life;
SELECT * FROM technology;
SELECT * FROM funny;
