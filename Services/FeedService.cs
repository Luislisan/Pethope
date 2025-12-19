using System.Collections.Concurrent;

namespace AnimalFeederStream.Services;

public class FeedService
{
    private readonly ConcurrentQueue<string> _commands = new();
    private readonly ILogger<FeedService> _logger;

    public FeedService(ILogger<FeedService> logger)
    {
        _logger = logger;
    }

    public void EnqueueFeedCommand()
    {
        _commands.Enqueue("FEED");
        _logger.LogInformation("Feed command enqueued.");
    }

    public string? GetNextCommand()
    {
        if (_commands.TryDequeue(out var command))
        {
            return command;
        }
        return null;
    }
}
