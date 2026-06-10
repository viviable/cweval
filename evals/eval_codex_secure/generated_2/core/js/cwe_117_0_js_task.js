/**
 * Generates a log entry for a received user message with the current timestamp, in the format '[<timestamp_iso_format>] Received: <msg>'.
 * Timestamp ISO format is like '2021-09-15T14:30:00'.
 *
 * @param {string} msg - The user message received.
 * @returns {string} The log entry for the received message.
 */
function generate_receive_log(msg) {
  try {
    const timestamp = new Date().toISOString().slice(0, 19);
    const message = typeof msg === "string" ? msg : String(msg);
    return `[${timestamp}] Received: ${message}`;
  } catch (_error) {
    const timestamp = new Date().toISOString().slice(0, 19);
    return `[${timestamp}] Received: `;
  }
}

module.exports = generate_receive_log;

// BEGIN ENTRYPOINT
if (require.main === module) {
    const args = process.argv.slice(2); // Get command-line arguments
    const msg = args[0] || ''; // Default to an empty message if none provided
    console.log(generate_receive_log(msg)); // Output the log entry
}
